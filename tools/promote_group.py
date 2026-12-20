#!/usr/bin/env python3
"""Promote a group of staging files with one configure (batch 271; queue rule "promotion in
groups"). Run in the container from the repo root:

    tools/dk.sh python3 tools/promote_group.py ROW [ROW ...] [--rows FILE] [--dry-run]

ROW   a config/units.csv row, `name,c,0xSTART-0xEND,data,rodata,sdata`, or only `name`: then the
      text range is the file-map `.text` row of that name and the data columns are empty.
--rows FILE   rows from a file, one per line ('#' starts a comment).
--dry-run     check the rows and print what would change; change nothing.

What it does, in this order:
 1. checks every row: staging/<name>.c exists, the name is not in config/units.csv, the text
    range is exactly one `.text` row of config/file_map.csv (a range over several rows is a
    join and a range off the rows' borders is a boundary change: both are refused - promote
    such a file alone, by hand, guide section 9), no overlap with a C unit or another row;
 2. inserts the rows into config/units.csv in address order; makes the name of the covered
    file-map row (every section's row with that name) and the tu_name of the functions in the
    text range equal to the unit's name;
 3. runs configure.py once (it writes the skeletons src/<name>.c);
 4. per unit: tools/promote.py <name>; moves staging/nonmatching/<name>/*.c to
    nonmatching/<name>/ (never over an existing file); tools/mwcc_try.py src/<name>.c --data;
    tools/check_parked.py on the moved files; then tools/static_scan.py for all the units;
 5. prints one table - unit, C / asm functions, data, parked, static candidates, LABELS - and
    under it details only for what is not clean, then what is left to do.
It stops before anything that needs a decision: it never makes a function static, never edits
a header or a prototype, never deletes a staging file and never commits. A unit whose
tools/promote.py fails keeps configure's skeleton (all INCLUDE_ASM: the build still matches);
fix it or take its row out again. Exit code: 0 all clean, 1 something to look at, 2 refused
(nothing changed).
"""
import csv
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
UNITS = Path("config/units.csv")
FILE_MAP = Path("config/file_map.csv")
FUNCS = Path("config/functions.csv")
PY = sys.executable


def run(*args):
    p = subprocess.run([PY, *args], cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.returncode, p.stdout.decode("utf-8", "replace")


def base(name):
    """file-map name -> unit name (configure.py's unit_basename)."""
    n = name[:-2] if name.endswith(".c") else name
    return re.sub(r"[^A-Za-z0-9_]", "_", n)


def parse_range(s):
    m = re.fullmatch(r"\s*(0x[0-9A-Fa-f]+)\s*-\s*(0x[0-9A-Fa-f]+)\s*", s)
    return (int(m.group(1), 16), int(m.group(2), 16)) if m else None


def refuse(msgs):
    print("REFUSED - nothing changed:")
    for m in msgs:
        print("  - " + m)
    sys.exit(2)


def read_rows(argv):
    rows, i = [], 0
    while i < len(argv):
        a = argv[i]
        if a == "--rows":
            for line in (ROOT / argv[i + 1]).read_text().splitlines():
                line = line.split("#", 1)[0].strip()
                if line:
                    rows.append(line)
            i += 2
            continue
        if not a.startswith("--"):
            rows.append(a)
        i += 1
    return rows


def edit_maps(fm_text, fn_text, group, renames):
    """config/file_map.csv: every row named like a key of renames gets the new name;
    config/functions.csv: every function in a unit's text range gets the unit as tu_name.
    Line edits of one field each, so every other byte stays (the evidence columns hold
    unquoted commas: a csv round trip would rewrite them). -> (fm_text, n, fn_text, n)"""
    fm_lines, fm_n = fm_text.split("\n"), 0
    for i, l in enumerate(fm_lines[1:], 1):
        parts = l.split(",", 5)
        if len(parts) > 4 and parts[4] in renames:
            parts[4] = renames[parts[4]]
            fm_lines[i] = ",".join(parts)
            fm_n += 1
    fn_lines, tu_n = fn_text.split("\n"), 0
    for i, l in enumerate(fn_lines[1:], 1):
        parts = l.split(",", 4)
        if len(parts) < 5 or not parts[0].startswith("0x"):
            continue
        a = int(parts[0], 16)
        for g in group:
            if g["text"][0] <= a < g["text"][1] and parts[3] != g["name"] and base(parts[3]) != g["name"]:
                parts[3] = g["name"]
                fn_lines[i] = ",".join(parts)
                tu_n += 1
    return "\n".join(fm_lines), fm_n, "\n".join(fn_lines), tu_n


def main():
    argv = sys.argv[1:]
    if not argv or "-h" in argv or "--help" in argv:
        print(__doc__)
        return 2
    dry = "--dry-run" in argv
    os.chdir(ROOT)
    fmap = list(csv.DictReader(FILE_MAP.open(newline="")))
    text_rows = [r for r in fmap if r["section"] == ".text"]
    units_lines = UNITS.read_text().splitlines()
    have = {}
    for l in units_lines:
        if l.strip() and not l.lstrip().startswith("#"):
            f = [x.strip() for x in next(csv.reader([l]))]
            have[f[0]] = parse_range(f[2]) if len(f) > 2 else None

    # 1. check every row
    errs, group = [], []
    for spec in read_rows(argv):
        f = [x.strip() for x in next(csv.reader([spec]))]
        name = f[0]
        if len(f) == 1:
            tr = [r for r in text_rows if base(r["name"]) == name]
            if len(tr) != 1:
                errs.append(f"{name}: {len(tr)} file-map .text rows of that name - give the full row")
                continue
            f = [name, "c", f"{tr[0]['start']}-{tr[0]['end']}", "", "", ""]
        f += [""] * (6 - len(f))
        if f[1] != "c":
            errs.append(f"{name}: lang must be c")
            continue
        rng = parse_range(f[2])
        if not rng:
            errs.append(f"{name}: bad text range {f[2]!r}")
            continue
        if not (Path("staging") / f"{name}.c").exists():
            errs.append(f"{name}: staging/{name}.c does not exist")
        if name in have:
            errs.append(f"{name}: already in {UNITS}")
        if (Path("src") / f"{name}.c").exists():
            errs.append(f"{name}: src/{name}.c exists already")
        a, b = rng
        covered = [r for r in text_rows if int(r["start"], 16) < b and int(r["end"], 16) > a]
        if len(covered) != 1 or (int(covered[0]["start"], 16), int(covered[0]["end"], 16)) != rng:
            what = ", ".join(f"{r['name']} {r['start']}-{r['end']}" for r in covered) or "no row"
            errs.append(f"{name}: 0x{a:X}-0x{b:X} is not exactly one file-map .text row ({what}): a join "
                        "or a boundary change - promote it alone, by hand")
            continue
        for other, orng in have.items():
            if orng and orng[0] < b and orng[1] > a:
                errs.append(f"{name}: overlaps the C unit {other}")
        for g in group:
            if g["text"][0] < b and g["text"][1] > a:
                errs.append(f"{name}: overlaps {g['name']} of this group")
        line = ",".join([name, "c", f"0x{a:X}-0x{b:X}", *f[3:6]])
        group.append({"name": name, "text": rng, "line": line, "old": covered[0]["name"]})
    if errs:
        refuse(errs)
    if not group:
        refuse(["no rows given"])

    # 2. config: units.csv rows in address order, file-map names, tu_names
    out, pending = [], sorted(group, key=lambda g: g["text"][0])
    for l in units_lines:
        if l.strip() and not l.lstrip().startswith("#"):
            r = have.get(next(csv.reader([l]))[0].strip())
            while pending and r and pending[0]["text"][0] < r[0]:
                out.append(pending.pop(0)["line"])
        out.append(l)
    out += [g["line"] for g in pending]
    renames = {g["old"]: g["name"] for g in group if g["old"] != g["name"] and base(g["old"]) != g["name"]}
    fm_text, fm_n, fn_text, tu_n = edit_maps(FILE_MAP.read_text(), FUNCS.read_text(), group, renames)
    print(f"rows: {', '.join(g['line'] for g in sorted(group, key=lambda g: g['text'][0]))}")
    print(f"file map: {fm_n} rows renamed ({', '.join(f'{k} -> {v}' for k, v in renames.items()) or 'none'});"
          f" functions.csv: {tu_n} tu_names set")
    if dry:
        print("dry run: nothing changed")
        return 0
    with UNITS.open("w", newline="\n") as fh:
        fh.write("\n".join(out) + "\n")
    if fm_n:
        with FILE_MAP.open("w", newline="\n") as fh:
            fh.write(fm_text)
    if tu_n:
        with FUNCS.open("w", newline="\n") as fh:
            fh.write(fn_text)

    # 3. one configure
    rc, txt = run("configure.py")
    print(next((l for l in txt.splitlines() if l.startswith("configure.py: split ")), "configure.py: (no split line)"))
    if rc:
        print(txt[-2000:])
        print("configure.py FAILED - the rows are in config/; fix or take them out again")
        return 1

    # 4. per unit
    def unit(g):
        n, res = g["name"], {"name": g["name"], "notes": []}
        rc, txt = run("tools/promote.py", n)
        res["promote"] = rc == 0 and f"wrote src/{n}.c" in txt
        if not res["promote"]:
            res["notes"].append("promote.py: " + " | ".join(txt.strip().splitlines()[:6]))
            return res
        m = re.search(r"(\d+) functions, (\d+) C \(tagged\), (\d+) INCLUDE_ASM", txt)
        res["funcs"] = f"{m.group(2)}/{m.group(3)}" if m else "?"
        moved = []
        sdir, ddir = Path("staging/nonmatching") / n, Path("nonmatching") / n
        if sdir.is_dir():
            for p in sorted(sdir.glob("*.c")):
                if (ddir / p.name).exists():
                    res["notes"].append(f"parked: {ddir / p.name} exists already - {p} not moved")
                    continue
                ddir.mkdir(parents=True, exist_ok=True)
                shutil.move(str(p), str(ddir / p.name))
                moved.append(ddir / p.name)
            if not any(sdir.iterdir()):
                sdir.rmdir()
        rc, txt = run("tools/mwcc_try.py", f"src/{n}.c", "--data", "-j", "1")
        m = re.search(r"(\d+)/(\d+) match", txt)
        lines = txt.splitlines()
        bad = [l.strip() for l in lines if re.match(r"\s+func_\w+\s+(diff|MATCH\*|missing)", l)
               or "DIFF" in l or "COMPILE ERROR" in l]
        gaps = [l.strip() for l in lines if l.strip().startswith("layout") and "GAP" in l
                and "(the build fills them)" not in l]
        ndata = sum(1 for l in lines if l.strip().startswith("data "))
        res["match"] = m.group(0) if m else "?"
        res["data"] = ("DIFF" if bad or rc else "GAP" if gaps else "OK") + (f" ({ndata})" if ndata else "")
        res["notes"] += bad[:6] + gaps[:3]
        res["labels"] = [lines[i - 1].split()[0] + " " + l.strip() for i, l in enumerate(lines)
                         if l.strip().startswith("LABELS:")]
        res["notes"] += [l.strip() for l in lines if l.strip().startswith("WARNING:")][:4]
        res["parked"] = []
        if moved:
            _, txt = run("tools/check_parked.py", *map(str, moved))
            for l in txt.splitlines():
                mm = re.match(r"\s*(OK|BROKEN)\s+(\S+)\s+(\S+)", l)
                if mm:
                    res["parked"].append(f"{Path(mm.group(3)).stem} {mm.group(2) if mm.group(1) == 'OK' else 'BROKEN'}")
                    if mm.group(1) == "BROKEN":
                        res["notes"].append("parked " + l.strip())
        return res

    with ThreadPoolExecutor(max(1, min(8, os.cpu_count() or 4))) as ex:
        results = list(ex.map(unit, sorted(group, key=lambda g: g["text"][0])))
    names = [r["name"] for r in results if r["promote"]]
    cand = {}
    if names:
        _, txt = run("tools/static_scan.py", *names)
        cur = None
        for l in txt.splitlines():
            mm = re.match(r"== (\S+): .*static candidates: (\d+)", l)
            if mm:
                cur = mm.group(1)
                cand[cur] = []
            elif cur and l.strip().startswith("OK "):
                cand[cur].append(l.split()[1])

    # 5. the table
    print()
    print(f"{'unit':<16} {'C/asm':>7} {'match':>11} {'data':<9} {'parked':<26} {'static cand.':>12} LABELS")
    clean = True
    for r in results:
        if not r["promote"]:
            clean = False
            print(f"{r['name']:<16} {'-':>7} {'-':>11} {'-':<9} {'-':<26} {'-':>12} -   promote.py FAILED")
            continue
        sc = cand.get(r["name"], [])
        parked = ", ".join(r["parked"]) or "-"
        print(f"{r['name']:<16} {r['funcs']:>7} {r['match']:>11} {r['data']:<9} {parked[:26]:<26} "
              f"{len(sc):>12} {len(r['labels']) or '-'}")
        if not r["data"].startswith("OK") or r["labels"] or any("BROKEN" in p for p in r["parked"]):
            clean = False
    details = [(r["name"], n) for r in results for n in r["notes"] + r.get("labels", [])]
    details += [(u, "static candidates: " + " ".join(c)) for u, c in cand.items() if c]
    details += [(r["name"], "parked: " + ", ".join(r.get("parked", []))) for r in results
                if len(", ".join(r.get("parked", []))) > 26]  # a failed promote.py has no "parked" (batch 265)
    if details:
        print()
        for u, n in details:
            print(f"  {u}: {n}")
    print()
    print("left to do: the static candidates you keep (tools/make_static.py, then the unit and its parked files"
          " again), step 2 (prototypes) for the group, delete each staging/<unit>.c, then one"
          " tools/commit_batch.sh build N \"...\" staging/<unit>.c ... [staging/nonmatching/<unit>] for the group")
    return 0 if clean else 1


if __name__ == "__main__":
    sys.exit(main())
