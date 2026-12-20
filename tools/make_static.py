#!/usr/bin/env python3
"""make_static.py src/<Unit>.c func_X [func_Y ...] [--dry]: give each named global C function of
the unit `static` linkage (batch 177) - its definition line gets `static `, a non-static
prototype of it in the same file (one or several lines) becomes `static` too; a real use above
the definition with no prototype in the file gets a static prototype above the first user. Prints
what it did, and the headers in include/ / src/ that still name the function (a declaration
there conflicts: keep that function global). Candidates: tools/static_scan.py.

    tools/dk.sh python3 tools/make_static.py src/tu_001E2F60.c func_001E3100 func_001E3140
"""
import re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent

args = sys.argv[1:]
# batch 289: --help / -h print this usage (it was taken as the file name); no arguments or an
# unknown option is refused with the usage instead of a traceback
if "--help" in args or "-h" in args:
    print(__doc__.strip())
    sys.exit(0)
dry = "--dry" in args
args = [a for a in args if a != "--dry"]
bad = [a for a in args if a.startswith("-")]
if bad or len(args) < 2:
    sys.exit(("make_static.py: unknown option %s\n" % " ".join(bad) if bad else "")
             + "usage: make_static.py src/<Unit>.c func_X [func_Y ...] [--dry]   (--help: the whole text)")
path = Path(args[0])
if not path.is_absolute():
    path = ROOT / path
if not path.is_file():
    sys.exit("make_static.py: no such file: %s" % args[0])
funcs = args[1:]
text = path.read_text()
lines = text.split("\n")


def strip_comments(t):
    # batch 189: the header check below looks for `name (`; a comment such as
    # `func_0018D520 (batch 23)` is no declaration, so comments are removed first
    t = re.sub(r"/\*.*?\*/", " ", t, flags=re.S)
    return re.sub(r"//[^\n]*", "", t)


hdrs = {p: strip_comments(p.read_text(errors="replace")) for p in list((ROOT / "include").glob("*.h")) + list((ROOT / "src").glob("*.h"))}

protos_to_add = []
for f in funcs:
    # definition: column-0 line containing f( and the (multi-line) signature ends with {
    di = None
    for i, l in enumerate(lines):
        if l[:1] in (" ", "\t", "#", "/", "*", "") or l.startswith("static"):
            continue
        if re.search(r"\b" + f + r"\s*\(", l):
            # find the line with the opening brace (signature may span lines)
            j = i
            sig = l
            while "{" not in lines[j] and ";" not in lines[j] and j < i + 6:
                j += 1
                sig += " " + lines[j].strip()
            if "{" in lines[j] and ";" not in sig.split("{")[0]:
                di = i
                break
    if di is None:
        print(f"{f}: definition not found (already static?)")
        continue
    sig = lines[di]
    j = di
    while "{" not in lines[j]:
        j += 1
        sig += " " + lines[j].strip()
    sig = sig.split("{")[0].strip()
    lines[di] = "static " + lines[di]
    # same-file prototypes
    np = 0
    for i, l in enumerate(lines):
        if i == di:
            continue
        m = re.match(r"^(extern\s+)?([A-Za-z_][^;(){}=]*\b" + f + r"\s*\(.*)$", l)
        if m and not l.startswith("static"):
            j = i
            st = l
            while ";" not in lines[j] and "{" not in lines[j] and j < i + 4:
                j += 1
                st += lines[j]
            if ";" in st and "{" not in st.split(";")[0]:
                lines[i] = "static " + m.group(2)
                np += 1
    # used above the definition without a prototype?
    first_use = None
    nocom = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), "\n".join(lines), flags=re.S)
    nocom = re.sub(r"//[^\n]*", "", nocom).split("\n")
    for i, l in enumerate(nocom[:di]):
        if re.search(r"\b" + f + r"\b", l):
            first_use = i
            break
    add = ""
    if first_use is not None and np == 0:
        k = first_use
        while k > 0 and not lines[k].startswith("//@") and not (lines[k][:1] not in (" ", "\t", "}", "{", "") and "(" in lines[k] and not lines[k].startswith("#")):
            k -= 1
        if k > 0 and lines[k - 1].startswith("//@"):
            k -= 1
        protos_to_add.append((k, "static " + sig + ";"))
        add = f" +proto@{k + 1}"
    hs = [p.name for p, t in hdrs.items() if re.search(r"\b" + f + r"\s*\(", t)]
    print(f"{f}: static (def line {di + 1}, protos {np}{add}){' HEADER: ' + ' '.join(hs) if hs else ''}")
for k, p in sorted(protos_to_add, key=lambda x: -x[0]):
    lines[k:k] = [p]
if not dry:
    path.write_bytes("\n".join(lines).encode())
