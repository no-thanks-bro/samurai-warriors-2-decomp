#!/usr/bin/env python3
"""Write one version of a --variants file into the unit's C file (batch 73).

    tools/dk.sh python3 tools/apply_variant.py src/Unit.c scratch_x/v.c NAME [--func-only] [--dry]

Takes the version `//== NAME` of the variants file (the shared text before the first `//==`
line goes in front of it, as mwcc_try.py --variants does) and puts it in place of the
function's INCLUDE_ASM line, placeholder comment or //@-tagged definition in the unit file,
with the `//@ func_X 0xADDR` tag line directly above the function's definition (typedefs,
externs and inlines of the shared text or the version stay above the tag) - the same text
mwcc_try.py compiles, so the file then compiles exactly as the version that matched. --dry
prints the result instead.

--func-only (batch 93): take only the function itself - from its definition line to the
first `}` in column 0 after it - and leave out the shared head (comments, typedefs, externs,
inlines a fix file carries for its own check) and any helper text of the version around the
function. The lines left out (comments not counted) are listed on stderr: put the ones the
unit lacks into its lists by hand (one enum type per unit, batch 91). Use it for fix files
whose head duplicates the unit's own declarations (staging/fixes/*.c).

Check afterwards with `mwcc_try.py src/Unit.c --data` (the version's prototypes / externs of
the shared text land in front of the function: move them to the unit's lists if you like).
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mwcc_try  # noqa: E402


def def_line(name, text):
    """Match of the definition line of `name` in text (a line starting in column 0 that names
    the function with a `(` and has no `;`), or None."""
    return re.search(r"^[A-Za-z_][^\n;]*\b%s\s*\([^\n;]*$" % re.escape(name), text, re.M)


def code_lines(text):
    """The non-empty lines of text that are not comment-only lines."""
    out, in_c = [], False
    for ln in text.splitlines():
        s = ln.strip()
        if in_c:
            if "*/" in s:
                in_c = False
                s = s.split("*/", 1)[1].strip()
            else:
                continue
        if not s or s.startswith("//"):
            continue
        if s.startswith("/*"):
            if "*/" not in s:
                in_c = True
                continue
            s = s.split("*/", 1)[1].strip()
            if not s:
                continue
        out.append(ln.rstrip())
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 3:
        print(__doc__)
        sys.exit(2)
    src, vfile, want = args
    prefix, tag, vs = mwcc_try.split_variants(vfile)
    if not tag:
        sys.exit("%s: no //@ NAME 0xADDR line before the first //==" % vfile)
    body = dict(vs).get(want)
    if body is None:
        sys.exit("%s: no version %s (versions: %s)" % (vfile, want, " ".join(n for n, _ in vs)))
    name, addr = tag
    text = open(src, encoding="latin-1").read()
    combined = (prefix.strip() + "\n\n" if prefix.strip() else "") + body.rstrip() + "\n"
    if "--func-only" in sys.argv:
        m = def_line(name, combined)
        if not m:
            sys.exit("%s: version %s has no definition line of %s" % (vfile, want, name))
        e = re.compile(r"^\}[^\n]*\n?", re.M).search(combined, m.end())
        if not e:
            sys.exit("%s: version %s: no `}` in column 0 after the definition of %s" % (vfile, want, name))
        left = code_lines(combined[:m.start()] + "\n" + combined[e.end():])
        combined = combined[m.start():e.end()].rstrip() + "\n"
        if left:
            sys.stderr.write("--func-only: left out %d line(s) of the head / version text "
                             "(add what the unit lacks):\n" % len(left))
            for ln in left:
                sys.stderr.write("    %s\n" % ln)
    out = mwcc_try.substitute(text, name, addr, combined)
    if out is None:
        sys.exit("%s: no INCLUDE_ASM line, placeholder or tagged definition of %s" % (src, name))
    # keep the //@ tag directly above the function's own definition (helpers, typedefs and
    # externs of the shared text / the version go above the tag)
    tagline = "//@ %s %#x\n" % (name, addr)
    m = def_line(name, combined)
    if m and m.start() > 0:
        k = out.index(tagline + combined)
        fixed = combined[:m.start()] + tagline + combined[m.start():]
        out = out[:k] + fixed + out[k + len(tagline + combined):]
    if "--dry" in sys.argv:
        sys.stdout.write(out)
        return
    open(src, "w", encoding="latin-1", newline="\n").write(out)
    print("%s: %s = version %s of %s%s" % (src, name, want, vfile,
                                           " (function only)" if "--func-only" in sys.argv else ""))


if __name__ == "__main__":
    main()
