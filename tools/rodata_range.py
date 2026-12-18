#!/usr/bin/env python3
"""Suggest the .rodata range a C unit must provide (config/units.csv `rodata` column).

    tools/dk.sh python3 tools/rodata_range.py tu_001F6F20
    tools/dk.sh python3 tools/rodata_range.py tu_001F6F20 --also func_001F9200   # plan ahead
    tools/dk.sh python3 tools/rodata_range.py --staging staging/Weapon.c          # a staging unit
    tools/dk.sh python3 tools/rodata_range.py Weapon --staging scratch_x/copy.c   # other file name

--staging (batch 81): for a harness-only staging file of a unit that is not in
config/units.csv yet. The C functions are the file's `//@ name 0xADDR` tags (placeholder
comments and everything else of the unit count as asm), the externs are read from the
staging file, and the unit's .text range comes from the `.text` row of config/file_map.csv
named `<Unit>.c` (the unit name is the file's name, or the positional argument; without a
row, the range is taken from the tagged functions' addresses). A staging file that joins
several rows (tags past its own row) gets the range of all the rows its tags cover (batch
245: tu_0031DDD0's four rows - before, its one jump table was reported as "no .rodata").

Folded offsets into another unit's table (batch 81): a `%lo(D_00388EC0 + 0x444)` gets its own
splat label (D_00389304), which looks like an item owned by the C function. When
config/file_map.csv has `.rodata` row(s) for the unit, items OUTSIDE them are listed as
"outside the unit's .rodata row" and do not decide the range (check that each is an offset
into an extern table of a header, e.g. types.h D_00388EC0); before, they widened the range
(StateTreasures: 0x37B110-0x389450 instead of 0x37B110-0x37B340).
Batch 89: the range also ends at the first item after its start that ANOTHER unit uses: folded
labels inside a shared table that lies within a wide file-map row (StatePreBattle's row runs to
0x389368 and holds the message table's D_00389338..) are listed as "after 0x..., the first item
another unit uses" and left out (StatePreBattle: 0x37C0A0-0x37C150, was 0x37C0A0-0x389358).

Looks at the unit's functions that are written in C (not INCLUDE_ASM in src/<unit>.c,
plus --also) and the .rodata items their original asm uses (jump tables, string
literals). Items that other units use too are left out (the C code reaches them through
an extern; they are listed as "keep it an extern"). Prints the smallest range that holds
the rest, ending at the next item so the padding after the last one is covered, and
checks every item inside it (splat's `SYM.NON_MATCHING` aliases are not listed):

  ok        used only by C functions of this unit (the C object emits it), or a jump
            table of one asm function of this unit (configure.py moves it into that
            function's INCLUDE_ASM file, mwccgap copies it)
  INCLUDE   not used by code, used by several functions of this unit, or other data
            (floats, tables) of one asm function - splat keeps those in their own .s
            (StgTexture D_0037BB08): needs an
            INCLUDE_RODATA("asm/nonmatchings/<unit>", SYM); line in the C file at its
            address position, e.g. just above the owner's INCLUDE_ASM line (works,
            StgTexture.c); or pick a smaller range
  SHARED    also used by another unit or by a C function and an asm function at once:
            avoid (reference it through an extern in C and keep it out of the range)

Needs a current split (configure.py) and build map (ninja).
"""
import argparse
import bisect
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress  # noqa: E402  (c_units, map_symbols)

RODATA = (0x374300, 0x39BF00)
INC_RE = re.compile(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', re.M)
REF_RE = re.compile(r"%(?:hi|lo|gp_rel)\(([\w.]+)\)|\.word\s+([A-Za-z_][\w.]*)")
GLABEL = re.compile(r"^glabel (\S+)", re.M)
EXTERN_RE = re.compile(r"^\s*extern\b[^;]*?\b(D_[0-9A-F]{8})\b", re.M)
TAG_RE = re.compile(r"^//@\s+(\w+)\s+(0x[0-9A-Fa-f]+)", re.M)


def file_map_rows(unit, section):
    """[(start, end)] of the rows of one section named <unit>.c in config/file_map.csv."""
    out = []
    for line in (ROOT / "config" / "file_map.csv").read_text().splitlines()[1:]:
        r = line.split(",")
        if len(r) > 4 and r[2] == section and r[4] in (unit + ".c", unit):
            out.append((int(r[0], 16), int(r[1], 16)))
    return out


def file_map_rows_text_all():
    """[(start, end)] of every .text row of config/file_map.csv."""
    out = []
    for line in (ROOT / "config" / "file_map.csv").read_text().splitlines()[1:]:
        r = line.split(",")
        if len(r) > 4 and r[2] == ".text":
            out.append((int(r[0], 16), int(r[1], 16)))
    return out


def file_map_text(unit):
    """(start, end) of the .text row named <unit>.c in config/file_map.csv, or None."""
    rows = file_map_rows(unit, ".text")
    return rows[0] if rows else None


def refs_by_function():
    """function name -> set of symbols referenced, from every asm file of the split."""
    out = {}
    files = list((ROOT / "asm").glob("*.s")) + list((ROOT / "asm").glob("*matchings/**/*.s"))
    for path in files:
        text = path.read_text()
        parts = GLABEL.split(text)
        for i in range(1, len(parts), 2):
            body = parts[i + 1]
            out.setdefault(parts[i], set()).update(a or b for a, b in REF_RE.findall(body))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--also", action="append", default=[], help="treat this function as C too")
    ap.add_argument("--staging", metavar="FILE", help="a staging/<Unit>.c file (unit not in units.csv yet)")
    a = ap.parse_args()
    syms = progress.map_symbols()
    if a.staging:
        stg = Path(a.staging)
        if not stg.is_absolute():
            stg = ROOT / stg
        if not stg.exists():
            sys.exit(f"rodata_range: {a.staging} does not exist")
        src = stg.read_text()
        a.unit = a.unit or stg.stem
        tags = TAG_RE.findall(src)
        if not tags:
            sys.exit(f"rodata_range: {a.staging} has no //@ tags")
        rng = file_map_text(a.unit)
        ads = [int(x, 16) for _, x in tags]
        if rng is None:
            rng = (min(ads), max(ads) + 1)
            print(f"  (no .text row {a.unit}.c in config/file_map.csv: range from the tags)")
        elif min(ads) < rng[0] or max(ads) >= rng[1]:
            # batch 245: a staging file that joins several file-map rows (tu_0031DDD0, four rows)
            # has tags past its own row; with the first row only, func_0031EB60 counted as
            # another unit's function and its jump table 0x398BA0 went unreported ("no .rodata")
            ext = [f for f in file_map_rows_text_all() if f[0] <= max(ads) and f[1] > min(ads)]
            rng = (min([rng[0]] + [s for s, _ in ext]), max([rng[1]] + [e for _, e in ext]))
            print(f"  (the tags reach past the .text row {a.unit}: range 0x{rng[0]:X}-0x{rng[1]:X},"
                  " the rows the tags cover)")
        t0, t1 = rng
        staged_c = {n for n, _ in tags}
    else:
        if not a.unit:
            ap.error("give a unit or --staging FILE")
        units = {n: (s, e) for n, s, e in progress.c_units()}
        if a.unit not in units:
            sys.exit(f"rodata_range: {a.unit} is not a C unit in config/units.csv"
                     " (a staging unit: --staging staging/<Unit>.c)")
        t0, t1 = units[a.unit]
        src = (ROOT / "src" / f"{a.unit}.c").read_text()
        staged_c = None
    addr_of = {k: v for k, v in syms.items()}
    refs = refs_by_function()
    # every function of the split has its asm in asm/ (C ones under asm/matchings/): a tagged
    # function missing there means configure.py is rewriting asm/ right now, and every answer
    # below would be wrong ("no .rodata" for staging/tu_00343F40.c in batch 174, whose three
    # jump tables are C) - stop instead of answering (batch 173)
    lost = sorted(n for n, _ in TAG_RE.findall(src) if n not in refs)
    if lost:
        sys.exit(f"rodata_range: asm/ has no code for {len(lost)} of the file's tagged functions"
                 f" ({', '.join(lost[:4])}{' ...' if len(lost) > 4 else ''}) - configure.py is"
                 " probably rewriting asm/ (another agent's build): run this again in a minute")
    # items the C object now emits have no name in the map: take the address from the name
    for r in {r for rs in refs.values() for r in rs}:
        m = re.search(r"_([0-9A-F]{8})$", r)
        if m and r not in addr_of:
            addr_of[r] = int(m.group(1), 16)
    asm_funcs = set(INC_RE.findall(src))
    # a `static` C function has no symbol in the build map: take its address from its name
    # (batch 89: StgAmbient's static func_0021E410 made its own jump table look shared)
    for f in refs:
        m = re.fullmatch(r"func_([0-9A-F]{8})", f)
        if m and f not in addr_of:
            addr_of[f] = int(m.group(1), 16)
    funcs = {f: addr_of.get(f) for f in refs if addr_of.get(f) is not None}
    unit_funcs = {f for f, ad in funcs.items() if t0 <= ad < t1}
    if staged_c is not None:
        c_funcs = (unit_funcs & staged_c) | set(a.also)
    else:
        c_funcs = {f for f in unit_funcs if f not in asm_funcs} | set(a.also)
    users = {}
    for f, rs in refs.items():
        for r in rs:
            users.setdefault(r, set()).add(f)
    ro_syms = sorted((v, k) for k, v in addr_of.items() if RODATA[0] <= v < RODATA[1]
                     and not k.endswith(("_START", "_END", "_SIZE", "_VRAM", ".NON_MATCHING"))
                     and not k.startswith("."))
    used = sorted({(addr_of[r], r) for f in c_funcs for r in refs.get(f, ())
                   if r in addr_of and RODATA[0] <= addr_of[r] < RODATA[1]})
    # items other units use too stay in the shared data: the C code reaches them through an
    # extern, so they do not decide the range
    # items the C file declares extern (e.g. a table not defined in C) stay in the shared
    # data too, whoever uses them
    ext = set(EXTERN_RE.findall(src))
    owned = [(ad, r) for ad, r in used
             if not (users.get(r, set()) - unit_funcs) and r not in ext]
    for ad, r in used:
        if (ad, r) not in owned:
            why = "declared extern in the C file" if r in ext else "used by other units too"
            print(f"  (0x{ad:06X} {r}: {why} - keep it an extern, not in the range)")
    # a splat label of a folded offset into another unit's table looks owned: keep the
    # items outside the unit's file-map .rodata row(s) out of the range (batch 81)
    rows = file_map_rows(a.unit, ".rodata")
    if rows:
        for ad, r in owned:
            if not any(s <= ad < e for s, e in rows):
                print(f"  (0x{ad:06X} {r}: outside the unit's .rodata row(s) in config/file_map.csv"
                      f" - a folded offset into an extern table? not in the range)")
        owned = [(ad, r) for ad, r in owned if any(s <= ad < e for s, e in rows)]
    if not owned:
        print(f"{a.unit}: its C functions use no .rodata - leave the rodata column empty")
        return 0
    start = owned[0][0]
    # the range ends at the first item after its start that another unit also uses (batch 89):
    # owned-looking items past it are splat labels of folded offsets into a shared table
    # (StatePreBattle: D_00389338.. inside the message table D_00388EC0, batch 87)
    cut = next((ad for ad, s in ro_syms if ad > start and users.get(s, set()) - unit_funcs), None)
    if cut is not None and owned[-1][0] >= cut:
        for ad, r in owned:
            if ad >= cut:
                print(f"  (0x{ad:06X} {r}: after 0x{cut:06X}, the first item another unit uses"
                      f" - a folded offset into a shared table? not in the range)")
        owned = [(ad, r) for ad, r in owned if ad < cut]
    addrs = [x for x, _ in ro_syms]
    i = bisect.bisect_right(addrs, owned[-1][0])
    end = addrs[i] if i < len(addrs) else RODATA[1]
    if cut is not None:
        end = min(end, cut)
    print(f"{a.unit}: rodata 0x{start:X}-0x{end:X}   (units.csv column: 0x{start:X}-0x{end:X})")
    worst = "ok"
    for ad, s in ro_syms:
        if not (start <= ad < end):
            continue
        u = users.get(s, set())
        inside = u & unit_funcs
        if u - unit_funcs or (inside & c_funcs and inside - c_funcs):
            st = "SHARED"
        elif not u or (len(inside) > 1 and not inside <= c_funcs):
            st = "INCLUDE"
        elif not inside <= c_funcs and not s.startswith("jtbl_"):
            st = "INCLUDE"  # splat migrates only jump tables into an asm function's file
        else:
            st = "ok"
        if st != "ok":
            worst = st if worst != "SHARED" else worst
        print(f"  0x{ad:06X} {s:24} {st:8} used by {', '.join(sorted(u)) or '-'}")
    if worst != "ok":
        print("  -> see the legend in tools/rodata_range.py --help")
    return 0


if __name__ == "__main__":
    sys.exit(main())
