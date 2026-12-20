#!/usr/bin/env python3
"""static_scan.py [-v] [--staging] [UNIT ...]: global C functions of a C unit that no other unit
references - candidates for `static` (batch 177). A reference is a jal / j / %hi / %lo / .word in
any asm of another unit (asm/matchings holds the original asm of the C functions, so C callers
count too), a .word in any data file (a table: never a candidate; since batch 263 also a raw
word of a data file that equals the function's address, e.g. the mode table), or a call / non-call use in
another src/*.c (prototypes do not count); with --staging also in staging/*.c (batch 245: off by
default - a promoted staging file still on disk made its own unit's callers look external, batch
243). Default units: every C unit with parked files in nonmatching/<unit>/. -v also lists the EXT
(used outside) and TBL (address in a table) ones. ASM (always listed, batch 283): nothing outside
the unit uses it, but an INCLUDE_ASM function of the unit calls it - "stays global (asm caller)",
not counted as a candidate. --tbl-statics: instead, every `static` C
function of src/*.c whose address is in a data table (batch 263: 110, 102 of them raw words of
the mode table of tu_00100240 - another unit's table, so the original had them global; they match
all the same. A table of the function's own unit allows `static`).

    tools/dk.sh python3 tools/static_scan.py tu_001E2F60 StateShop      # ~7 s
    tools/dk.sh python3 tools/make_static.py src/<Unit>.c func_X ...      # then apply them

Static C callees change their callers' code (docs/guide/idioms.md "Static callee keeps registers"; batch
177 made 630 of them static, docs/notes/batch177.md): check the unit with mwcc_try --data and
its parked files with tools/check_parked.sh afterwards and keep only what still matches.
"""
import csv, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent

rows = list(csv.DictReader((ROOT / "config/functions.csv").open()))
unit_of = {r["name"]: r["tu_name"][:-2] if r["tu_name"].endswith(".c") else r["tu_name"] for r in rows}

DEF = re.compile(r"^(?!static\b)(?![ \t])([A-Za-z_][\w \t\*]*?)\b(func_[0-9A-Fa-f]{8})\s*\(([^;{]*)\)\s*\{", re.M)
SDEF = re.compile(r"^static\b[^;{=]*\b(func_[0-9A-Fa-f]{8})\s*\(([^;{]*)\)\s*\{", re.M)
TOK = re.compile(r"\bfunc_[0-9A-Fa-f]{8}\b")
# batch 263: a table whose words splat printed as raw numbers (`.float` / `.word 0x...`, e.g. the
# mode table at 0x374380 in rodata_00374300) holds function addresses without a symbol; the
# raw-bytes column of a data line (`/* off vram BYTES */`, little-endian) is decoded too.
RAW = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/")
name_at = {int(r["addr"], 16): r["name"] for r in rows if r["name"].startswith("func_")}

args = sys.argv[1:]
verbose = "-v" in args
with_staging = "--staging" in args
tbl_statics = "--tbl-statics" in args
args = [a for a in args if a not in ("-v", "--staging", "--tbl-statics")]
units = args or sorted(p.name for p in (ROOT / "nonmatching").iterdir() if p.is_dir() and (ROOT / "src" / (p.name + ".c")).exists())

# index: name -> list of (kind, where)
idx = {}
for p in (ROOT / "asm").glob("**/*.s"):
    rel = p.relative_to(ROOT).as_posix()
    cur = None
    isdata = rel.startswith("asm/data/")
    for line in p.read_text(errors="replace").splitlines():
        if line.startswith("glabel "):
            cur = line.split()[1]
            continue
        if isdata and "func_" not in line:
            m = RAW.search(line)
            if m and int(m.group(1), 16) % 4 == 0:
                v = int.from_bytes(bytes.fromhex(m.group(2)), "little")
                if v in name_at:
                    idx.setdefault(name_at[v], []).append(("data", rel + ":raw"))
            continue
        if "func_" not in line or line[:1] not in " \t":
            continue
        for t in TOK.findall(line):
            if isdata:
                idx.setdefault(t, []).append(("data", rel))
            elif ".word" in line:
                idx.setdefault(t, []).append(("word", f"{cur}@{rel}"))
            else:
                idx.setdefault(t, []).append(("asm", cur))
# batch 245: staging/*.c only with --staging - a promoted staging file still on disk made its own
# unit's callers look external (batch 243). Nothing is lost without them: a staging unit's
# functions are still asm in the build, so their calls are in the asm index above already
srcs = {p: p.read_text(errors="replace") for p in list((ROOT / "src").glob("*.c"))
        + (list((ROOT / "staging").glob("*.c")) if with_staging else [])}
PROTO = re.compile(r"^\s*(extern\s+|static\s+)?[\w \*]+\bfunc_[0-9A-Fa-f]{8}\s*\([^)]*\)\s*;")
def _blank_comments(t):
    # batch 179: a name inside a multi-line comment's continuation line counted as a use
    # (func_00347B30 came out TBL); blank every comment, keeping the line breaks.
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)


for p, t in srcs.items():
    rel = p.relative_to(ROOT).as_posix()
    t = _blank_comments(t)
    for ln in t.splitlines():
        s = ln.strip()
        if s.startswith("//") or s.startswith("/*") or s.startswith("*"):
            continue
        if "func_" not in ln:
            continue
        for m in TOK.finditer(ln):
            t2 = m.group(0)
            after = ln[m.end():]
            if re.match(r"\s*\(", after):
                if PROTO.match(ln):
                    continue
                # definition line?
                if re.search(r"\)\s*\{\s*$", ln) and ln[:1] not in " \t":
                    continue
                idx.setdefault(t2, []).append(("ccall", rel))
            else:
                idx.setdefault(t2, []).append(("cuse", rel))

if tbl_statics:
    n = 0
    for p in sorted((ROOT / "src").glob("*.c")):
        for m in SDEF.finditer(p.read_text(errors="replace")):
            tab = sorted({w for k, w in idx.get(m.group(1), []) if k in ("word", "data")})
            if tab:
                n += 1
                print(f"   {p.relative_to(ROOT).as_posix()}  {m.group(1)}  {tab[:2]}")
    print(f"static C functions with their address in a data table: {n}")
    sys.exit(0)

INC = re.compile(r'^\s*INCLUDE_ASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\)', re.M)
for u in units:
    path = ROOT / "src" / (u + ".c")
    rel_own = path.relative_to(ROOT).as_posix()
    text = path.read_text(errors="replace")
    defs = [m.group(2) for m in DEF.finditer(text)]
    sdefs = [m.group(1) for m in SDEF.finditer(text)]
    inc_asm = set(INC.findall(text))   # batch 283: the unit's INCLUDE_ASM functions
    res = []
    for f in defs:
        if unit_of.get(f) != u:
            continue
        ext, tab, asmc = [], [], []
        for kind, where in idx.get(f, []):
            if kind == "asm":
                if where != f and unit_of.get(where) != u:
                    ext.append(f"{where}({unit_of.get(where)})")
                elif where != f and where in inc_asm:
                    asmc.append(where)
            elif kind == "word" or kind == "data":
                tab.append(where)
            elif kind == "ccall":
                if where != rel_own:
                    ext.append(where + ":call")
            elif kind == "cuse":
                (tab if where == rel_own else ext).append(where + ":use")
        # batch 283: ASM = no use outside the unit, but an INCLUDE_ASM function of the unit calls
        # it: it stays global (the real-build lane's standing line 1), not a candidate
        st = "EXT" if ext else "TBL" if tab else "ASM" if asmc else "OK"
        res.append((f, st, sorted(set(ext)), sorted(set(tab)), sorted(set(asmc))))
    ok = [r for r in res if r[1] == "OK"]
    nasm = sum(1 for r in res if r[1] == "ASM")
    print(f"== {u}: {len(defs)} global C defs, {len(sdefs)} static; static candidates: {len(ok)}"
          + (f"; stays global (asm caller): {nasm}" if nasm else ""))
    for f, st, ext, tab, asmc in res:
        if st == "ASM":
            print(f"   ASM  {f} stays global (asm caller {', '.join(asmc[:3])})")
        elif st == "OK" or verbose:
            print(f"   {st:4} {f} {ext[:3] if st == 'EXT' else ''}{tab[:3] if st == 'TBL' else ''}")
