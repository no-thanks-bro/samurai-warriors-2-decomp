#!/usr/bin/env python3
"""Print functions' assembly (from the last configure.py split), or list a unit's functions.

    tools/dk.sh python3 tools/funcasm.py 0x1F90B0               # by address (compact view)
    tools/dk.sh python3 tools/funcasm.py func_001F90B0 0x1F9200 # by name; several at once
    tools/dk.sh python3 tools/funcasm.py 0x1F90B0 --refs        # plus the data symbols it uses
    tools/dk.sh python3 tools/funcasm.py 0x1F90B0 --full        # splat's lines (file offset, encoding)
    tools/dk.sh python3 tools/funcasm.py 0x1F90B0 --path        # only print the file it is in
    tools/dk.sh python3 tools/funcasm.py --unit SecretsScene    # the unit's functions: C/asm, size, VU0/FPU

Compact view (default): one line per instruction, `ADDR  mnemonic operands`; a delay-slot
instruction is indented by one more space; labels are `.L<addr>:`; the alignment nops after
the function end are dropped (nops inside the function are kept: they can matter).
Raw `.word`s splat could not decode (vsqrt ...) are shown as the instruction in their comment.
Line ends note the section of each data symbol and the address of renamed symbols,
raw `OFF($gp)` and unpaired `lui` constants (`--raw` turns the notes off).

Looks in asm/nonmatchings/<unit>/<name>.s (functions of C units still in asm),
asm/matchings/<unit>/<name>.s (functions of C units already in C) and
asm/<unit>.s (asm units, cut out between `glabel NAME` and the next function).
The unit and the function's size come from config/functions.csv.

--unit flags: VU0 = uses COP2 (lqc2/sqc2/qmtc2/qmfc2/ctc2/cfc2/vcallms or a v* macro op):
skip such functions for now (docs/decomp_guide.md, "VU0 / inline-asm functions");
FPU = uses floating point; calls = number of jal.
"""
import argparse
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FUNCS = ROOT / "config/functions.csv"
SECTIONS = [(0x100000, 0x356100, ".text"), (0x356100, 0x35D600, "vu1"), (0x35D600, 0x370100, ".data"),
            (0x370100, 0x374300, "vu1"), (0x374300, 0x39BF00, ".rodata"), (0x39BF00, 0x39C380, ".sdata"),
            (0x39C380, 0x39C880, ".sbss"), (0x39C880, 0x615000, ".bss")]


def section_of(addr):
    return next((n for a, b, n in SECTIONS if a <= addr < b), "?")


def lookup(key):
    """(addr, name, size, unit) from config/functions.csv for an address or a name."""
    rows = list(csv.DictReader(FUNCS.open())) if FUNCS.exists() else []
    if re.fullmatch(r"(0x)?[0-9A-Fa-f]{5,8}", key):
        addr = int(key, 16)
        r = next((r for r in rows if int(r["addr"], 16) == addr), None)
        return addr, (r["name"] if r else f"func_{addr:08X}"), (int(r["size"], 16) if r else None), (r["tu_name"] if r else None)
    r = next((r for r in rows if r["name"] == key), None)
    m = re.search(r"_([0-9A-F]{8})$", key)
    addr = int(r["addr"], 16) if r else (int(m.group(1), 16) if m else None)
    return addr, key, (int(r["size"], 16) if r else None), (r["tu_name"] if r else None)


GP = 0x3A3EF0
_SYMREF = re.compile(r"%(hi|lo|gp_rel)\(([\w.$]+)\)")
_RAWGP = re.compile(r"(-?0x[0-9A-Fa-f]+|-?\d+)\(\$gp\)")
_RAWLUI = re.compile(r"\blui\s+\$\w+,\s*(0x[0-9A-Fa-f]+)\s*$")
_JAL = re.compile(r"\b(?:jal|j)\s+([A-Za-z_][\w.$]*)\s*$")


def map_addresses():
    """symbol -> address from the last link (build/SLUS_214.62.map), {} if none."""
    path = ROOT / "build/SLUS_214.62.map"
    if not path.exists():
        return {}
    return {m.group(2): int(m.group(1), 16) for m in re.finditer(
        r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_.$][\w.$]*)\s*$", path.read_text(errors="replace"), re.M)}


def annotate(text, width=72):
    """Append `# 0xADDR section` to lines that use a data symbol (address and section;
    for renamed symbols from the map), raw gp offsets and unpaired lui constants."""
    amap = None
    out = []
    for line in text.split("\n"):
        notes = []
        for kind, sym in _SYMREF.findall(line):
            m = re.search(r"_([0-9A-F]{8})$", sym)
            if m:
                a = int(m.group(1), 16)
            else:
                amap = map_addresses() if amap is None else amap
                a = amap.get(sym)
            if a is not None and kind != "hi":
                notes.append(f"{sym}=0x{a:X} {section_of(a)}" if not m else f"{section_of(a)}")
        m = _JAL.search(line)
        if m and not re.search(r"_[0-9A-F]{8}$", m.group(1)) and not m.group(1).startswith(".L"):
            amap = map_addresses() if amap is None else amap
            if m.group(1) in amap:
                notes.append(f"{m.group(1)}=0x{amap[m.group(1)]:X}")
        if "%gp_rel" not in line:
            for off in _RAWGP.findall(line):
                notes.append(f"gp{off} = 0x{(GP + int(off, 0)) & 0xFFFFFFFF:X} {section_of(GP + int(off, 0))}")
        m = _RAWLUI.search(line)
        if m:
            notes.append(f"0x{int(m.group(1), 16) << 16:X}")
        if notes and not line.rstrip().endswith("*/") or notes and "/*" in line:
            line = f"{line.rstrip():<{width}} # " + "; ".join(notes)
        out.append(line)
    return "\n".join(out)


_INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/  ( ?)(\S+)\s*(.*?)\s*$")
_WORD_INSN = re.compile(r"^\.word\s+0x[0-9A-Fa-f]+\s+#\s*(\S+)\s*([^#]*?)\s*#")


def compact(text):
    """address + instruction per line; drop splat's markers and the padding after endlabel."""
    out, ended = [], False
    for line in text.split("\n"):
        s = line.strip()
        if s.startswith("endlabel"):
            ended = True
            continue
        if not s or s.startswith(("nonmatching ", "glabel ", ".align", ".section .text", "enddlabel")):
            continue
        m = _INSN.match(line)
        if m:
            addr, ds, mn, ops = m.groups()
            if ended and mn == "nop":
                continue
            if mn == ".word":
                w = _WORD_INSN.match(f"{mn} {ops}")
                if w:
                    mn, ops = w.group(1), w.group(2) + "   (.word)"
            out.append(f"{int(addr, 16):06X}  {ds}{mn:<8} {ops}".rstrip())
        elif s.startswith("jlabel "):
            out.append(s.split()[1] + ":")
        elif s.startswith("dlabel "):
            out.append(s.split()[1] + ":   (data)")
        else:
            out.append(s)
    return "\n".join(out) + "\n"


COP2 = re.compile(r"^(lqc2|sqc2|qmtc2|qmfc2|ctc2|cfc2|vcallms|vcallmsr|v[a-z]+[\d.]*\w*)$")


def unit_report(unit):
    """One line per function of a unit: address, size, C/asm, flags."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import progress  # noqa: E402
    rows = list(csv.DictReader(FUNCS.open()))
    cu = {n: (s, e) for n, s, e in progress.c_units()}
    if unit in cu:
        s, e = cu[unit]
        sel = [r for r in rows if s <= int(r["addr"], 16) < e]
    else:
        sel = [r for r in rows if r["tu_name"] in (unit, unit + ".c")]
    if not sel:
        sys.exit(f"funcasm: no functions for unit {unit} (name as in config/file_map.csv or units.csv)")
    src = ROOT / "src" / f"{unit}.c"
    asm_left = set(re.findall(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', src.read_text(), re.M)) if src.exists() else None
    n_c = n_vu0 = 0
    for r in sel:
        name, addr, size = r["name"], int(r["addr"], 16), int(r["size"], 16)
        path, text = find(name, addr)
        mns = [m.group(3) for m in map(_INSN.match, (text or "").split("\n")) if m]
        words = re.findall(r"\.word\s+0x[0-9A-Fa-f]+\s+#\s*(\S+)", text or "")
        flags = []
        if any(COP2.match(x) for x in mns + words):
            flags.append("VU0")
            n_vu0 += 1
        if any(x.endswith((".s", ".d")) or x in ("mtc1", "mfc1", "lwc1", "swc1") for x in mns):
            flags.append("FPU")
        calls = sum(1 for x in mns if x == "jal")
        if asm_left is None:
            st = "asm-unit"
        elif name in asm_left:
            st = "asm"
        else:
            st = "C"
            n_c += 1
        cls = r["class"] if r["class"] != "mwcc" else ""
        print(f"0x{addr:06X} {name:24} {size:#7x} {st:8} calls {calls:2}  {' '.join(flags + [cls]).strip()}")
    print(f"# {unit}: {len(sel)} functions, {n_c} in C, {n_vu0} use VU0")
    return 0


def find(name, addr):
    """(path, text) of the function's asm."""
    for sub in ("nonmatchings", "matchings"):
        hits = list((ROOT / "asm" / sub).glob(f"**/{name}.s"))
        if hits:
            return hits[0], hits[0].read_text()
    # asm units: the file whose glabel matches; prefer files named after nearby addresses
    for path in sorted((ROOT / "asm").glob("*.s")):
        text = path.read_text()
        i = text.find(f"glabel {name}\n")
        if i < 0:
            continue
        start = text.rfind("\nnonmatching ", 0, i)
        start = start + 1 if start >= 0 else i
        nxt = re.search(r"^(?:nonmatching|glabel) (?!" + re.escape(name) + r"\b)", text[i:], re.M)
        end = i + nxt.start() if nxt else len(text)
        return path, text[start:end].rstrip() + "\n"
    return None, None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="*", help="address (0x1F90B0) or name; several allowed")
    ap.add_argument("--path", action="store_true", help="only print the path of the file")
    ap.add_argument("--refs", action="store_true", help="also list the data symbols the function uses")
    ap.add_argument("--raw", action="store_true", help="no address/section notes at line ends")
    ap.add_argument("--full", action="store_true", help="splat's lines (file offset, encoding, padding)")
    ap.add_argument("--unit", help="list the functions of this unit (C/asm, size, VU0/FPU, calls)")
    a = ap.parse_args()
    if a.unit:
        return unit_report(a.unit)
    if not a.func:
        ap.error("give a function (address or name) or --unit UNIT")
    for key in a.func:
        addr, name, size, unit = lookup(key)
        path, text = find(name, addr)
        if path is None:
            sys.exit(f"funcasm: {name} not found under asm/ (run configure.py; renamed? check config/symbol_addrs.txt)")
        if a.path:
            print(path.relative_to(ROOT))
            continue
        sz = f", size {size:#x}" if size else ""
        print(f"# {name} @ 0x{addr:06X}{sz}, unit {unit}, from {path.relative_to(ROOT)}")
        body = text if a.full else compact(text)
        sys.stdout.write(body if a.raw else annotate(body, 72 if a.full else 44))
        if a.refs:
            refs = sorted(set(re.findall(r"%(?:hi|lo|gp_rel)\(([\w.]+)\)", text)))
            print("# data/symbols used:")
            for r in refs:
                m = re.search(r"_([0-9A-F]{8})$", r)
                sec = section_of(int(m.group(1), 16)) if m else "?"
                gp = " (gp-relative: declare with its real size <= 8 bytes)" if f"%gp_rel({r})" in text else ""
                print(f"#   {r:24} {sec}{gp}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
