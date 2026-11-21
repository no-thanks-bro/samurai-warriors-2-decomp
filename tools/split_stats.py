#!/usr/bin/env python3
"""Quality numbers for the splat output (how "real" and how shiftable the asm is).

Run from the repo root after a split (inside the container or with any python3):

    tools/dk.sh python3 tools/split_stats.py [--asm asm] [--build build] [--list-absolute]

Reports:
  * functions (glabel) and text words emitted as instructions vs raw `.word`
  * %hi / %lo / %gp_rel operands and j/jal targets: how many name a symbol that
    is *defined in the asm* (moves with the code) vs one that only exists in
    splat's undefined_*_auto.txt (an absolute address; fine for constants and
    hardware/scratchpad addresses, NOT fine for addresses inside the image)
  * raw `lui (0x... >> 16)` constants whose value falls inside the loaded image
    (possible missed relocations)
  * data `.word`s: symbolic vs raw values that fall inside the image (possible
    missed pointers)
"""
import argparse
import re
import sys
from collections import Counter
from pathlib import Path

IMAGE_LO, IMAGE_HI = 0x100000, 0x615000   # loaded image incl. bss

INSN_RE = re.compile(r"^\s+/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
DEF_RE = re.compile(r"^\s*(?:glabel|alabel|dlabel|jlabel|ehlabel)\s+(\S+)")
LOCAL_RE = re.compile(r"^\s*(\.L[0-9A-Za-z_]+):")
SECTION_RE = re.compile(r'^\.section\s+(\.[a-z0-9_.]+)')
RELOC_RE = re.compile(r"%(hi|lo|gp_rel)\(([A-Za-z_.$][\w.$]*)")
RAW_LUI_RE = re.compile(r"\((0x[0-9A-Fa-f]+) >> 16\)")
JUMP_RE = re.compile(r"^(jal|j)$")


def read_auto(path: Path) -> dict:
    syms = {}
    if path.exists():
        for line in path.read_text().splitlines():
            m = re.match(r"\s*([\w.$]+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*;", line)
            if m:
                syms[m.group(1)] = int(m.group(2), 0)
    return syms


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--asm", default="asm")
    ap.add_argument("--build", default="build")
    ap.add_argument("--list-absolute", action="store_true",
                    help="list in-image symbols that are only defined absolutely")
    a = ap.parse_args()

    files = sorted(Path(a.asm).rglob("*.s"))
    if not files:
        print(f"no .s files under {a.asm}/ - run the split first", file=sys.stderr)
        return 1

    defined = set()
    lines_by_file = {}
    for f in files:
        lines = f.read_text(errors="replace").splitlines()
        lines_by_file[f] = lines
        for ln in lines:
            m = DEF_RE.match(ln) or LOCAL_RE.match(ln)
            if m:
                defined.add(m.group(1))

    auto_syms = read_auto(Path(a.build) / "undefined_syms_auto.txt")
    auto_funcs = read_auto(Path(a.build) / "undefined_funcs_auto.txt")
    absolute = {**auto_syms, **auto_funcs}

    n_funcs = 0
    text_words = text_raw = 0
    raw_mn = Counter()
    reloc = Counter()          # (kind, class) -> n
    jumps = Counter()
    raw_lui_in_image = Counter()
    data_words = data_sym = data_raw_in_image = 0
    abs_in_image_used = Counter()

    def classify(sym: str) -> str:
        if sym in defined:
            return "defined"
        if sym in absolute:
            v = absolute[sym]
            if IMAGE_LO <= v < IMAGE_HI:
                abs_in_image_used[sym] += 1
                return "absolute-in-image"
            return "absolute-outside"
        return "unknown"

    for f, lines in lines_by_file.items():
        section = None
        for ln in lines:
            m = SECTION_RE.match(ln)
            if m:
                section = m.group(1)
                continue
            if ln.startswith("glabel "):
                n_funcs += 1
            m = INSN_RE.match(ln)
            if not m:
                continue
            mnem, ops = m.group(2), m.group(3)
            if section == ".text":
                text_words += 1
                if mnem == ".word":
                    text_raw += 1
                    c = re.search(r"#\s*([a-z][\w.]*)", ops)
                    raw_mn[c.group(1) if c else "?"] += 1
                    continue
                for kind, sym in RELOC_RE.findall(ops):
                    reloc[(kind, classify(sym))] += 1
                if JUMP_RE.match(mnem):
                    tgt = ops.split()[0] if ops else ""
                    if not tgt.startswith(".L"):
                        jumps[classify(tgt)] += 1
                if mnem == "lui":
                    r = RAW_LUI_RE.search(ops)
                    if r:
                        v = int(r.group(1), 16)
                        if IMAGE_LO <= v < IMAGE_HI:
                            raw_lui_in_image[v] += 1
            elif mnem == ".word":
                data_words += 1
                val = ops.split("#")[0].strip()
                if re.match(r"^-?0x[0-9A-Fa-f]+$|^-?\d+$", val):
                    if IMAGE_LO <= int(val, 0) & 0xFFFFFFFF < IMAGE_HI:
                        data_raw_in_image += 1
                else:
                    data_sym += 1
                    sym = re.match(r"([A-Za-z_.$][\w.$]*)", val)
                    if sym:
                        classify(sym.group(1))

    pct = lambda x, n: f"{100.0 * x / n:.2f}%" if n else "-"
    insn = text_words - text_raw
    print("== functions")
    print(f"  glabel functions: {n_funcs}")
    print("== .text words")
    print(f"  total: {text_words} words ({text_words * 4} bytes)")
    print(f"  as instructions: {insn} ({pct(insn, text_words)})")
    print(f"  as raw .word:    {text_raw} ({pct(text_raw, text_words)})  by decoded mnemonic: "
          + ", ".join(f"{k} {v}" for k, v in raw_mn.most_common()))
    print("== relocations in .text (%hi/%lo/%gp_rel operands)")
    for kind in ("hi", "lo", "gp_rel"):
        tot = sum(v for (k, _), v in reloc.items() if k == kind)
        parts = ", ".join(f"{c} {reloc[(kind, c)]}" for c in
                          ("defined", "absolute-outside", "absolute-in-image", "unknown") if reloc[(kind, c)])
        print(f"  %{kind}: {tot}  ({parts})")
    print(f"  j/jal to named targets: {sum(jumps.values())}  ("
          + ", ".join(f"{k} {v}" for k, v in jumps.items()) + ")")
    print(f"  raw lui constants whose value is inside the image: {sum(raw_lui_in_image.values())} "
          f"({len(raw_lui_in_image)} distinct)")
    print("== data/rodata/sdata .word")
    print(f"  total: {data_words}, symbolic: {data_sym}, raw values inside the image: {data_raw_in_image}")
    print("== absolute symbols (undefined_*_auto.txt)")
    in_img = {k: v for k, v in absolute.items() if IMAGE_LO <= v < IMAGE_HI}
    print(f"  total: {len(absolute)}, inside the image: {len(in_img)} "
          f"(used {sum(abs_in_image_used.values())} times)")
    if a.list_absolute:
        for k, v in sorted(in_img.items(), key=lambda kv: kv[1]):
            print(f"    0x{v:08X} {k}  uses={abs_in_image_used[k]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
