#!/usr/bin/env python3
"""Configure the Samurai Warriors 2 (SLUS_214.62) decomp build.

Runs inside the toolchain container (see docs/build.md):

    tools/dk.sh python3 configure.py        # split with splat + write build.ninja
    tools/dk.sh ninja                       # compile/assemble, link, objcopy, sha1 check

Steps done here:
  1. build/splat.yaml = config/SLUS_214.62.yaml with the code and data subsegments
     generated from config/file_map.csv (every .text unit, asm by default) and
     config/units.csv (C units and the data ranges their objects provide)
  2. splat split of build/splat.yaml -> asm/ (incl. asm/nonmatchings/<unit>/<func>.s
     for C units), assets/, src/<unit>.c (only created if missing),
     build/SLUS_214.62.ld, build/undefined_{funcs,syms}_auto.txt
  3. post-split fixups (see fixup_asm / fixup_undefined_auto)
  4. build.ninja: as / mwccgap+MWCC -> ld -> objcopy -> tools/check.py

Steps 1-3 run in a temporary directory inside the container (batch 271): the split
writes ~5,000 files, which takes about a minute on the repo's bind mount and about
13 s in the container's own file system. Afterwards only the files whose content
differs are written into the repo (asm/, assets/, the build/ files, include/macro.inc,
new src/<unit>.c skeletons) and files the split no longer makes are deleted, so the
mtimes of unchanged files stay and ninja rebuilds only what really changed.

The split is skipped when nothing it reads changed and nothing it wrote was touched since
the last split (build/configure_stamp.json; see split_inputs_digest()).

Options: --skip-split (only rewrite build.ninja from the existing split),
         --clean (delete asm/, assets/, build/ first; asm/ is always regenerated),
         --force (split even when the stamp says nothing changed).
"""
import argparse
import csv
import io
import os
import re
import shutil
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASE_CONFIG = Path("config/SLUS_214.62.yaml")
UNITS = Path("config/units.csv")          # C units (ours, hand-edited)
FILE_MAP = Path("config/file_map.csv")    # all units (tools/segmap.py output, not edited by hand)
BASENAME = "SLUS_214.62"
ORIGINAL = Path("disc") / BASENAME
BUILD = Path("build")
SPLAT_YAML = BUILD / "splat.yaml"
LD_SCRIPT = BUILD / f"{BASENAME}.ld"
UNDEF_SYMS = BUILD / "undefined_syms_auto.txt"
UNDEF_FUNCS = BUILD / "undefined_funcs_auto.txt"
ELF = BUILD / f"{BASENAME}.elf"
BIN = BUILD / BASENAME
MAP = BUILD / f"{BASENAME}.map"

# Address space of the one PT_LOAD segment: file offset = vram - VRAM_BASE + ROM_BASE
VRAM_BASE, ROM_BASE = 0x100000, 0x800
TEXT_START, TEXT_END = 0x100000, 0x356100

CROSS = "mips-linux-gnu-"
ASFLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
LDFLAGS = "-EL --no-warn-rwx-segments"

# Compiler (docs/compiler.md). Copied to /tmp inside the container: wibo runs it
# ~15x faster from there than from the 9p mount /work.
COMPILER_TXT = Path("config/compiler.txt")


def read_compiler_txt() -> dict:
    """`key = value` lines of config/compiler.txt (cc, cflags) - shared with mwcc_try.py."""
    out = {}
    for line in (ROOT / COMPILER_TXT).read_text().splitlines():
        if "=" in line and not line.lstrip().startswith("#"):
            k, v = line.split("=", 1)
            out[k.strip()] = v.strip()
    return out


MWCC_ID = read_compiler_txt()["cc"]
MWCC_SRC = Path("tools/compilers") / MWCC_ID
MWCC_TMP = "/tmp/sw2_mwcc"
CFLAGS = read_compiler_txt()["cflags"] + " -nostdinc -stderr -Iinclude -Isrc"

CONFIG_INPUTS = [BASE_CONFIG, UNITS, FILE_MAP, COMPILER_TXT, Path("config/symbol_addrs.txt"), Path("config/reloc_addrs.txt")]
DATA_KINDS = ("data", "rodata", "sdata")   # sections a C unit may provide (see units.csv)


def rom(vram: int) -> int:
    return vram - VRAM_BASE + ROM_BASE


def vram(rom_off: int) -> int:
    return rom_off - ROM_BASE + VRAM_BASE


# --------------------------------------------------------------------------
# 1. units -> splat yaml
def parse_range(s: str, what: str):
    s = s.strip()
    if not s:
        return None
    m = re.fullmatch(r"(0x[0-9A-Fa-f]+)\s*-\s*(0x[0-9A-Fa-f]+)", s)
    if not m:
        sys.exit(f"configure.py: {UNITS}: bad range {s!r} ({what})")
    a, b = int(m.group(1), 16), int(m.group(2), 16)
    if b <= a:
        sys.exit(f"configure.py: {UNITS}: empty range {s!r} ({what})")
    return a, b


def load_units() -> list:
    """Units from config/units.csv, sorted by text start (dicts)."""
    if not UNITS.exists():
        return []
    rows = [l for l in UNITS.read_text().splitlines() if l.strip() and not l.lstrip().startswith("#")]
    units = []
    for r in csv.reader(io.StringIO("\n".join(rows))):
        r = [x.strip() for x in r] + [""] * (6 - len(r))
        name, lang, text = r[0], r[1], r[2]
        if lang not in ("c", "asm"):
            sys.exit(f"configure.py: {UNITS}: unit {name}: lang must be c or asm")
        u = {"name": name, "lang": lang, "text": parse_range(text, name)}
        for k, v in zip(DATA_KINDS, (r[4], r[3], r[5])):   # columns: rodata,data,sdata
            u[k] = parse_range(v, f"{name} {k}")
        if lang == "asm" and any(u[k] for k in DATA_KINDS):
            sys.exit(f"configure.py: {UNITS}: unit {name}: data ranges only make sense for lang=c")
        a, b = u["text"]
        if a % 16 or not (TEXT_START <= a < b <= TEXT_END):
            sys.exit(f"configure.py: {UNITS}: unit {name}: text range must be 16-aligned inside .text")
        units.append(u)
    units.sort(key=lambda u: u["text"][0])
    for prev, cur in zip(units, units[1:]):
        if cur["text"][0] < prev["text"][1]:
            sys.exit(f"configure.py: {UNITS}: units {prev['name']} and {cur['name']} overlap")
    return units


def unit_basename(map_name: str) -> str:
    """file_map.csv name -> unit path: `StateInitialize.c` -> `StateInitialize`."""
    n = map_name[:-2] if map_name.endswith(".c") else map_name
    return re.sub(r"[^A-Za-z0-9_]", "_", n)


def load_map_units() -> list:
    """.text units of config/file_map.csv (written by tools/segmap.py): (start, end, name)."""
    if not FILE_MAP.exists():
        return []
    out, seen = [], {}
    for r in csv.DictReader(FILE_MAP.open()):
        if r["section"] != ".text":
            continue
        a, b = int(r["start"], 16), int(r["end"], 16)
        name = unit_basename(r["name"])
        seen[name] = seen.get(name, 0) + 1
        out.append([a, b, name])
    for u in out:   # names used twice get the start address appended
        if seen[u[2]] > 1:
            u[2] = f"{u[2]}_{u[0]:08X}"
    return sorted(out)


def text_units(units: list, map_units: list) -> list:
    """(start, end, name, lang) covering .text: units.csv entries win; file_map.csv
    units fill the rest (clipped where a units.csv entry overlaps them); anything
    still uncovered becomes a text_<ADDR> asm file."""
    own = sorted((*u["text"], u["name"], u["lang"]) for u in units)
    out = []
    map_bounds = {a for a, b, n in map_units} | {b for a, b, n in map_units}
    for a, b, name, lang in own:
        for x in (a, b):
            if map_units and x not in map_bounds:
                print(f"configure.py: note: {name}: 0x{x:X} is not a unit boundary in {FILE_MAP}")
    def free(a, b):
        """parts of [a, b) not covered by units.csv entries"""
        parts, cur = [], a
        for oa, ob, _, _ in own:
            if ob <= cur or oa >= b:
                continue
            if oa > cur:
                parts.append((cur, oa))
            cur = max(cur, ob)
        if cur < b:
            parts.append((cur, b))
        return parts
    for a, b, name in map_units:
        for pa, pb in free(a, b):
            out.append((pa, pb, name if (pa, pb) == (a, b) else f"{name}_{pa:08X}", "asm"))
    out += own
    out.sort()
    full, cur = [], TEXT_START
    for a, b, name, lang in out:
        if a > cur:
            full.append((cur, a, f"text_{cur:08X}", "asm"))
        full.append((a, b, name, lang))
        cur = b
    if cur < TEXT_END:
        full.append((cur, TEXT_END, f"text_{cur:08X}", "asm"))
    names = [u[2] for u in full]
    dup = {n for n in names if names.count(n) > 1}
    if dup:
        sys.exit(f"configure.py: duplicate unit names {sorted(dup)} ({UNITS} vs {FILE_MAP})")
    return full


def chunked(kind: str, start: int, end: int, owned: list) -> list:
    """Subsegments covering [start, end): owned (a, b, name, type) ranges keep their
    type, the gaps become asm (text) / <kind> subsegments named <kind>_<ADDR>."""
    gap_type = "asm" if kind == "text" else kind
    out, cur = [], start
    for a, b, name, typ in sorted(owned):
        if not (start <= a and b <= end):
            sys.exit(f"configure.py: {UNITS}: {name}: {kind} range 0x{a:X}-0x{b:X} outside 0x{start:X}-0x{end:X}")
        if a < cur:
            sys.exit(f"configure.py: {UNITS}: {name}: {kind} range 0x{a:X} overlaps the previous unit")
        if a > cur:
            out.append([rom(cur), gap_type, f"{kind}_{cur:08X}"])
        out.append([rom(a), typ, name])
        cur = b
    if cur < end:
        out.append([rom(cur), gap_type, f"{kind}_{cur:08X}"])
    return out


def write_splat_yaml(units: list, tunits: list, dest: Path = SPLAT_YAML) -> None:
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(splat_yaml(units, tunits)[0])


def splat_yaml(units: list, tunits: list) -> tuple:
    """(text of build/splat.yaml, its options dict)"""
    import yaml

    cfg = yaml.safe_load(BASE_CONFIG.read_text())
    opts = cfg["options"]
    # build/splat.yaml sits one level below the repo root, like config/
    opts["use_legacy_include_asm"] = False      # INCLUDE_ASM("dir", name); for mwccgap
    opts["create_asm_dependencies"] = False
    # also write the asm of functions already in C (asm/matchings/<unit>/), so
    # tools/funcasm.py and the diff tools can show the original of any function
    opts["disassemble_all"] = True
    main = next(s for s in cfg["segments"] if isinstance(s, dict) and s.get("name") == "main")
    subs = main["subsegments"]

    # vram ranges of the base text/data subsegments
    starts = [s[0] if isinstance(s, list) else None for s in subs]
    out = []
    for i, s in enumerate(subs):
        if not isinstance(s, list) or s[1] not in ("asm",) + DATA_KINDS:
            out.append(s)
            continue
        a = vram(s[0])
        nxt = next((x for x in starts[i + 1:] if x is not None), None)
        if nxt is None:
            nxt = cfg["segments"][cfg["segments"].index(main) + 1][0]   # next top-level segment
        b = vram(nxt)
        if s[1] == "asm":
            if (a, b) != (TEXT_START, TEXT_END):
                sys.exit(f"configure.py: {BASE_CONFIG}: expected one asm subsegment for .text")
            out += [[rom(ua), lang, name] for ua, ub, name, lang in tunits]
        else:
            kind = s[1]
            out += chunked(kind, a, b, [(*u[kind], u["name"], "." + kind) for u in units if u[kind]])
    main["subsegments"] = out

    class HexDumper(yaml.SafeDumper):
        pass

    HexDumper.add_representer(int, lambda d, v: d.represent_scalar("tag:yaml.org,2002:int", hex(v)))
    text = "# Generated by configure.py from config/SLUS_214.62.yaml + config/units.csv - do not edit.\n"
    text += yaml.dump(cfg, Dumper=HexDumper, sort_keys=False, default_flow_style=None, width=120)
    return text, opts


# --------------------------------------------------------------------------
# 2. split
def run_split() -> None:
    import splat.scripts.split as split  # imported here so --skip-split works without splat

    # No splat cache: a full split takes ~10 s and the cache would skip
    # rewriting asm/ files that were deleted or edited by hand.
    split.main([SPLAT_YAML], modes=["all"], verbose=False, use_cache=False)
    # main_DATA_START is 0x356100; the last text function (SceneChapterTitle 0x3560D0) ends
    # at 0x3560F0 when built from C (its asm carries the 16 zero bytes): pad .text to 0x20
    # (a no-op while the padding comes from the asm)
    ld = LD_SCRIPT.read_text()
    ld = ld.replace("        main_TEXT_END = .;", "        . = ALIGN(0x20);\n        main_TEXT_END = .;", 1)
    LD_SCRIPT.write_text(ld)


# --------------------------------------------------------------------------
# 3. fixups
_WORD_RE = re.compile(r"^(\s+/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+)\.word\s+0x([0-9A-F]{8})\b.*$")


def fixup_asm(asm_dir: Path) -> int:
    """EE `cvt.w.s` -> `trunc.w.s`.

    The EE has no rounding cvt.w.s: opcode 0x46000024 (COP1.S funct 0x24) always
    truncates. GNU as -march=r5900 rejects `cvt.w.s` and encodes `trunc.w.s` as
    exactly that word, so rabbitizer 1.16.2 (gnu mode) prints it as a raw `.word`.
    Rewriting it as `trunc.w.s fd, fs` keeps the bytes and keeps the function
    readable (and digestible by m2c). Only words with fmt=S, ft=0, funct=0x24.
    """
    changed = 0
    for path in sorted(asm_dir.rglob("*.s")):
        text = path.read_text()
        if "cvt.w.s" not in text:
            continue
        out = []
        n = 0
        for line in text.split("\n"):
            m = _WORD_RE.match(line)
            if m:
                w = int(m.group(2), 16)
                if (w & 0xFFFF003F) == 0x46000024:  # COP1, fmt=S, ft=0, funct=0x24
                    fs, fd = (w >> 11) & 31, (w >> 6) & 31
                    line = f"{m.group(1)}trunc.w.s  $f{fd}, $f{fs}"
                    n += 1
            out.append(line)
        if n:
            path.write_text("\n".join(out))
            changed += n
    return changed


_VU_RE = re.compile(r"^(\s*/\* [^*]*\*/\s+)(v[\w.]+)(\s+)(.*)$")


def fixup_nonmatchings(asm_dir: Path) -> int:
    """Per-function files of C units (asm/nonmatchings/), read by mwccgap:

    - `ACC`/`Q`/`I`/`R` -> `$ACC`/... in VU0 macro instructions. splat 0.50.1 asks
      rabbitizer for `$` on these special R5900 registers (needed by modern gas)
      only for asm segments, not for these files, which gas then rejects.
    - drop `nonmatching` lines inside `.section .rodata` (migrated jump tables):
      mwccgap's .rodata parser does not know them (no bytes, only a marker symbol).
    """
    changed = 0
    for path in sorted(asm_dir.rglob("*.s")):
        text = path.read_text()
        out, n = [], 0
        in_rodata = False
        for line in text.split("\n"):
            st = line.strip()
            if st.startswith(".section"):
                in_rodata = st.endswith(".rodata")
            if in_rodata and st.startswith("nonmatching "):
                n += 1
                continue
            m = _VU_RE.match(line)
            if m:
                ops = [o.strip() for o in m.group(4).split(",")]
                new = [("$" + o) if o in ("ACC", "Q", "I", "R") else o for o in ops]
                if new != ops:
                    line = f"{m.group(1)}{m.group(2)}{m.group(3)}{', '.join(new)}"
                    n += 1
            out.append(line)
        if n:
            path.write_text("\n".join(out))
            changed += n
    return changed


_CHUNK_RE = re.compile(r"^(?:data|rodata|sdata)_([0-9A-F]{8})\.\w+\.s$")
CHUNK_DATA_SECTION = ".data.chunk"   # the section of a .data chunk that is not 16-aligned


def fixup_data_chunks(data_dir: Path) -> int:
    """Give each shared data chunk (asm/data/<kind>_<ADDR>.<kind>.s) the alignment
    of its start address (lowest set bit, max 16).

    A chunk that follows data from a C object must start exactly at ADDR, but the
    C object's last item carries no trailing padding (MWCC pads with the *next*
    item's alignment). With the chunk aligned like its own address, ld inserts
    exactly the missing zero padding. Where the previous object already ends at
    ADDR (all-asm case) this adds nothing.
    """
    n = 0
    for path in sorted(data_dir.glob("*.s")):
        m = _CHUNK_RE.match(path.name)
        if not m:
            continue
        addr = int(m.group(1), 16)
        k = (min(16, addr & -addr)).bit_length() - 1
        lines = path.read_text().split("\n")
        i = next(i for i, l in enumerate(lines) if l.startswith(".section"))
        if k < 4 and lines[i].startswith(".section .data,"):
            # GNU as (mips-linux) aligns .data to 16 and .align cannot lower it: a .data
            # chunk at an address that is not 16-aligned gets a section of its own, which
            # fixup_ld_empty_data lists in the linker script (batch 249, data_0035D6F8)
            lines[i] = lines[i].replace(".section .data,", f".section {CHUNK_DATA_SECTION},", 1)
        lines.insert(i + 1, f".align {k}  /* configure.py: start address 0x{addr:X} */")
        path.write_text("\n".join(lines))
        n += 1
    return n


_LD_ASM_DATA_RE = re.compile(r"^\s*build/asm/([^/\s]+)\.s\.o\(\.data\);\s*$")
_LD_CHUNK_DATA_RE = re.compile(r"^(\s*build/asm/data/(data_[0-9A-F]{8}\.data)\.s\.o)\(\.data\);\s*$")


def fixup_ld_empty_data(asm_dir: Path) -> int:
    """Drop the `.data` entries of asm text units that have no .data from the linker script.

    GNU as (mips-linux) gives every object an empty `.data` section aligned to 16. splat
    lists `build/asm/<unit>.s.o(.data)` for every asm text unit, so such an empty section
    behind a C object whose `.data` range ends at an address that is not 16-aligned moves
    everything after it (batch 249: tu_00106300's module table ends at 0x35D6F8, the next
    chunk D_0035D6F8 landed at 0x35D700 - the build 16 bytes long). The entries carry no
    bytes, so dropping them only removes that padding; the chunks keep the alignment of
    their start address (fixup_data_chunks). /DISCARD/ takes the unlisted empty sections.
    """
    ld = LD_SCRIPT.read_text().split("\n")
    out, n = [], 0
    for line in ld:
        m = _LD_ASM_DATA_RE.match(line)
        if m:
            src = asm_dir / f"{m.group(1)}.s"
            if src.exists() and not re.search(r"^\s*\.(section\s+\.data\b|data\b)", src.read_text(), re.M):
                n += 1
                continue
        m = _LD_CHUNK_DATA_RE.match(line)
        if m and f".section {CHUNK_DATA_SECTION}," in (asm_dir / "data" / f"{m.group(2)}.s").read_text():
            # a .data chunk that is not 16-aligned (fixup_data_chunks): only its own section
            line = f"{m.group(1)}({CHUNK_DATA_SECTION});"
        out.append(line)
    LD_SCRIPT.write_text("\n".join(out))
    return n


_DEF_RE = re.compile(r"^\s*(?:glabel|alabel|dlabel|jlabel|ehlabel)\s+(\S+)", re.M)


def fixup_undefined_auto(asm_dir: Path) -> int:
    """Drop entries from undefined_*_auto.txt that the asm defines itself.

    splat 0.50.1 lists some symbols in undefined_syms_auto.txt / _funcs_auto.txt
    although spimdisasm emits them (alternate entry points, unaligned data
    symbols created while splitting strings). A linker-script assignment
    overrides the object's definition, so those symbols became ABSOLUTE and
    would not move with the code. Removing them keeps them section-relative.

    The other way round (batch 241, add_unlinked_data_refs): a label that only a C unit's own
    data file defines (asm/data/<Unit>.<kind>.s - not linked, the C object provides that
    range, often as anonymous data) but that an asm function still reads by name needs an
    absolute entry: list it in config/symbol_addrs.txt (`D_X = 0xX;`). PartsSugo6.c emits
    the initializer template of its inline ps_badge at 0x39C140; the asm func_002916A0 reads
    it as D_0039C140.
    """
    defined = set()
    for path in asm_dir.rglob("*.s"):
        defined.update(_DEF_RE.findall(path.read_text()))
    removed = 0
    for auto in (UNDEF_SYMS, UNDEF_FUNCS):
        if not auto.exists():
            continue
        keep = []
        for line in auto.read_text().splitlines():
            m = re.match(r"\s*([\w.$]+)\s*=", line)
            if m and m.group(1) in defined:
                removed += 1
                continue
            keep.append(line)
        auto.write_text("".join(l + "\n" for l in keep))
    add_unlinked_data_refs(asm_dir)
    return removed


def add_unlinked_data_refs(asm_dir: Path) -> None:
    """Absolute entries for the data names config/symbol_addrs.txt lists that only a C unit's
    own (not linked) data file defines - opt-in, one line per name (batch 241).

    Also (batch 265) the linker-only names: a comment line `// ld: NAME = 0xADDR;` in
    config/symbol_addrs.txt (splat skips comments) always gets an absolute entry - a second
    name for an address the asm already labels, which splat cannot give (one name per address;
    two user names at one address are a "Duplicate symbol" error). tu_001181C0's C runtime
    passes 0x39BE80 under four names (_rt_ctors_end / _rt_tbl_start / _rt_tbl_end)."""
    if not LD_SCRIPT.exists() or not UNDEF_SYMS.exists():
        return
    text = Path("config/symbol_addrs.txt").read_text()
    ld_only = re.findall(r"^\s*//\s*ld:\s*([A-Za-z_][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", text, re.M)
    if ld_only:
        have = set(re.findall(r"^\s*([\w.$]+)\s*=", UNDEF_SYMS.read_text(), re.M))
        with UNDEF_SYMS.open("a") as f:
            for name, addr in ld_only:
                if name not in have:
                    f.write(f"{name} = {addr};\n")
    named = dict(re.findall(r"^\s*(D_[0-9A-F]{8})\s*=\s*(0x[0-9A-Fa-f]+)\s*;", text, re.M))
    if not named:
        return
    linked = {str(o) for o in objects_from_ld_script()}
    unlinked = set()
    for path in (asm_dir / "data").glob("*.s"):
        if str(BUILD / path) + ".o" not in linked:
            unlinked.update(_DEF_RE.findall(path.read_text()))
    have = set(re.findall(r"^\s*([\w.$]+)\s*=", UNDEF_SYMS.read_text(), re.M))
    need = sorted(n for n in named if n in unlinked and n not in have)
    if need:
        with UNDEF_SYMS.open("a") as f:
            for name in need:
                f.write(f"{name} = {named[name]};\n")
        print(f"configure.py: absolute entries for C-provided data asm reads: {', '.join(need)}")


# --------------------------------------------------------------------------
# 1-3 beside the repo: split in a temporary directory, copy back what changed (batch 271)
SPLIT_TREES = (Path("asm"), Path("assets"))      # made wholly by the split: mirrored
SPLIT_FILES = (SPLAT_YAML, LD_SCRIPT, UNDEF_SYMS, UNDEF_FUNCS, Path("include/macro.inc"))
SYNC_THREADS = 16   # the bind mount is latency-bound: 16 threads read all of asm/ in ~1.4 s


def files_under(root: Path) -> set:
    """Paths (relative to root) of every file below root; empty when root is missing."""
    out = set()
    for d, _, fs in os.walk(root):
        rel = Path(d).relative_to(root)
        out.update(rel / f for f in fs)
    return out


def write_if_changed(src: Path, dst: Path) -> bool:
    """Copy src to dst unless dst already holds the same bytes (then its mtime stays)."""
    data = src.read_bytes()
    try:
        if dst.read_bytes() == data:
            return False
    except FileNotFoundError:
        pass
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(data)
    return True


def mirror_tree(src: Path, dst: Path, pool) -> tuple:
    """Make dst hold exactly src's files: delete what src lacks (first, so that a name that
    only changed case is not deleted after its rewrite on a case-insensitive host), write
    what is new or differs, leave the rest untouched. Returns (written, deleted, unchanged)."""
    new, old = files_under(src), files_under(dst)
    gone = sorted(old - new)
    list(pool.map(lambda r: (dst / r).unlink(), gone))
    for d, _, _ in os.walk(dst, topdown=False):   # directories the split no longer makes
        p = Path(d)
        if p != dst and not (src / p.relative_to(dst)).is_dir() and not any(p.iterdir()):
            p.rmdir()
    written = sum(pool.map(lambda r: write_if_changed(src / r, dst / r), sorted(new)))
    return written, len(gone), len(new) - written


def split_beside(units: list, tunits: list) -> list:
    """Steps 1-3 in a temporary directory (container-local), then only the differences go
    into the repo. Returns the C sources splat created (new units' skeletons).

    splat reads (splat 0.50.1, checked in batch 271): the yaml, the target binary, the
    symbol and reloc lists, each C unit's src/<unit>.c (functions defined / INCLUDE_ASM /
    INCLUDE_RODATA; created when missing), include/macro.inc and the linker script (both only
    compared before writing). The fixups below read only the split's own output and
    config/symbol_addrs.txt."""
    c_srcs = [Path("src") / f"{u['name']}.c" for u in units if u["lang"] == "c"]
    inputs = [ORIGINAL, Path("config/symbol_addrs.txt"), Path("config/reloc_addrs.txt"),
              Path("include/macro.inc"), *c_srcs]
    tmp = Path(tempfile.mkdtemp(prefix="sw2_configure_"))
    home = Path.cwd()
    t0 = time.monotonic()
    try:
        for p in inputs:
            if p.exists():
                (tmp / p).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(p, tmp / p)
        write_splat_yaml(units, tunits, tmp / SPLAT_YAML)
        os.chdir(tmp)
        try:
            run_split()
            n = fixup_asm(Path("asm"))
            print(f"configure.py: cvt.w.s -> trunc.w.s: {n} instructions")
            n = fixup_nonmatchings(Path("asm/nonmatchings"))
            print(f"configure.py: per-function files: {n} lines fixed for gas/mwccgap")
            n = fixup_data_chunks(Path("asm/data"))
            print(f"configure.py: aligned {n} shared data chunks to their start address")
            n = fixup_undefined_auto(Path("asm"))
            print(f"configure.py: removed {n} self-defined symbols from undefined_*_auto.txt")
            n = fixup_ld_empty_data(Path("asm"))
            print(f"configure.py: linker script: dropped {n} empty .data entries of asm text units")
        finally:
            os.chdir(home)
        t1 = time.monotonic()

        report = []
        with ThreadPoolExecutor(SYNC_THREADS) as pool:
            for t in SPLIT_TREES:
                w, d, same = mirror_tree(tmp / t, t, pool)
                report.append(f"{t}/ {w} written, {d} deleted, {same} unchanged")
        changed = [str(f) for f in SPLIT_FILES if (tmp / f).exists() and write_if_changed(tmp / f, f)]
        report.append("changed: " + (", ".join(changed) or "none of the build/ files"))
        created = []
        for p in c_srcs:
            if not p.exists() and (tmp / p).exists():
                shutil.copyfile(tmp / p, p)
                created.append(p)
        if created:
            report.append("new C files: " + ", ".join(map(str, created)))
        print("configure.py: split beside the repo, copied back: " + "; ".join(report)
              + f" (split {t1 - t0:.0f} s, copy-back {time.monotonic() - t1:.0f} s)")
        known = set(inputs) | set(SPLIT_FILES)
        for p in sorted(files_under(tmp)):
            if p.parts[0] not in {str(t) for t in SPLIT_TREES} and p not in known:
                print(f"configure.py: WARNING: the split also wrote {p}, which is not copied back")
        return created
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


# --------------------------------------------------------------------------
# A split whose inputs did not change is skipped (batch 271)
#
# The stamp holds a digest of everything the split and the fixups read, and the size and
# mtime of every file they wrote. The split runs again when either differs, so a stale split
# cannot be used: an input changed (digest), or an output was deleted / edited / added since
# (manifest; the same size + mtime test ninja itself relies on). What the split reads is
# listed in split_beside(); the C files count only through what splat takes from them (the
# functions it sees defined, the INCLUDE_ASM and INCLUDE_RODATA names, whether the file
# exists), computed with splat's own code - an edit inside a C function does not re-split,
# a function moved between C and INCLUDE_ASM does.
STAMP = BUILD / "configure_stamp.json"


def splat_c_view(path: Path) -> list:
    """What splat 0.50.1 reads from a C unit's file (segtypes/common/c.py, CommonSegC.scan
    with use_legacy_include_asm False and a non-IDO compiler): the functions it finds
    defined, the INCLUDE_ASM names and the INCLUDE_RODATA names."""
    from splat.segtypes.common.c import CommonSegC, C_FUNC_RE

    text = CommonSegC.strip_c_comments(path.read_text(encoding="utf-8"))

    def macro_names(name):   # CommonSegC.find_include_macro, non-legacy branch
        out = set()
        for pos in CommonSegC.find_all_instances(text, f"{name}("):
            close = CommonSegC.get_close_parenthesis(text, pos + len(f"{name}("))
            args = text[pos:close].split(",")
            if len(args) >= 2:
                out.add(args[1].strip(" )"))
        return sorted(out)

    return [sorted({m.group(1) for m in C_FUNC_RE.finditer(text)}),
            macro_names("INCLUDE_ASM"), macro_names("INCLUDE_RODATA")]


def split_inputs_digest(units: list, tunits: list):
    """sha256 over every input of the split and the fixups; None when it cannot be made
    (then the split always runs)."""
    import hashlib
    from importlib import metadata

    text, opts = splat_yaml(units, tunits)
    if opts.get("use_legacy_include_asm") or str(opts.get("compiler", "")).upper() == "IDO" \
            or opts.get("use_cache") or opts.get("extensions_path") or opts.get("lib_path"):
        return None   # splat_c_view() / the input list below do not cover these options
    h = hashlib.sha256()

    def add(tag: str, data: bytes):
        h.update(f"{tag}\0{len(data)}\0".encode() + data)

    add("configure.py", (ROOT / "configure.py").read_bytes())
    add("splat.yaml", text.encode())
    for p in (ORIGINAL, Path("config/symbol_addrs.txt"), Path("config/reloc_addrs.txt")):
        add(str(p), p.read_bytes())
    try:
        for u in units:
            if u["lang"] == "c":
                p = Path("src") / f"{u['name']}.c"
                add(str(p), repr(splat_c_view(p)).encode() if p.exists() else b"<missing>")
    except Exception as e:   # e.g. unbalanced parentheses: let splat itself report it
        print(f"configure.py: note: cannot read the C files the way splat does ({e}); splitting")
        return None
    versions = [f"python {sys.version}"]
    for d in ("splat64", "spimdisasm", "rabbitizer", "PyYAML"):
        try:
            versions.append(f"{d} {metadata.version(d)}")
        except metadata.PackageNotFoundError:
            versions.append(f"{d} -")
    tv = Path("/opt/toolchain-versions.txt")    # the image's own record (docker/Dockerfile)
    add("toolchain", "\n".join(versions).encode() + (tv.read_bytes() if tv.exists() else b""))
    return h.hexdigest()


def outputs_manifest() -> dict:
    """{path: [size, mtime_ns]} of every file the split wrote (None = the file is missing)."""
    files = [t / r for t in SPLIT_TREES for r in files_under(t)]
    with ThreadPoolExecutor(SYNC_THREADS) as pool:
        st = list(pool.map(os.stat, files))
    out = {str(f): [s.st_size, s.st_mtime_ns] for f, s in zip(files, st)}
    for f in SPLIT_FILES:
        out[str(f)] = [f.stat().st_size, f.stat().st_mtime_ns] if f.exists() else None
    return out


def stamp_is_current(digest) -> bool:
    import json

    if digest is None or not STAMP.exists():
        return False
    try:
        stamp = json.loads(STAMP.read_text())
    except ValueError:
        return False
    return stamp.get("digest") == digest and stamp.get("outputs") == outputs_manifest()


def write_stamp(digest) -> None:
    import json

    if digest is not None:
        STAMP.write_text(json.dumps({"digest": digest, "outputs": outputs_manifest()}))


# --------------------------------------------------------------------------
# 4. build.ninja
def objects_from_ld_script() -> list:
    """Object files in link order, as listed in splat's linker script."""
    objs = []
    for m in re.finditer(r"^\s*(\S+\.o)\(\.[\w.]+\);", LD_SCRIPT.read_text(), re.M):
        o = Path(m.group(1))
        if o not in objs:
            objs.append(o)
    return objs


def source_for(obj: Path) -> Path:
    # splat: build/<path>.s.o <- <path>.s, build/src/<unit>.c.o <- src/<unit>.c
    return obj.relative_to(BUILD).with_suffix("")


class Ninja:
    def __init__(self):
        self.lines = []

    def var(self, k, v):
        self.lines.append(f"{k} = {v}")

    def rule(self, name, command, description=None, **kw):
        self.lines.append(f"rule {name}")
        self.lines.append(f"  command = {command}")
        if description:
            self.lines.append(f"  description = {description}")
        for k, v in kw.items():
            self.lines.append(f"  {k} = {v}")
        self.lines.append("")

    def build(self, outs, rule, ins=(), implicit=(), order_only=(), variables=None):
        esc = lambda p: str(p).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")
        s = f"build {' '.join(esc(o) for o in outs)}: {rule}"
        if ins:
            s += " " + " ".join(esc(i) for i in ins)
        if implicit:
            s += " | " + " ".join(esc(i) for i in implicit)
        if order_only:
            s += " || " + " ".join(esc(i) for i in order_only)
        self.lines.append(s)
        for k, v in (variables or {}).items():
            self.lines.append(f"  {k} = {v}")

    def text(self):
        return "\n".join(self.lines) + "\n"


_INC_RE = re.compile(r'^INCLUDE_(?:ASM|RODATA)\("([^"]+)",\s*(\w+)\);', re.M)


def c_deps(src: Path, headers: list) -> list:
    """Implicit inputs of a C unit: headers + the asm files it INCLUDE_ASMs."""
    deps = list(headers)
    for d, name in _INC_RE.findall(src.read_text()):
        p = Path(d) / f"{name}.s"
        if p.exists():
            deps.append(p)
    return deps


def write_ninja(objs: list, units: list, tunits: list) -> None:
    n = Ninja()
    n.lines.append("# Generated by configure.py - do not edit.")
    n.var("cross", CROSS)
    n.var("asflags", ASFLAGS)
    n.var("ldflags", LDFLAGS)
    n.var("cflags", CFLAGS)
    n.var("mwcc", f"{MWCC_TMP}/mwccps2.exe")
    n.lines.append("")
    # SW2_FROM_NINJA: configure.py run by this edge leaves .ninja_log to ninja (main())
    n.rule("configure", "SW2_FROM_NINJA=1 python3 configure.py", "Re-running configure.py (splat split)",
           generator="1", pool="console")
    n.rule("as", "${cross}as $asflags -o $out $in", "AS $in")
    # GCC library units can start 8-aligned; gas always gives .text 16-byte alignment
    n.rule("as_align", "${cross}as $asflags -o $out $in && ${cross}objcopy --set-section-alignment .text=$align $out",
           "AS $in")
    # tools/cc.py = mwccgap (MWCC + INCLUDE_ASM transplant) + .rodata alignment fix
    # + check that the C object only has data in the sections units.csv gives it.
    # Dependencies (docs/build.md "Dependencies"): besides the implicit inputs of each
    # build line (headers present when configure.py ran, INCLUDE_ASM .s files, tools/cc.py),
    # every compile writes a depfile listing all include/*.h, include/*.inc and src/*.h that
    # exist at that moment; ninja keeps it in .ninja_deps, so a header created after the
    # last configure.py run is a dependency from the next compile of each unit on.
    # SW2_CC_ID puts the compiler id of config/compiler.txt into the command (ninja
    # rebuilds an object whose command changed, as it does for $cflags).
    n.rule("cc", f"SW2_CC_ID={MWCC_ID} python3 tools/cc.py $in $out --mwcc $mwcc --data=$datasects -- $cflags"
           " && echo \"$out: $$(ls include/*.h include/*.inc src/*.h 2>/dev/null | tr '\\n' ' ')\" > $out.d",
           "CC $in", depfile="$out.d", deps="gcc")
    n.rule("mwcc_setup", f"rm -rf {MWCC_TMP} && mkdir -p {MWCC_TMP} && cp -p {MWCC_SRC}/* {MWCC_TMP}/",
           "copy compiler to /tmp")
    n.rule("ld", f"${{cross}}ld $ldflags -T {UNDEF_SYMS} -T {UNDEF_FUNCS} -T {LD_SCRIPT} -Map {MAP} -o $out",
           "LD $out")
    n.rule("objcopy", "${cross}objcopy -O binary $in $out", "OBJCOPY $out")
    n.rule("check", f"python3 tools/check.py $in {ORIGINAL} --map {MAP}", "CHECK $in", pool="console")
    n.rule("progress", "python3 tools/progress.py", "progress", pool="console")

    n.build(["build.ninja"], "configure", implicit=["configure.py", *CONFIG_INPUTS])
    n.lines.append("")
    # The /tmp copy is order-only: a fresh container re-copies it (cp -p keeps the
    # old mtime) without making every C object out of date.
    n.build([f"{MWCC_TMP}/mwccps2.exe"], "mwcc_setup", [MWCC_SRC / "mwccps2.exe"])
    headers = sorted(Path("include").rglob("*.h"))
    starts = {f"asm/{name}": a for a, b, name, lang in tunits if lang == "asm"}
    for obj in objs:
        src = source_for(obj)
        if src.suffix == ".s":
            start = starts.get(src.with_suffix("").as_posix())
            if start is not None and start % 16:
                n.build([obj], "as_align", [src], implicit=["include/macro.inc"],
                        variables={"align": str(start & -start)})
            else:
                n.build([obj], "as", [src], implicit=["include/macro.inc"])
        elif src.suffix == ".c":
            if not src.exists():
                sys.exit(f"configure.py: {src} missing (splat creates it for new C units)")
            u = next((u for u in units if Path("src") / f"{u['name']}.c" == src), None)
            datasects = ",".join(k for k in DATA_KINDS if u and u[k])
            n.build([obj], "cc", [src],
                    implicit=c_deps(src, headers) + ["tools/cc.py", "include/include_asm.inc", "include/macro.inc"],
                    order_only=[f"{MWCC_TMP}/mwccps2.exe"], variables={"datasects": datasects or '""'})
        else:
            sys.exit(f"configure.py: no rule for {src}")
    n.lines.append("")
    n.build([ELF], "ld", objs, implicit=[LD_SCRIPT, UNDEF_SYMS, UNDEF_FUNCS])
    n.build([BIN], "objcopy", [ELF])
    # `check` never exists as a file, so it runs (and prints OK/FAIL) every time.
    n.build(["check"], "check", [BIN])
    n.build(["progress"], "progress", [BIN])
    n.lines.append("default check")
    Path("build.ninja").write_text(n.text())


_FUNC_DEF_RE = re.compile(r"^[A-Za-z_][^;{}()#]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)
# a `//@ func_X 0xADDR` harness tag also counts: it sits above definitions the regex cannot
# see, e.g. ones made by a macro (PartsSugo6.c PS_FRAME, SceneTitle.c ST_FLAG_ADD; batch 55)
_TAG_RE = re.compile(r"^//@ (\w+) ", re.M)


def check_c_units(units: list) -> int:
    """Every function splat sees in a C unit's range must be an INCLUDE_ASM line or a
    definition in src/<unit>.c (else the code after it shifts). splat writes the
    asm of every function that is not INCLUDE_ASM to asm/matchings/<unit>/."""
    problems = 0
    for u in units:
        if u["lang"] != "c":
            continue
        src = Path("src") / f"{u['name']}.c"
        mdir = Path("asm/matchings") / u["name"]
        if not src.exists() or not mdir.is_dir():
            continue
        text = src.read_text()
        defined = set(_FUNC_DEF_RE.findall(text)) | set(_TAG_RE.findall(text))
        missing = sorted(p.stem for p in mdir.glob("*.s") if p.stem not in defined)
        for f in missing:
            print(f"configure.py: WARNING: {f} lies in {u['name']} but {src} has neither its"
                  f" INCLUDE_ASM line nor a definition")
            problems += 1
    return problems


def restat_manifest() -> None:
    """After a configure run by hand: tell ninja that build.ninja is current.

    ninja 1.12 keeps the mtime build.ninja had when ninja itself last ran the configure
    edge (.ninja_log) and re-runs configure.py while that recorded mtime is older than an
    input (config/units.csv ...), even though this run has just rewritten build.ninja: a
    promotion paid a second configure inside its ninja (batch 271). `ninja -t restat`
    records the present mtime. Not done when ninja runs this script (it logs the edge
    itself, and its log must not be rewritten under it)."""
    if os.environ.get("SW2_FROM_NINJA") or not Path(".ninja_log").exists() or not shutil.which("ninja"):
        return
    import subprocess
    r = subprocess.run(["ninja", "-t", "restat", "build.ninja"], capture_output=True, text=True)
    if r.returncode:
        print(f"configure.py: note: `ninja -t restat build.ninja` failed ({r.stderr.strip()[:200]});"
              " the next ninja may run configure.py once more")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--skip-split", action="store_true", help="reuse the existing split, only rewrite build.ninja")
    ap.add_argument("--clean", action="store_true", help="delete asm/, assets/ and build/ before splitting")
    ap.add_argument("--force", action="store_true",
                    help="split even when the split's inputs and outputs are as the last split left them")
    a = ap.parse_args()

    os.chdir(ROOT)
    if not ORIGINAL.exists():
        sys.exit(f"configure.py: {ORIGINAL} not found - extract the disc first (docs/build.md)")

    if a.clean:
        for d in ("asm", "assets", "build"):
            shutil.rmtree(d, ignore_errors=True)

    units = load_units()
    tunits = text_units(units, load_map_units())
    if not a.skip_split:
        digest = split_inputs_digest(units, tunits)
        if not a.force and stamp_is_current(digest):
            print(f"configure.py: split skipped - its inputs and outputs are as the last split left"
                  f" them ({STAMP}; --force splits anyway)")
        else:
            STAMP.unlink(missing_ok=True)
            # asm/ is entirely generated: the split starts from an empty directory beside the
            # repo, and asm/ is made equal to it, so no stale file survives (old gap files,
            # per-function files of functions that are now C) and unchanged files keep their
            # mtime.
            split_beside(units, tunits)
            write_stamp(digest)
    elif not LD_SCRIPT.exists():
        sys.exit("configure.py: --skip-split needs an existing split (run without it first)")

    check_c_units(units)
    objs = objects_from_ld_script()
    write_ninja(objs, units, tunits)
    nc = sum(1 for o in objs if o.suffix == ".o" and o.with_suffix("").suffix == ".c")
    print(f"configure.py: wrote build.ninja ({len(objs)} objects, {nc} from C)")
    restat_manifest()
    return 0


if __name__ == "__main__":
    sys.exit(main())
