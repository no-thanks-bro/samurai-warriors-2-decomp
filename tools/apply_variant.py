#!/usr/bin/env python3
"""Write one version of a --variants file into the unit's C file (batch 73).

    tools/dk.sh python3 tools/apply_variant.py src/Unit.c scratch_x/v.c NAME [--func-only] [--keep-comment] [--dry]

Takes the version `//== NAME` of the variants file (the shared text before the first `//==`
line goes in front of it, as mwcc_try.py --variants does) and puts it in place of the
function's INCLUDE_ASM line, placeholder comment or //@-tagged definition in the unit file,
with the `//@ func_X 0xADDR` tag line directly above the function's definition (typedefs,
externs and inlines of the shared text or the version stay above the tag) - the same code
mwcc_try.py compiles, so the file then compiles exactly as the version that matched. --dry
prints the result instead.

The comment blocks at the very top of the shared text - the file's header (a parked file's or
a fix file's description, its scores and re-run lines) - are left out (batch 283): they
describe the attempt, not the function in the unit. Comments further down (on an extern, above
a helper) stay, also one that stands directly below the header (batch 299): the first block is
the header; a later block right above a code line (no blank line between them) belongs to that
code, unless it opens with the function's own name or `batch N`, or says PARKED (a parked file's
older header or run log). The `//@` tag line ends the header too (batch 303): a comment
below it stays, with or without a blank line under it (in a file with nothing above the tag:
only right above a code line). --keep-comment takes the header too (the behaviour before batch 283).

--func-only (batch 93): take only the function itself - from its definition line to the
first `}` in column 0 after it - and leave out the shared head (comments, typedefs, externs,
inlines a fix file carries for its own check) and any helper text of the version around the
function. The lines left out (comments not counted) are listed on stderr: put the ones the
unit lacks into its lists by hand (one enum type per unit, batch 91). Use it for fix files
whose head duplicates the unit's own declarations (staging/fixes/*.c).

An option the tool does not know is refused with an error (batch 283; given `-I DIR` it used to
write nothing and say nothing). For the fix files of staging/fixes/ use tools/check_fixes.py,
which applies them with this code and checks the result.

Check afterwards with `mwcc_try.py src/Unit.c --data` (the version's prototypes / externs of
the shared text land in front of the function: move them to the unit's lists if you like).
"""
import argparse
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


def _code_comment(block, below, func, under_tag=False):
    """True when a comment block belongs to the code below it: a code line follows directly
    (not asked of a block below the tag line of a file whose header stands above it), and
    the block is no older header (it opens with func's name or `batch N`, or says PARKED)."""
    if not under_tag and not below.split("\n", 1)[0].strip():
        return False
    return not (re.match(r"/[*/]+\s*(?:%s)\b" % (re.escape(func) if func else r"func_[0-9A-Fa-f]{8}"), block)
                or re.match(r"/[*/]+\s*(?:[\d-]+ )?batch \d+\b", block, re.I)
                or re.search(r"\bPARKED\b", block))


def tag_offset(path):
    """Where the first `//@ NAME 0xADDR` line of a variants file stood in the shared text that
    mwcc_try.split_variants returns (which has the line taken out), or None."""
    txt = re.split(r"^//==", open(path, encoding="latin-1").read(), maxsplit=1, flags=re.M)[0]
    m = re.search(r"^//@\s*\w+\s+0x[0-9A-Fa-f]+", txt, re.M)
    return m.start() if m else None


def strip_lead_comments(text, func=None, tag_at=None):
    """(text without the file's header, the header): the comment blocks / blank lines at the start
    of text, up to the first block after the first one that belongs to the code below it
    (_code_comment; func = the function the file is for). Neighbouring `//` lines are one block, but
    not across tag_at (tag_offset: where the file's //@ line was; below it no block is the header). A
    block comment ends the header only where its `*/` ends the line's code; a line that has
    code after a comment is kept whole."""
    k, first = 0, True
    headed = tag_at is not None and bool(text[:tag_at].strip())     # something stands above the tag
    while k < len(text):
        j = k
        while j < len(text) and text[j] in " \t\r\n":
            j += 1
        if text.startswith("//", j):
            e = j
            while text.startswith("//", e) and not (j < e == tag_at):
                nl = text.find("\n", e)
                e = len(text) if nl < 0 else nl + 1
            under = tag_at is not None and j >= tag_at
            if (not first or under) and _code_comment(text[j:e], text[e:], func, under and headed):
                k = j
                break
            k, first = e, False
            continue
        if text.startswith("/*", j):
            e = text.find("*/", j + 2)
            if e < 0:
                return text, ""
            nl = text.find("\n", e + 2)
            rest = text[e + 2:] if nl < 0 else text[e + 2:nl]
            if rest.strip():                    # code after the comment on its last line
                break
            nl = len(text) if nl < 0 else nl + 1
            under = tag_at is not None and j >= tag_at
            if (not first or under) and _code_comment(text[j:nl], text[nl:], func, under and headed):
                k = j
                break
            k, first = nl, False
            continue
        break
    return text[k:], text[:k]                   # k is always the start of a line


def version_text(vfile, want, func_only=False, keep_comment=False):
    """(name, addr, text to put in, lines left out by --func-only) of version `want` of a
    variants file; raises SystemExit with a message when the file lacks the tag / version."""
    prefix, tag, vs = mwcc_try.split_variants(vfile)
    if not tag:
        sys.exit("%s: no //@ NAME 0xADDR line before the first //==" % vfile)
    body = dict(vs).get(want)
    if body is None:
        sys.exit("%s: no version %s (versions: %s)" % (vfile, want, " ".join(n for n, _ in vs)))
    name, addr = tag
    if not keep_comment:
        prefix = strip_lead_comments(prefix, name, tag_offset(vfile))[0]
    # a comment right above the `//==` line is the function's: no blank line between them
    last = prefix[:-1].rsplit("\n", 1)[-1].rstrip() if prefix.endswith("\n") else ""
    gap = "\n" if last.strip() and code_lines(prefix)[-1:] != [last] else "\n\n"
    combined = (prefix.strip() + gap if prefix.strip() else "") + body.rstrip() + "\n"
    left = []
    if func_only:
        m = def_line(name, combined)
        if not m:
            sys.exit("%s: version %s has no definition line of %s" % (vfile, want, name))
        e = re.compile(r"^\}[^\n]*\n?", re.M).search(combined, m.end())
        if not e:
            sys.exit("%s: version %s: no `}` in column 0 after the definition of %s" % (vfile, want, name))
        left = code_lines(combined[:m.start()] + "\n" + combined[e.end():])
        combined = combined[m.start():e.end()].rstrip() + "\n"
    return name, addr, combined, left


def apply_text(text, name, addr, combined):
    """The unit text with `combined` in place of function `name` (mwcc_try.substitute) and the
    //@ tag moved directly above the definition; None when the unit has no spot for it."""
    out = mwcc_try.substitute(text, name, addr, combined)
    if out is None:
        return None
    # keep the //@ tag directly above the function's own definition (helpers, typedefs and
    # externs of the shared text / the version go above the tag)
    tagline = "//@ %s %#x\n" % (name, addr)
    m = def_line(name, combined)
    if m and m.start() > 0:
        k = out.index(tagline + combined)
        fixed = combined[:m.start()] + tagline + combined[m.start():]
        out = out[:k] + fixed + out[k + len(tagline + combined):]
    return out


def main():
    ap = argparse.ArgumentParser(usage="%(prog)s SRC VARIANTS NAME [--func-only] [--keep-comment] [--dry]",
                                 description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter,
                                 allow_abbrev=False)
    ap.add_argument("src", help="the unit's C file (src/Unit.c)")
    ap.add_argument("variants", help="the variants / fix file")
    ap.add_argument("name", help="the version to take (`//== NAME`)")
    ap.add_argument("--func-only", action="store_true", help="only the function, not the head")
    ap.add_argument("--keep-comment", action="store_true", help="also take the header comment")
    ap.add_argument("--dry", action="store_true", help="print the result, write nothing")
    a = ap.parse_args()
    name, addr, combined, left = version_text(a.variants, a.name, a.func_only, a.keep_comment)
    if left:
        sys.stderr.write("--func-only: left out %d line(s) of the head / version text "
                         "(add what the unit lacks):\n" % len(left))
        for ln in left:
            sys.stderr.write("    %s\n" % ln)
    text = open(a.src, encoding="latin-1").read()
    out = apply_text(text, name, addr, combined)
    if out is None:
        sys.exit("%s: no INCLUDE_ASM line, placeholder or tagged definition of %s" % (a.src, name))
    if a.dry:
        sys.stdout.write(out)
        return
    open(a.src, "w", encoding="latin-1", newline="\n").write(out)
    print("%s: %s = version %s of %s%s" % (a.src, name, a.name, a.variants,
                                           " (function only)" if a.func_only else ""))


if __name__ == "__main__":
    main()
