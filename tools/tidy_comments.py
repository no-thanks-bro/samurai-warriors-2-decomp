#!/usr/bin/env python3
"""tidy_comments.py [--apply] [src/X.c ...] - stale comments in src/ (batch 283). Comments only:
no code byte changes.

    tools/dk.sh python3 tools/tidy_comments.py              # report, every src/*.c
    tools/dk.sh python3 tools/tidy_comments.py --apply      # write the fixes, report the rest

Two kinds of stale comment:

1. A parked marker of a function that matches now: a comment block (one `/* */` comment, or a run
   of `//` lines) that names `nonmatching/<Unit>/func_X(.c)` files which all no longer exist, every
   named function is C now, and the block is a parked marker ("PARKED", "NON-MATCHING", "best
   attempt", "Re-run" / "Check:" lines). --apply drops the block and the blank lines between it
   and the next line, as tools/check_fixes.py --apply does for a fix it puts in. A named parked
   file that moved (exactly one file of that name in another nonmatching/ or staging/nonmatching/
   folder - a join, a promotion) gets its new path instead (MOVED). A block that names a missing
   parked file but is not a marker (a description that mentions it), or names one of an asm
   function that exists nowhere, is reported only (NOTE / MISSING).
2. An "(asm)" mark on a declaration of a function that is C now: `void func_X(...);  /* tu_Y (asm) */`
   (the comment on the declaration's last line, or alone on the next line) becomes
   `/* <unit>.c */` - the unit the function is in now (config/units.csv), which also corrects an
   old owner name (a join) - and "(asm)" without an owner name becomes "(<unit>.c)". A group
   header `/* tu_Y (asm) */` alone on its line is rewritten when every function declared below it
   (up to the next blank or comment line) is C in one unit. Other "(asm)" text about functions
   that are C now is reported (ASMTEXT).

A function is C when its address lies in a C unit of config/units.csv and src/<unit>.c has no
INCLUDE_ASM line for it. Exit 0; the report ends with a count line.
"""
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FUNC = re.compile(r"\bfunc_[0-9A-Fa-f]{8}\b")
PARKED = re.compile(r"((?:staging/)?nonmatching)/(\w+)/(func_[0-9A-Fa-f]{8})(?:\.c)?\b")
MARKER = re.compile(r"PARKED|NON-MATCHING|NONMATCHING|best attempt|Re-run|Check:|re-run", re.I)
INC = re.compile(r'^\s*INCLUDE_ASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\)', re.M)


def c_state():
    """-> (unit_of_addr(addr) -> unit or None, is_c(name) -> bool, unit_of(name) -> unit or None)"""
    units = []
    for l in (ROOT / "config/units.csv").read_text().splitlines():
        if not l.strip() or l.lstrip().startswith("#"):
            continue
        f = [x.strip() for x in next(csv.reader([l]))]
        if len(f) > 2 and f[1] == "c":
            m = re.fullmatch(r"(0x[0-9A-Fa-f]+)-(0x[0-9A-Fa-f]+)", f[2])
            if m:
                units.append((int(m.group(1), 16), int(m.group(2), 16), f[0]))
    C_UNITS.update(u for _, _, u in units)
    addr = {}
    with (ROOT / "config/functions.csv").open(newline="") as fh:
        for r in csv.DictReader(fh):
            addr[r["name"]] = int(r["addr"], 16)
    asm = {}
    for _, _, u in units:
        p = ROOT / "src" / f"{u}.c"
        asm[u] = set(INC.findall(p.read_text(encoding="latin-1"))) if p.exists() else None

    def unit_of(name):
        a = addr.get(name)
        if a is None:
            return None
        for s, e, u in units:
            if s <= a < e:
                return u
        return None

    def is_c(name):
        u = unit_of(name)
        return bool(u) and asm.get(u) is not None and name not in asm[u]
    return unit_of, is_c


def comment_blocks(text):
    """(start, end) of each comment block that starts a line: one /* */ comment (alone on its
    lines) or a run of // lines (not //@)."""
    out, i, n = [], 0, len(text)
    lines = text.split("\n")
    pos, k = [], 0
    for l in lines:
        pos.append(k)
        k += len(l) + 1
    j = 0
    while j < len(lines):
        s = lines[j].lstrip()
        if s.startswith("/*"):
            st = pos[j]
            e = text.find("*/", st + len(lines[j]) - len(s))
            if e < 0:
                break
            e += 2
            el = text.count("\n", 0, e)
            rest = text[e:pos[el] + len(lines[el])] if el < len(lines) else ""
            if not rest.strip():
                out.append((st, pos[el] + len(lines[el]) + 1))
            j = el + 1
            continue
        if s.startswith("//") and not s.startswith("//@"):
            st, j0 = pos[j], j
            while j < len(lines) and lines[j].lstrip().startswith("//") and not lines[j].lstrip().startswith("//@"):
                j += 1
            out.append((st, pos[j - 1] + len(lines[j - 1]) + 1))
            continue
        j += 1
    return out


def tidy_parked(text, rel, is_c, report):
    """Drop stale parked markers, correct moved parked paths. -> new text, number of blocks changed"""
    drops, moves = [], []
    for st, en in comment_blocks(text):
        block = text[st:en]
        paths = PARKED.findall(block)
        if not paths:
            continue
        missing = [(d, u, f) for d, u, f in paths if not (ROOT / d / u / f"{f}.c").exists()]
        if not missing:
            continue
        line = text.count("\n", 0, st) + 1
        # a parked file that moved (a join, a promotion): exactly one file of that name elsewhere
        moved = {}
        for d, u, f in missing:
            c = sorted(p.relative_to(ROOT).as_posix() for p in list((ROOT / "nonmatching").glob(f"*/{f}.c"))
                       + list((ROOT / "staging/nonmatching").glob(f"*/{f}.c")))
            if len(c) == 1:
                moved[f"{d}/{u}/{f}"] = c[0][:-2]
        if len(moved) == len({f"{d}/{u}/{f}" for d, u, f in missing}):
            nb = block
            for old, new in moved.items():
                nb = re.sub(re.escape(old) + r"(?=\.c\b|\b)", new, nb)
            # only this block changes; its length may differ - applied after the drops below
            moves.append((st, en, nb))
            for old, new in moved.items():
                report.append(f"MOVED    {rel}:{line}: {old}.c -> {new}.c")
            continue
        if len(missing) < len(paths):
            report.append(f"NOTE     {rel}:{line}: names {len(missing)} missing of {len(paths)} parked files "
                          f"({', '.join(f'{d}/{u}/{f}' for d, u, f in missing[:2])})")
            continue
        asm = [f for _, _, f in missing if not is_c(f)]
        if asm:
            report.append(f"MISSING  {rel}:{line}: the parked file of {', '.join(sorted(set(asm)))} (still asm) "
                          f"does not exist")
            continue
        if not MARKER.search(block):
            report.append(f"NOTE     {rel}:{line}: names the missing "
                          f"{', '.join(sorted({f'{d}/{u}/{f}.c' for d, u, f in missing}))} (not a parked marker - left as it is)")
            continue
        # the blank lines after the block go with it
        k = en
        while True:
            nl = text.find("\n", k)
            if nl < 0 or text[k:nl].strip():
                break
            k = nl + 1
        drops.append((st, k, line, block.count("\n")))
        report.append(f"PARKED   {rel}:{line}: stale parked marker, {block.count(chr(10))} line(s)")
    edits = sorted([(st, k, "") for st, k, _, _ in drops] + moves, reverse=True)
    for st, k, new in edits:
        text = text[:st] + new + text[k:]
    return text, len(drops) + len(moves)


OWNER_ASM = re.compile(r"(\b[\w.]+)\s+\(asm\)")


def fix_mark(comment, unit):
    """'tu_Y (asm)...' -> 'unit.c...'; '(asm)' alone -> '(unit.c)'."""
    new = OWNER_ASM.sub(lambda m: f"{unit}.c", comment, count=1)
    if new == comment:
        new = comment.replace("(asm)", f"({unit}.c)", 1)
    return new


def tidy_asm_marks(text, rel, unit_of, is_c, report):
    lines = text.split("\n")
    n = 0
    for i, l in enumerate(lines):
        if "(asm)" not in l:
            continue
        ci = l.find("/*")
        if ci < 0 or "(asm)" not in l[ci:]:
            ci = l.find("//")
            if ci < 0 or "(asm)" not in l[ci:]:
                continue
        code, com = l[:ci], l[ci:]
        if code.strip():
            # a declaration that ends on this line (collected backwards over up to 4 lines)
            if not code.rstrip().endswith(";"):
                continue
            names = decl_names(lines, i, code)
        elif HEADER.fullmatch(l.strip()):
            if l[:1] in " \t" and i > 0 and lines[i - 1].rstrip().endswith(";"):
                names = decl_names(lines, i - 1, lines[i - 1])   # indented under a long declaration
            else:
                names = group_names(lines, i)                    # a group header at column 0
        else:
            fs = sorted({f for f in FUNC.findall(l) if is_c(f)})
            us = sorted({m.group(1)[:-2] if m.group(1).endswith(".c") else m.group(1)
                         for m in OWNER_ASM.finditer(l)} & C_UNITS)
            if fs or us:
                report.append(f"ASMTEXT  {rel}:{i + 1}: '(asm)' with {', '.join(fs[:3] + us[:2])} C now: "
                              f"{l.strip()[:90]}")
            continue
        if not names:
            continue
        us = {unit_of(f) for f in names}
        if len(us) != 1 or not all(is_c(f) for f in names):
            continue
        u = us.pop()
        new = code + fix_mark(com, u)
        if new != l:
            report.append(f"ASM      {rel}:{i + 1}: {', '.join(names[:3])}{' ...' if len(names) > 3 else ''}: "
                          f"{com.strip()[:60]} -> {fix_mark(com, u).strip()[:60]}")
            lines[i] = new
            n += 1
    return "\n".join(lines), n


HEADER = re.compile(r"/\*\s*[\w.]+\s+\(asm\)\s*\*/")
C_UNITS = set()


def decl_names(lines, i, code):
    """The functions a declaration ending on line i declares (func_X followed by '(')."""
    stmt, j = code, i
    while not any(re.match(r"\s*\(", stmt[m.end():]) for m in FUNC.finditer(stmt)):
        j -= 1
        if j < 0 or i - j > 4 or not lines[j].strip() or lines[j].rstrip().endswith((";", "{", "}", "*/")):
            return []
        stmt = lines[j] + " " + stmt
    return [m.group(0) for m in FUNC.finditer(stmt) if re.match(r"\s*\(", stmt[m.end():])]


def group_names(lines, i):
    """The functions declared below a group-header comment, up to a blank or a comment line."""
    names = []
    for l in lines[i + 1:i + 40]:
        s = l.strip()
        if not s or s.startswith(("/*", "//", "#")):
            break
        names += [m.group(0) for m in FUNC.finditer(l) if re.match(r"\s*\(", l[m.end():])]
    return names


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0
    apply = "--apply" in argv
    bad = [a for a in argv if a.startswith("--") and a != "--apply"]
    if bad:
        print(f"unknown option {bad[0]}")
        return 2
    files = [Path(a) for a in argv if not a.startswith("--")] or sorted((ROOT / "src").glob("*.c"))
    unit_of, is_c = c_state()
    report, np, na, changed = [], 0, 0, []
    for p in files:
        p = p if p.is_absolute() else ROOT / p
        if p.name.startswith("tmp"):
            continue
        rel = p.relative_to(ROOT).as_posix()
        text = p.read_text(encoding="latin-1")
        new, k1 = tidy_parked(text, rel, is_c, report)
        new, k2 = tidy_asm_marks(new, rel, unit_of, is_c, report)
        np, na = np + k1, na + k2
        if new != text:
            changed.append(rel)
            if apply:
                with open(p, "w", encoding="latin-1", newline="\n") as fh:
                    fh.write(new)
    for r in report:
        print(r)
    print(f"stale parked markers: {np}; (asm) marks: {na}; files {'changed' if apply else 'to change'}: "
          f"{len(changed)}{'' if apply else ' (report only - --apply writes them)'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
