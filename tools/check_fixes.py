#!/usr/bin/env python3
"""Check the fix files of staging/fixes/ in a copy of their unit; --apply puts them in (batch 283).

    tools/dk.sh python3 tools/check_fixes.py [FIX.c ... | DIR]          check (default: staging/fixes)
    tools/dk.sh python3 tools/check_fixes.py --apply [FIX.c ... | DIR]  check, then put in what holds
    tools/dk.sh python3 tools/check_fixes.py --unit-file F FIX.c ...    one unit, against file F
                                                                        instead of src/<Unit>.c
    options: --keep DIR (keep the checked copies there), -j N (units in parallel, default 4)

A fix file is `staging/fixes/<Unit>__func_X.c`: a variants file against src/<Unit>.c (staging/<Unit>.c
when there is no src file) with a `//@ func_X 0xADDR` line and the version `//== fix` (or one
version only). Per unit, in address order, every fix file goes into a copy of the unit
(scratch_chkfix_*/src/<Unit>.c, deleted afterwards) with the code of tools/apply_variant.py - the
same text mwcc_try.py --variants compiles - and four clean-ups:
  - the fix file's header comment is left out (apply_variant.py, batch 283); a comment directly
    below it that stands right above a code line stays (batch 299), and so does one below the
    file's `//@` tag line (batch 303);
  - comment blocks directly above the function that name its parked file nonmatching/<Unit>/func_X
    (and no other parked file) are dropped - the old "NON-MATCHING / PARKED ..." markers;
  - an item of the fix's head (or of its version outside the function) that the unit already has
    above the function word for word - an extern, a prototype, a typedef, a struct, an inline, a
    macro, an #ifndef-guarded macro the unit defines - is left out ("dup");
  - a prototype of func_X in the unit that is not static while the fix defines it static becomes
    static (MWCC makes the function local either way);
  - one comment goes directly above the function's //@ tag (batch 289): what the function does,
    from the header - its sentence `What it is: ...` / `What it does: ...`, else its first
    sentence without the leading `func_X (Unit, 0xSIZE):` label - wrapped at 100 columns
    (`desc +N lines`). None when the file has no header, its first sentence is a match report
    (`Fix file (...) ... MATCHES`, `func_X (...) - MATCH, batch N`), or a comment already ends
    right above the tag (`desc: the unit's comment above the tag kept`).
Then one `mwcc_try.py --data` on the copy (the build's check of a unit). Output, one line per fix
file, then one per unit, then a count:

  MATCH        staging/fixes/sc_ctrl__func_0018ADD0.c  22/22  marker -1 line, proto static (line 191)
  diff  93.5%  staging/fixes/sc_ctrl__func_0018B130.c  2 bad  ...
  CLASH        staging/fixes/X__func_Y.c  struct T: the unit defines it otherwise (line 120)
  NOT APPLIED  staging/fixes/X__func_Y.c  no INCLUDE_ASM line, placeholder or //@ definition ...
  unit sc_ctrl: 123/123 MATCH, data OK      (else what is not clean: another function, data DIFF,
                                             LABELS, a layout GAP, a WARNING of mwcc_try.py)

CLASH: a name the fix's head defines (macro, typedef, struct / union / enum tag, function) that the
unit defines otherwise or below the function, or the compile error a fix file brings in (when the
copy does not compile, the fix files are added one by one until it fails). `head +N` = the code
lines of the head that stay above the function (move them into the unit's lists if you like); a
`decl X differs` note = the unit declares X otherwise (the compile decides; a different size
changes gp-relative access).

--apply: for every unit whose fix files all say MATCH (no LABELS, no MATCH*) and whose copy is
clean, the copy goes over the unit file and the fix files are deleted, with the function's parked
files (nonmatching/<Unit>/func_X.c, staging/nonmatching/<Unit>/func_X.c, staging/improved/
<Unit>__func_X.c). A unit with any other result stays as it is - name the fix files that hold to
put those in. The last lines list the paths for tools/commit_batch.sh.

Exit code 0 = every fix file MATCH and every unit clean. Writes nothing into src/ but the --apply
result (the copies live in a scratch_chkfix_* folder of the repo, which git ignores).
"""
import argparse
import concurrent.futures as cf
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import apply_variant  # noqa: E402
import mwcc_try  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TRY = os.path.join(ROOT, "tools", "mwcc_try.py")
NAME_RE = re.compile(r"^(\w+?)__(\w+)\.c$")


def rel(p):
    return os.path.relpath(os.path.abspath(p), ROOT).replace(os.sep, "/")


# ------------------------------------------------------------------ C text: top-level items

def mask_comments(text):
    """text with every comment replaced by blanks (newlines kept); literals stay."""
    out = list(text)
    k, n = 0, len(text)
    while k < n:
        if text.startswith("//", k):
            e = text.find("\n", k)
            e = n if e < 0 else e
        elif text.startswith("/*", k):
            e = text.find("*/", k + 2)
            e = n if e < 0 else e + 2
        elif text[k] in "\"'":
            k = mwcc_try._skip_lit(text, k)
            continue
        else:
            k += 1
            continue
        for j in range(k, e):
            if out[j] != "\n":
                out[j] = " "
        k = e
    return "".join(out)


def norm(s):
    s = re.sub(r"\s+", " ", s).strip()
    return re.sub(r"\s*([^\w\s])\s*", r"\1", s)


def _match_close(m, k, op, cl):
    """Index after the bracket closing the one at m[k]."""
    depth = 0
    while k < len(m):
        j = mwcc_try._skip_lit(m, k) if m[k] in "\"'" else k
        if j != k:
            k = j
            continue
        if m[k] == op:
            depth += 1
        elif m[k] == cl:
            depth -= 1
            if depth == 0:
                return k + 1
        k += 1
    return len(m)


def _flat(s):
    """s with the contents of every {...} removed (depth 0 text only)."""
    out, depth = [], 0
    for ch in s:
        if ch == "{":
            depth += 1
            if depth == 1:
                out.append("{}")
        elif ch == "}":
            depth -= 1
        elif depth == 0:
            out.append(ch)
    return "".join(out)


def _decl_name(s):
    """The name a declaration / typedef (depth-0 text without its `;`) declares."""
    s = re.split(r"=", s, maxsplit=1)[0]
    m = re.search(r"\(\s*\*\s*(\w+)\s*\)", s)           # a function pointer: (*name)(...)
    if m:
        return m.group(1)
    m = re.search(r"(\w+)\s*\(", s)                      # a prototype: name(
    if m and m.group(1) not in ("__attribute__", "asm", "__asm__"):
        return m.group(1)
    s = re.sub(r"\[[^\]]*\]", "", s)
    ids = re.findall(r"[A-Za-z_]\w*", s)
    return ids[-1] if ids else ""


def top_items(text):
    """The top-level items of C text: dicts with start, end (character offsets in text), kind
    (include / define / pp / guard / def / type / tag / decl), names [(group, name)], norm."""
    m = mask_comments(text)
    n, k, items = len(m), 0, []
    while k < n:
        while k < n and m[k].isspace():
            k += 1
        if k >= n:
            break
        start = k
        if m[k] == "#":
            e = k
            while True:
                nl = m.find("\n", e)
                if nl < 0:
                    e = n
                    break
                if m[nl - 1:nl] == "\\" or m[nl - 2:nl] == "\\\r":
                    e = nl + 1
                    continue
                e = nl
                break
            line = m[k:e]
            mm = re.match(r"#\s*(\w+)\s*([\w\"<][^\s(]*)?", line)
            d = mm.group(1) if mm else ""
            arg = (mm.group(2) or "") if mm else ""
            if d == "include":
                items.append(dict(start=start, end=e, kind="include", names=[("include", arg)], norm=norm(line)))
            elif d == "define":
                items.append(dict(start=start, end=e, kind="define", names=[("macro", arg)], norm=norm(line)))
            else:
                items.append(dict(start=start, end=e, kind="pp:" + d, names=[], arg=arg, norm=norm(line)))
            k = e
            continue
        # a C item: up to `;` at depth 0, or the `}` that closes a function body
        e, is_def = None, False
        while k < n:
            c = m[k]
            if c in "\"'":
                k = mwcc_try._skip_lit(m, k)
                continue
            if c == "(":
                k = _match_close(m, k, "(", ")")
                continue
            if c == "[":
                k = _match_close(m, k, "[", "]")
                continue
            if c == "{":
                head = m[start:k].rstrip()
                if head.endswith(")") and "=" not in _flat(head):
                    e, is_def = _match_close(m, k, "{", "}"), True
                    break
                k = _match_close(m, k, "{", "}")
                continue
            if c == ";":
                e = k + 1
                break
            k += 1
        if e is None:
            e = n
        body = m[start:e]
        flat = _flat(body).rstrip().rstrip(";")
        names = []
        if is_def:
            hm = re.search(r"(\w+)\s*\(", m[start:m.find("{", start)])
            kind = "def"
            if hm:
                names.append(("def", hm.group(1)))
        else:
            for tm in re.finditer(r"\b(struct|union|enum)\s+(\w+)\s*\{", body):
                if body[:tm.start()].count("{") == body[:tm.start()].count("}"):
                    names.append(("tag", tm.group(1) + " " + tm.group(2)))
            if re.match(r"\s*typedef\b", flat):
                kind = "type"
                nm = _decl_name(flat)
                if nm:
                    names.append(("type", nm))
            elif names and re.match(r"\s*(struct|union|enum)\s+\w+\s*\{\}\s*$", flat):
                kind = "tag"
            else:
                kind = "decl"
                nm = _decl_name(flat)
                if nm:
                    names.append(("decl", nm))
        items.append(dict(start=start, end=e, kind=kind, names=names, norm=norm(body)))
        k = e
    # `#ifndef X` / `#define X ...` / `#endif` as one guarded macro
    out, i = [], 0
    while i < len(items):
        a = items[i]
        if (a["kind"] == "pp:ifndef" and i + 2 < len(items) and items[i + 1]["kind"] == "define"
                and items[i + 1]["names"][0][1] == a.get("arg") and items[i + 2]["kind"] == "pp:endif"):
            out.append(dict(start=a["start"], end=items[i + 2]["end"], kind="guard",
                            names=[("macro", a["arg"])], norm=items[i + 1]["norm"]))
            i += 3
            continue
        out.append(a)
        i += 1
    return out


def line_of(text, pos):
    return text.count("\n", 0, pos) + 1


def unit_index(text):
    """{(group, name): [item, ...]} of a unit's top-level items."""
    idx = {}
    for it in top_items(text):
        for g, nm in it["names"]:
            idx.setdefault((g, nm), []).append(it)
    return idx


# ------------------------------------------------------------------ the spot and its markers

def find_spot(text, name):
    """Offset of the line that holds the function in the unit (INCLUDE_ASM line, placeholder
    comment or //@ tag), or None."""
    for pat, fl in ((r'^INCLUDE_ASM\("[^"]+",\s*%s\);' % re.escape(name), re.M),
                    (r'^/\* %s: asm(?: \*/| --)' % re.escape(name), re.M),
                    (r"^//@\s*%s\s+0x[0-9A-Fa-f]+" % re.escape(name), re.M)):
        mm = re.search(pat, text, fl)
        if mm:
            return mm.start()
    return None


def comment_above(text, pos):
    """The start of the /* */ comment block that ends on the line right above pos (a line start),
    or pos when there is none (batch 299: a dropped `dup` item takes its comment along)."""
    if not text[:pos].endswith("*/\n"):
        return pos
    s = text.rfind("/*", 0, pos - 3)
    bs = text.rfind("\n", 0, s) + 1
    return pos if s < 0 or text[bs:s].strip() or mask_comments(text[bs:pos]).strip() else bs


PARKED_PATH = re.compile(r"nonmatching/(\w+)/(\w+?)(?:\.c)?\b")


def drop_markers(text, spot, unit, func):
    """Drop the comment blocks directly above `spot` that name the parked file of func (and no
    other parked file). Returns (text, spot, lines dropped)."""
    dropped = 0
    while True:
        k = spot
        # skip blank lines above the spot
        while k > 0:
            ls = text.rfind("\n", 0, k - 1) + 1
            if text[ls:k].strip():
                break
            k = ls
        if k == 0:
            break
        ls = text.rfind("\n", 0, k - 1) + 1         # the last non-blank line above
        last = text[ls:k].strip()
        if last.endswith("*/"):
            s = text.rfind("/*", 0, ls + len(text[ls:k].rstrip()) - 2)
            if s < 0:
                break
            bs = text.rfind("\n", 0, s) + 1
            if text[bs:s].strip():
                break                                # code before the comment on its line
            block = text[bs:k]
            if mask_comments(block).strip():
                break                                # not one comment (code inside)
        elif last.startswith("//") and not last.startswith("//@"):
            bs = ls
            while bs > 0:
                p = text.rfind("\n", 0, bs - 1) + 1
                t = text[p:bs].strip()
                if t.startswith("//") and not t.startswith("//@"):
                    bs = p
                else:
                    break
            block = text[bs:k]
        else:
            break
        paths = PARKED_PATH.findall(block)
        if not paths or any(u != unit or f != func for u, f in paths):
            break
        # the block and the blank lines between it and the spot go; the ones above it stay
        dropped += block.count("\n")
        text = text[:bs] + text[spot:]
        spot = bs
    return text, spot, dropped


# ------------------------------------------------------------------ one fix into the unit text

def prepare(text, fx):
    """Put fix fx (dict: path, unit, func, addr, combined, static) into text. Returns (new text,
    notes, clash or None, error or None)."""
    func, unit = fx["func"], fx["unit"]
    spot = find_spot(text, func)
    if spot is None:
        return text, [], None, "no INCLUDE_ASM line, placeholder or //@ definition of %s in %s" % (func, fx["unit_file"])
    notes = []
    text, spot, nd = drop_markers(text, spot, unit, func)
    if nd:
        notes.append("marker -%d line%s" % (nd, "s" if nd > 1 else ""))
    combined = fx["combined"]
    uidx = unit_index(text)
    # the extent of the function's own old definition (tagged C being replaced) is not "the unit"
    own = None
    if text.startswith("//@", spot):
        sp = mwcc_try.func_span(text, func)
        own = (spot, sp[1]) if sp else None
    drops, clash, dups = [], None, []

    def same(u, it):
        return re.sub(r"^extern ", "", u["norm"]) == re.sub(r"^extern ", "", it["norm"])

    for it in top_items(combined):
        if it["kind"] == "def" and any(nm == func for _, nm in it["names"]):
            continue
        if it["kind"].startswith("pp:") or not it["names"]:
            continue
        hit = None
        for g, nm in it["names"]:
            others = [u for u in uidx.get((g, nm), []) if not (own and own[0] <= u["start"] < own[1])]
            if others:
                hit = (g, nm, others)
                break
        if not hit:
            continue
        g, nm, others = hit
        above = [u for u in others if u["end"] <= spot]
        if any(same(u, it) for u in above) or (it["kind"] == "guard" and above):
            drops.append(it)                             # the unit has it above the function
            dups.append(nm)
        elif g == "decl":
            if not any(same(u, it) for u in others):
                notes.append("decl %s differs (unit line %d)" % (nm, line_of(text, others[0]["start"])))
        elif g == "include" or it["kind"] == "guard" or (g == "macro" and any(same(u, it) for u in others)):
            pass                                         # harmless: the same text again below
        else:
            what = {"macro": "macro", "type": "typedef", "tag": "", "def": "function"}.get(g, g)
            clash = "%s%s: the unit defines it %s (line %d)" % (
                (what + " ") if what else "", nm,
                "otherwise" if any(not same(u, it) for u in others) else "again below the function",
                line_of(text, others[0]["start"]))
            break
    if clash:
        return text, notes, clash, None
    if drops:
        m = mask_comments(combined)
        for it in sorted(drops, key=lambda d: -d["start"]):
            s, e = it["start"], it["end"]
            s = combined.rfind("\n", 0, s) + 1 if not combined[combined.rfind("\n", 0, s) + 1:s].strip() else s
            nl = m.find("\n", e)
            if nl < 0:
                nl = len(combined)
            if not m[e:nl].strip():
                e = min(len(combined), nl + 1)
            # its comment goes too - for a line of a list (an extern, a macro) only when no other line
            # is left below the comment
            if it["kind"] in ("def", "type", "tag") or not combined[e:].split("\n", 1)[0].strip() \
                    or combined[e:].lstrip(" \t").startswith(("/*", "//")):
                s = comment_above(combined, s)
            combined = combined[:s] + combined[e:]
        combined = re.sub(r"\n{3,}", "\n\n", combined).lstrip("\n")
        notes.append("dup -%d (%s)" % (len(drops), ", ".join(dups)))
    # static definition, global prototype in the unit: make the prototype static
    dm = apply_variant.def_line(func, combined)
    if dm and re.match(r"\s*static\b", dm.group(0)):
        for u in sorted(uidx.get(("decl", func), []), key=lambda d: -d["start"]):
            ln = text[u["start"]:u["end"]]
            if not re.match(r"\s*static\b", ln) and "(" in ln:
                text = text[:u["start"]] + "static " + re.sub(r"^extern\s+", "", ln) + text[u["end"]:]
                notes.append("proto static (line %d)" % line_of(text, u["start"]))
        hdr = [h for h in glob.glob(os.path.join(ROOT, "include", "*.h"))
               if re.search(r"\b%s\s*\(" % re.escape(func), open(h, encoding="latin-1").read())]
        if hdr:
            notes.append("WARNING static, but %s declares it" % ", ".join(rel(h) for h in hdr))
    dl = apply_variant.def_line(func, combined)
    headn = len(apply_variant.code_lines(combined[:dl.start()])) if dl else 0
    if headn:
        notes.append("head +%d" % headn)
    out = apply_variant.apply_text(text, func, fx["addr"], combined)
    if out is None:
        return text, notes, None, "no spot for %s in %s" % (func, fx["unit_file"])
    out, dn = put_desc(out, func, fx["addr"], fx.get("desc"))
    if dn:
        notes.append(dn)
    return out, notes, None, None


# ------------------------------------------------------------------ the description line

def header_sentence(header, func):
    """What the function does, from the fix file's header comment (batch 289): a sentence that
    starts `What it is:` / `What it does:`, else the first sentence - its leading label
    `func_X (Unit, 0xSIZE):` left out. None for no header, or when the first sentence is a match
    report (`Fix file (...)`, `... - MATCH, batch N`) - the older headers."""
    lines = []
    for ln in header.splitlines():
        s = ln.strip()
        if s.startswith("//"):
            s = s[2:]
        s = s.replace("/*", " ").replace("*/", " ").strip()
        s = re.sub(r"^\*+\s?", "", s).strip()
        lines.append(s)
    paras, cur = [], []
    for s in lines + [""]:
        if s:
            cur.append(s)
        elif cur:
            paras.append(" ".join(cur))
            cur = []
    if not paras:
        return None

    def sentences(t):
        out, depth, k0 = [], 0, 0
        for k, ch in enumerate(t):
            depth += {"(": 1, ")": -1}.get(ch, 0)
            if ch == "." and depth <= 0 and (k + 1 == len(t) or t[k + 1].isspace()) \
                    and not re.search(r"(?:\be\.g|\bi\.e|\bcf|\bvs)$", t[k0:k]):
                out.append(t[k0:k + 1].strip())
                k0 = k + 1
        if t[k0:].strip():
            out.append(t[k0:].strip())
        return out

    sents = [s for p in paras for s in sentences(p)]
    for s in sents:
        m = re.match(r"What it (?:is|does):\s*(.+)", s)
        if m:
            return _tidy(m.group(1), func)
    s = sentences(paras[0])[0]
    if re.match(r"Fix file\b", s) or re.search(r"\bMATCH(?:ES)?\b", s):
        return None
    return _tidy(s, func)


def _tidy(s, func):
    s = re.sub(r"^%s\s*(?:\([^()]*\))?\s*[:-]\s*" % re.escape(func), "", s).strip()
    s = re.sub(r"\s+", " ", s).rstrip(".").strip()
    return s or None


def put_desc(text, func, addr, desc, width=100):
    """text with `/* desc */` directly above the function's //@ tag line (wrapped at `width`,
    the continuation lines indented by three blanks); unchanged when there is no description
    or a comment already ends right above the tag. Returns (text, note or None)."""
    if not desc:
        return text, None
    m = re.search(r"^//@\s*%s\s+0x[0-9A-Fa-f]+[^\n]*\n" % re.escape(func), text, re.M)
    if not m:
        return text, None
    above = text[:m.start()][:-1].rsplit("\n", 1)[-1].strip()     # the line right above the tag
    if above.endswith("*/") or (above.startswith("//") and not above.startswith("//@")):
        return text, "desc: the unit's comment above the tag kept"
    words, rows, row = desc.replace("*/", "* /").split(), [], "/*"
    for w in words:
        if len(row) + 1 + len(w) > width - 3 and row.strip() not in ("/*", ""):
            rows.append(row)
            row = "  "
        row += " " + w
    rows.append(row + " */")
    return text[:m.start()] + "\n".join(rows) + "\n" + text[m.start():], "desc +%d line%s" % (
        len(rows), "s" if len(rows) > 1 else "")


# ------------------------------------------------------------------ compile and read --data

FUNC_LINE = re.compile(r"^\s{4}(\S+)\s+(MATCH\*?|diff)\s+(\d+) bad\s+orig\s+(\d+)\s+comp\s+(\d+)\s+([\d.]+)%")


def run_data(path, incdir):
    p = subprocess.run([sys.executable, TRY, path, "--data", "-I", incdir], cwd=ROOT,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=900)
    return p.returncode, p.stdout.decode("latin-1", "replace")


def first_error(out, text):
    ls = out.splitlines()
    for i, l in enumerate(ls):
        if re.search(r"#\s*Error:", l):
            msg = ls[i + 1].lstrip(" #").strip() if i + 1 < len(ls) else ""
            prev = ls[i - 1].lstrip(" #").strip() if i else ""
            mm = re.match(r"(\d+):", prev)
            if mm:
                n = int(mm.group(1))
                src = text.splitlines()[n - 1].strip() if 0 < n <= text.count("\n") + 1 else ""
                return "%s (line %d: %s)" % (msg, n, src[:70])
            return msg
    for l in ls:
        if "COMPILE ERROR" in l or l.strip().startswith(("Traceback", "Error")):
            return l.strip()
    return ls[-1].strip() if ls else "no output"


def parse_data(out):
    """{func: (status, bad, orig, comp, score, labels)} and the lines that are not clean."""
    funcs, bad, last, secs = {}, [], None, {}
    for l in out.splitlines():
        m = FUNC_LINE.match(l)
        if m:
            last = m.group(1)
            funcs[last] = [m.group(2), int(m.group(3)), int(m.group(4)), int(m.group(5)), float(m.group(6)), False]
            continue
        s = l.strip()
        dm = re.match(r"data\s+\S+\s+\S+\s+(\.\w+)", s)
        if dm:
            secs[dm.group(1)] = secs.get(dm.group(1), 0) + 1
        if s.startswith("LABELS:") and last:
            funcs[last][5] = True
            bad.append("%s %s" % (last, s[:140]))
        elif re.match(r"layout\s+\S+\s+GAP", s) and "the asm item" in s:
            continue                    # an asm item of the unit fills the gap: harmless (guide 2)
        elif re.match(r"data\s+(DIFF|\?\?)", s) or re.match(r"layout\s+\S+\s+(GAP|\?\?)", s) \
                or s.startswith("WARNING") or s.endswith("=missing") or "COMPILE ERROR" in s:
            bad.append(re.sub(r"@\d+\b", "@N", s)[:160])    # local labels renumber with the code
    return funcs, bad, secs


def check_unit(unit, ufile, fixes, workdir):
    """Apply the fixes of one unit to a copy and check it. Returns a dict for the report."""
    text0 = open(ufile, encoding="latin-1").read()
    d = os.path.join(workdir, unit, "src")
    os.makedirs(d, exist_ok=True)
    copy = os.path.join(d, os.path.basename(ufile))
    incdir = os.path.dirname(os.path.abspath(ufile))
    res = dict(unit=unit, ufile=ufile, per={}, texts=[], clean=False, line="")
    text, applied = text0, []
    for fx in fixes:
        new, notes, clash, err = prepare(text, fx)
        if err or clash:
            res["per"][fx["path"]] = ("NOT APPLIED" if err else "CLASH", err or clash, notes)
            continue
        text = new
        applied.append(fx)
        res["texts"].append((fx, text))
        res["per"][fx["path"]] = ("?", "", notes)
    res["final"] = text
    if not applied:
        res["line"] = "unit %s: nothing applied" % unit
        return res
    open(copy, "w", encoding="latin-1", newline="\n").write(text)
    # the unit as it is, compiled at the same time: what was not clean before is not the fixes'
    bd = os.path.join(workdir, unit, "base", "src")
    os.makedirs(bd, exist_ok=True)
    base = os.path.join(bd, os.path.basename(ufile))
    open(base, "w", encoding="latin-1", newline="\n").write(text0)
    with cf.ThreadPoolExecutor(max_workers=2) as ex:
        fb = ex.submit(run_data, base, incdir)
        rc, out = run_data(copy, incdir)
        brc, bout = fb.result()
    bfuncs, bbad, bsecs = parse_data(bout)
    if re.search(r"COMPILE ERROR", out) and not FUNC_LINE.search(out):
        # find the fix that brings the error in: add them one by one
        culprit, msg = applied[-1], first_error(out, text)
        for fx, t in res["texts"][:-1]:
            open(copy, "w", encoding="latin-1", newline="\n").write(t)
            rc2, out2 = run_data(copy, incdir)
            if re.search(r"COMPILE ERROR", out2) and not FUNC_LINE.search(out2):
                culprit, msg = fx, first_error(out2, t)
                break
        for fx in applied:
            st, why, notes = res["per"][fx["path"]]
            res["per"][fx["path"]] = (("CLASH", "compile error: " + msg, notes) if fx is culprit
                                      else ("NOT CHECKED", "the copy does not compile", notes))
        res["line"] = "unit %s: COMPILE ERROR - %s" % (unit, msg)
        return res
    funcs, bad, secs = parse_data(out)
    for fx in applied:
        st, why, notes = res["per"][fx["path"]]
        f = funcs.get(fx["func"])
        if not f:
            res["per"][fx["path"]] = ("NOT CHECKED", "%s not in the --data output" % fx["func"], notes)
        elif f[0] == "MATCH" and not f[5]:
            res["per"][fx["path"]] = ("MATCH", "%d/%d" % (f[2], f[2]), notes)
        elif f[0] == "MATCH" or f[0] == "MATCH*":
            res["per"][fx["path"]] = (f[0] + ("+LABELS" if f[5] else ""), "not a match yet (guide section 3)", notes)
        else:
            res["per"][fx["path"]] = ("diff %5.1f%%" % f[4], "%d bad, orig %d comp %d" % (f[1], f[2], f[3]), notes)
    fixed = set(fx["func"] for fx in applied)

    def ok(f):
        return f is not None and f[0] == "MATCH" and not f[5]

    # functions of the unit that are worse than before (a MATCH lost; a score that fell)
    others = ["%s %s %.1f%%%s" % (n, f[0], f[4], "" if bfuncs.get(n) is None else " (was %s %.1f%%)" % (
                  bfuncs[n][0], bfuncs[n][4]))
              for n, f in sorted(funcs.items())
              if n not in fixed and not ok(f) and (ok(bfuncs.get(n)) or bfuncs.get(n) is None
                                                   or f[4] < bfuncs[n][4])]
    nm = sum(1 for f in funcs.values() if ok(f))
    datalines = [b for b in bad if not b.startswith(tuple(fixed))]
    new = [b for b in datalines if b not in bbad]
    old = [b for b in datalines if b in bbad]
    res["clean"] = (rc == 0 or brc != 0) and not others and not new
    tail = "data OK" if not datalines else "; ".join(new[:4]) if new else "data as before"
    res["line"] = "unit %s: %d/%d MATCH, %s%s%s" % (
        unit, nm, len(funcs), tail,
        ("; other functions worse: " + ", ".join(others)) if others else "",
        ("; not clean before either: %d line(s): %s" % (len(old), old[0])) if old else "")
    grown = ["%s +%d" % (s, secs[s] - bsecs.get(s, 0)) for s in sorted(secs) if secs[s] > bsecs.get(s, 0)]
    if grown:
        res["line"] += ("; new data items: %s (the unit's config/units.csv row may need a data range: "
                        "tools/rodata_range.py %s)" % (", ".join(grown), unit))
    if rc != 0 and res["clean"] and brc == 0:
        res["line"] += " (mwcc_try exit %d)" % rc
    return res


# ------------------------------------------------------------------ main

def load_fix(path, unit_file=None):
    base = os.path.basename(path)
    m = NAME_RE.match(base)
    fx = dict(path=rel(path))
    if not m:
        fx["error"] = "the name is not <Unit>__func_X.c"
        return fx
    fx["unit"], fname = m.group(1), m.group(2)
    try:
        prefix, tag, vs = mwcc_try.split_variants(path)
    except OSError as ex:
        fx["error"] = str(ex)
        return fx
    names = [n for n, _ in vs]
    want = "fix" if "fix" in names else (names[0] if len(names) == 1 else None)
    if not tag:
        fx["error"] = "no //@ func_X 0xADDR line before the first //=="
    elif tag[0] != fname:
        fx["error"] = "the //@ line names %s, the file name %s" % (tag[0], fname)
    elif want is None:
        fx["error"] = "%d versions and none named fix" % len(names)
    if "error" in fx:
        return fx
    fx["func"], fx["addr"] = tag
    fx["version"] = want
    fx["desc"] = header_sentence(apply_variant.strip_lead_comments(
        prefix, tag[0], apply_variant.tag_offset(path))[1], tag[0])
    try:
        fx["combined"] = apply_variant.version_text(path, want)[2]
    except SystemExit as ex:
        fx["error"] = str(ex)
        return fx
    if unit_file:
        fx["unit_file"] = rel(unit_file)
    else:
        for cand in ("src/%s.c" % fx["unit"], "staging/%s.c" % fx["unit"]):
            if os.path.isfile(os.path.join(ROOT, cand)):
                fx["unit_file"] = cand
                break
        else:
            fx["error"] = "no unit file src/%s.c" % fx["unit"]
    return fx


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter,
                                 allow_abbrev=False)
    ap.add_argument("paths", nargs="*", help="fix files or folders (default: staging/fixes)")
    ap.add_argument("--apply", action="store_true", help="put in every unit whose fix files all match")
    ap.add_argument("--unit-file", help="check against this file instead of src/<Unit>.c (one unit only)")
    ap.add_argument("--keep", help="keep the checked copies in this folder (inside the repo)")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    a = ap.parse_args()
    paths = []
    for p in a.paths or ["staging/fixes"]:
        ap_ = os.path.join(ROOT, p) if not os.path.isabs(p) else p
        if os.path.isdir(ap_):
            paths += sorted(glob.glob(os.path.join(ap_, "*.c")))
        elif os.path.isfile(ap_):
            paths.append(ap_)
        else:
            print("no such file or folder: %s" % p)
            return 2
    if not paths:
        print("no fix files")
        return 0
    fixes = [load_fix(p, a.unit_file) for p in paths]
    seen = {}
    for fx in fixes:
        if "error" not in fx:
            key = (fx["unit"], fx["func"])
            if key in seen:
                fx["error"] = "a second fix file for %s (first: %s)" % (fx["func"], seen[key])
            seen.setdefault(key, fx["path"])
    units = {}
    for fx in fixes:
        if "error" not in fx:
            units.setdefault(fx["unit"], []).append(fx)
    if a.unit_file and len(units) > 1:
        print("--unit-file: the fix files name %d units (%s)" % (len(units), ", ".join(sorted(units))))
        return 2
    workdir = os.path.abspath(a.keep) if a.keep else tempfile.mkdtemp(prefix="scratch_chkfix_", dir=ROOT)
    os.makedirs(workdir, exist_ok=True)
    try:
        with cf.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
            futs = {u: ex.submit(check_unit, u, os.path.join(ROOT, fl[0]["unit_file"]),
                                 sorted(fl, key=lambda f: f["addr"]), workdir)
                    for u, fl in units.items()}
            results = {u: f.result() for u, f in futs.items()}
    finally:
        if not a.keep:
            shutil.rmtree(workdir, ignore_errors=True)
    wid = max(len(fx["path"]) for fx in fixes)
    counts = {}
    ok_all = True
    for fx in fixes:
        if "error" in fx:
            st, why, notes = "NOT APPLIED", fx["error"], []
        else:
            st, why, notes = results[fx["unit"]]["per"][fx["path"]]
        key = "diff" if st.startswith("diff") else st
        counts[key] = counts.get(key, 0) + 1
        ok_all &= st == "MATCH"
        print("%-12s %-*s  %s%s" % (st, wid, fx["path"], why, ("  " + ", ".join(notes)) if notes else ""))
    for u in sorted(results):
        r = results[u]
        ok_all &= r["clean"]
        print(r["line"])
    print("fix files: %d   %s" % (len(fixes), "   ".join("%s %d" % kv for kv in sorted(counts.items()))))
    if a.apply:
        changed = []
        for u in sorted(results):
            r = results[u]
            mine = [fx for fx in fixes if fx.get("unit") == u and "error" not in fx]
            if not r["clean"] or any(r["per"][fx["path"]][0] != "MATCH" for fx in mine):
                print("not applied: %s (not every fix file MATCH, or the unit is not clean)" % u)
                continue
            open(r["ufile"], "w", encoding="latin-1", newline="\n").write(r["final"])
            changed.append(rel(r["ufile"]))
            for fx in mine:
                gone = [fx["path"]]
                os.remove(os.path.join(ROOT, fx["path"]))
                for pk in ("nonmatching/%s/%s.c" % (u, fx["func"]),
                           "staging/nonmatching/%s/%s.c" % (u, fx["func"]),
                           "staging/improved/%s__%s.c" % (u, fx["func"])):
                    full = os.path.join(ROOT, pk)
                    if os.path.isfile(full):
                        os.remove(full)
                        gone.append(pk)
                        dn = os.path.dirname(full)
                        if not os.listdir(dn):
                            os.rmdir(dn)
                changed += gone
                print("applied: %s %s; deleted %s" % (u, fx["func"], ", ".join(gone)))
        if changed:
            print("commit paths: %s" % " ".join(changed))
    return 0 if ok_all else 1


if __name__ == "__main__":
    sys.exit(main())
