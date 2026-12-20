#!/usr/bin/env python3
"""Promote a group of staging files with one configure (batch 271; queue rule "promotion in
groups"). Run in the container from the repo root:

    tools/dk.sh python3 tools/promote_group.py ROW [ROW ...] [--rows FILE] [--join] [--note TEXT] [--dry-run]

ROW   a config/units.csv row, `name,c,0xSTART-0xEND,data,rodata,sdata`, or only `name`: then the
      text range is the file-map `.text` row of that name and the data columns are empty.
      A file-map row whose name has a suffix (`tu_00103060_pad_multitap` for the unit
      tu_00103060, `tu_00118310_dma_gs`) is not found by the unit's name alone: give the full
      unit row (`tu_00103060,c,0x103060-0x104290,,,`); the row is renamed to the unit's name.
--rows FILE   rows from a file, one per line ('#' starts a comment).
--join        (batch 283) a row's text range may cover several whole, adjacent mwcc `.text` rows
              of the file map: they become one row named like the unit (its evidence names the
              joined rows; confidence = the lowest), every other section's row of a joined name
              is renamed (evidence "; was OLD (joined into NAME)"), the functions' tu_name set.
              A staging/<old>.c of a joined row is superseded: its staging/nonmatching/<old>/
              files move to nonmatching/<name>/ too and are checked; one that is BROKEN there
              was written against the old file's context (batch 269 Part B) - copy that
              context (types, inlines, prototypes) above its //@ tag. The superseded staging
              file itself is not deleted (left to do). Without --join such a row is refused.
--note TEXT   with --join: appended to the joined row's evidence (e.g. "batch N: ...").
--dry-run     check the rows and print what would change; change nothing.

What it does, in this order:
 1. checks every row: staging/<name>.c exists, the name is not in config/units.csv, the text
    range is exactly one `.text` row of config/file_map.csv (a range over several rows is a
    join: refused without --join; a range off the rows' borders is a boundary change: always
    refused - promote such a file alone, by hand, guide section 9), no overlap with a C unit
    or another row;
 2. inserts the rows into config/units.csv in address order; makes the name of the covered
    file-map row (every section's row with that name) and the tu_name of the functions in the
    text range equal to the unit's name (--join: joins the rows first);
 3. runs configure.py once (it writes the skeletons src/<name>.c);
 4. per unit: tools/promote.py <name>; moves staging/nonmatching/<name>/*.c (and those of the
    superseded staging files) to nonmatching/<name>/ (never over an existing file);
    tools/mwcc_try.py src/<name>.c --data; tools/check_parked.py on the moved files (a moved
    file that is BROKEN gets a WARNING line); then tools/static_scan.py for all the units;
 5. prints one table - unit, C / asm functions, data, parked, static candidates, LABELS - and
    under it details only for what is not clean, then what is left to do. A function that
    nothing outside its unit uses but an INCLUDE_ASM function of the unit calls is not a
    candidate: "stays global (asm caller)" (static_scan.py's ASM lines).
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


def read_args(argv):
    """-> (rows, options). Unknown options are refused (batch 283)."""
    rows, opts, i = [], {"dry": False, "join": False, "note": ""}, 0
    while i < len(argv):
        a = argv[i]
        if a in ("--rows", "--note"):
            if i + 1 >= len(argv):
                refuse([f"{a} needs a value"])
            if a == "--rows":
                for line in (ROOT / argv[i + 1]).read_text().splitlines():
                    line = line.split("#", 1)[0].strip()
                    if line:
                        rows.append(line)
            else:
                opts["note"] = argv[i + 1]
            i += 2
            continue
        if a == "--dry-run":
            opts["dry"] = True
        elif a == "--join":
            opts["join"] = True
        elif a.startswith("--"):
            refuse([f"unknown option {a}"])
        else:
            rows.append(a)
        i += 1
    return rows, opts


CONF = {"low": 0, "medium": 1, "high": 2}


def csv_field(s):
    return '"' + s.replace('"', '""') + '"' if any(c in s for c in ',"\n') else s


def add_evidence(line, text):
    """Append text to the last (evidence) field of a file-map line, keeping its quoting."""
    if line.endswith('"'):
        return line[:-1] + text.replace('"', '""') + '"'
    return line + text if not any(c in text for c in ',"') else line + csv_field(text)[1:-1]


def edit_maps(fm_text, fn_text, group, renames, joins=None, was=None):
    """config/file_map.csv: every row named like a key of renames gets the new name;
    config/functions.csv: every function in a unit's text range gets the unit as tu_name.
    joins: {first .text line's start: (set of the joined .text lines' starts, new line)} - the
    joined rows become the one new line; was: {old name: new name} of joined rows, whose other
    rows get "; was OLD (joined into NEW)" in their evidence.
    Line edits of one field each, so every other byte stays (the evidence columns hold
    unquoted commas: a csv round trip would rewrite them). -> (fm_text, n, fn_text, n)"""
    joins, was = joins or {}, was or {}
    drop = {s for starts, _ in joins.values() for s in starts}
    fm_lines, fm_n, out = fm_text.split("\n"), 0, []
    for i, l in enumerate(fm_lines):
        parts = l.split(",", 5)
        if i and len(parts) > 4 and parts[2] == ".text" and parts[0] in drop:
            if parts[0] in joins:
                out.append(joins[parts[0]][1])
            fm_n += 1
            continue
        if i and len(parts) > 4 and parts[4] in renames:
            old = parts[4]
            parts[4] = renames[old]
            l = ",".join(parts)
            if old in was:
                l = add_evidence(l, f"; was {old} (joined into {was[old]})")
            fm_n += 1
        out.append(l)
    fm_lines = out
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
    os.chdir(ROOT)
    specs, opts = read_args(argv)
    dry = opts["dry"]
    fmap = list(csv.DictReader(FILE_MAP.open(newline="")))
    text_rows = sorted((r for r in fmap if r["section"] == ".text"), key=lambda r: int(r["start"], 16))
    fn_text0 = FUNCS.read_text()
    units_lines = UNITS.read_text().splitlines()
    have = {}
    for l in units_lines:
        if l.strip() and not l.lstrip().startswith("#"):
            f = [x.strip() for x in next(csv.reader([l]))]
            have[f[0]] = parse_range(f[2]) if len(f) > 2 else None

    def nfuncs(a, b):
        return sum(1 for l in fn_text0.split("\n")[1:] if l.startswith("0x") and a <= int(l.split(",", 1)[0], 16) < b)

    # 1. check every row
    errs, group = [], []
    for spec in specs:
        f = [x.strip() for x in next(csv.reader([spec]))]
        name = f[0]
        if len(f) == 1:
            tr = [r for r in text_rows if base(r["name"]) == name]
            if len(tr) != 1:
                # batch 283: a file-map row whose name has a suffix needs the full unit row
                sfx = [r for r in text_rows if base(r["name"]).startswith(name + "_")]
                hint = "".join(f"; the row {r['name']} - give the full row "
                               f"{name},c,0x{int(r['start'], 16):X}-0x{int(r['end'], 16):X},,," for r in sfx[:2])
                errs.append(f"{name}: {len(tr)} file-map .text rows of that name{hint or ' - give the full row'}")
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
        what = ", ".join(f"{r['name']} {r['start']}-{r['end']}" for r in covered) or "no row"
        borders = bool(covered) and int(covered[0]["start"], 16) == a and int(covered[-1]["end"], 16) == b \
            and all(int(p["end"], 16) == int(q["start"], 16) for p, q in zip(covered, covered[1:]))
        if not borders:
            errs.append(f"{name}: 0x{a:X}-0x{b:X} is not whole file-map .text rows ({what}): a boundary "
                        "change - promote it alone, by hand (guide section 9)")
            continue
        if len(covered) > 1 and not opts["join"]:
            errs.append(f"{name}: 0x{a:X}-0x{b:X} covers {len(covered)} file-map .text rows ({what}): a join "
                        "- give --join (or promote it alone, by hand)")
            continue
        if len(covered) > 1:
            other = [r["name"] for r in covered if r["compiler"] != "mwcc"]
            if other:
                errs.append(f"{name}: --join: the rows {', '.join(other)} are not mwcc rows")
                continue
        for other, orng in have.items():
            if orng and orng[0] < b and orng[1] > a:
                errs.append(f"{name}: overlaps the C unit {other}")
        for g in group:
            if g["text"][0] < b and g["text"][1] > a:
                errs.append(f"{name}: overlaps {g['name']} of this group")
        line = ",".join([name, "c", f"0x{a:X}-0x{b:X}", *f[3:6]])
        g = {"name": name, "text": rng, "line": line, "old": covered[0]["name"], "rows": covered,
             "olds": [r["name"] for r in covered], "superseded": []}
        if len(covered) > 1:
            conf = min((r["confidence"] for r in covered), key=lambda c: CONF.get(c, 0))
            ev = "joined by tools/promote_group.py --join: the rows " + ", ".join(
                f"{r['name']} ({r['start']}-{r['end']}, {nfuncs(int(r['start'], 16), int(r['end'], 16))} funcs)"
                for r in covered) + f"; {nfuncs(a, b)} funcs" + (f"; {opts['note']}" if opts["note"] else "")
            g["joinline"] = ",".join([covered[0]["start"], covered[-1]["end"], ".text", "mwcc", name, conf,
                                      csv_field(ev)])
            g["superseded"] = [base(r["name"]) for r in covered if base(r["name"]) != name
                               and (Path("staging") / f"{base(r['name'])}.c").exists()]
        group.append(g)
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
    renames = {o: g["name"] for g in group for o in g["olds"] if o != g["name"] and base(o) != g["name"]}
    joins = {g["rows"][0]["start"]: ({r["start"] for r in g["rows"]}, g["joinline"]) for g in group if "joinline" in g}
    was = {o: g["name"] for g in group if "joinline" in g for o in g["olds"] if o != g["name"] and base(o) != g["name"]}
    fm_text, fm_n, fn_text, tu_n = edit_maps(FILE_MAP.read_text(), fn_text0, group, renames, joins, was)
    print(f"rows: {', '.join(g['line'] for g in sorted(group, key=lambda g: g['text'][0]))}")
    print(f"file map: {fm_n} rows changed ({', '.join(f'{k} -> {v}' for k, v in renames.items()) or 'no renames'});"
          f" functions.csv: {tu_n} tu_names set")
    for g in group:
        if "joinline" in g:
            print(f"join {g['name']}: {len(g['rows'])} .text rows -> {g['joinline']}")
            if g["superseded"]:
                print(f"  superseded staging files: {', '.join(f'staging/{s}.c' for s in g['superseded'])}"
                      " (their staging/nonmatching/ files move along; the files stay - delete them by hand)")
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
        moved, came = [], {}
        ddir = Path("nonmatching") / n
        for src_unit in [n] + g["superseded"]:
            sdir = Path("staging/nonmatching") / src_unit
            if not sdir.is_dir():
                continue
            for p in sorted(sdir.glob("*.c")):
                if (ddir / p.name).exists():
                    res["notes"].append(f"parked: {ddir / p.name} exists already - {p} not moved")
                    continue
                ddir.mkdir(parents=True, exist_ok=True)
                shutil.move(str(p), str(ddir / p.name))
                moved.append(ddir / p.name)
                came[(ddir / p.name).as_posix()] = src_unit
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
        res["parked"], res["warn"] = [], []
        if moved:
            _, txt = run("tools/check_parked.py", *[p.as_posix() for p in moved])
            for l in txt.splitlines():
                ok = re.match(r"\s*OK\s+(\S+)\s+(\S+)", l)
                bad = re.match(r"\s*BROKEN\s+(\S+)\s+(?:\[[^\]]*\])?\s*(.*)", l)
                if ok:
                    res["parked"].append(f"{Path(ok.group(2)).stem} {ok.group(1)}")
                elif bad:
                    # batch 283: a moved parked file that no longer compiles is a WARNING line;
                    # one of a superseded staging file was written against that file's context
                    path, src_unit = bad.group(1), came.get(bad.group(1), n)
                    res["parked"].append(f"{Path(path).stem} BROKEN")
                    why = (f"written against staging/{src_unit}.c (superseded by the join): copy its context "
                           f"(types, inlines, prototypes) above the file's //@ tag (batch 269 Part B)"
                           if src_unit != n else "it compiled against staging/" + n + ".c: compare the unit's "
                           "head with the staging file's")
                    res["warn"].append(f"WARNING parked {path} is BROKEN after the move ({bad.group(2)[:120]}) - {why}")
        return res

    with ThreadPoolExecutor(max(1, min(8, os.cpu_count() or 4))) as ex:
        results = list(ex.map(unit, sorted(group, key=lambda g: g["text"][0])))
    names = [r["name"] for r in results if r["promote"]]
    cand, asmg = {}, {}
    if names:
        _, txt = run("tools/static_scan.py", *names)
        cur = None
        for l in txt.splitlines():
            mm = re.match(r"== (\S+): .*static candidates: (\d+)", l)
            if mm:
                cur = mm.group(1)
                cand[cur], asmg[cur] = [], []
            elif cur and l.strip().startswith("OK "):
                cand[cur].append(l.split()[1])
            elif cur and l.strip().startswith("ASM "):
                # batch 283: only an INCLUDE_ASM function of the unit calls it - stays global
                mm = re.match(r"\s*ASM\s+(\S+).*\(asm caller ([^)]*)\)", l)
                if mm:
                    asmg[cur].append(f"{mm.group(1)} ({mm.group(2)})")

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
    details += [(u, "stays global (asm caller): " + ", ".join(c)) for u, c in asmg.items() if c]
    details += [(r["name"], "parked: " + ", ".join(r.get("parked", []))) for r in results
                if len(", ".join(r.get("parked", []))) > 26]  # a failed promote.py has no "parked" (batch 265)
    warns = [(r["name"], w) for r in results for w in r.get("warn", [])]
    if details or warns:
        print()
        for u, n in details + warns:
            print(f"  {u}: {n}")
    sup = [s for g in group for s in g["superseded"]]
    paths = [f"staging/{g['name']}.c" for g in sorted(group, key=lambda g: g["text"][0])] + \
            [f"staging/{s}.c" for s in sup] + \
            [f"staging/nonmatching/{u}" for g in group for u in [g["name"]] + g["superseded"]]
    print()
    print("left to do: the static candidates you keep (tools/make_static.py, then the unit and its parked files"
          " again), step 2 (prototypes) for the group, delete each staging/<unit>.c"
          + (" and the superseded " + ", ".join(f"staging/{s}.c" for s in sup) if sup else "")
          + (", repair the BROKEN parked files" if warns else "")
          + ", then one tools/commit_batch.sh build N \"...\" with the paths (those that changed): " + " ".join(paths))
    return 0 if clean else 1


if __name__ == "__main__":
    sys.exit(main())
