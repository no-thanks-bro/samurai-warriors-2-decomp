#!/usr/bin/env python3
"""First-draft C for one function with m2c (target mipsee-mwcc-c).

    tools/dk.sh python3 tools/m2c.py 0x1F90B0                  # by address or name
    tools/dk.sh python3 tools/m2c.py 0x1F90B0 --ctx            # + types/externs of its C unit
    tools/dk.sh python3 tools/m2c.py 0x1F90B0 --ctx-file staging/tu_00118010.c   # another C file
    tools/dk.sh python3 tools/m2c.py 0x1F90B0 -- --valid-syntax  # extra m2c options after --

The asm comes from tools/funcasm.py. Before m2c sees it:
- raw `.word`s that splat could only print as data (the 283 `vsqrt`, EE 3-operand
  multu, ...) become the instruction from their `# insn` comment, so m2c reports
  e.g. `unknown instruction: vsqrt $Q, $vf1x` in place instead of a bare word;
- the EE FPU accumulator ops (mula.s/adda.s/suba.s/madd.s/msub.s/madda.s/msuba.s)
  are rewritten with $f31 standing in for ACC (and $f30 as a temporary), unless
  the function uses $f30/$f31 itself or the op sits in a branch delay slot.
$t0-$t3 read before being set (EABI arguments 5-8) are renamed arg4..arg7 in the output.
MWCC's unsigned int -> float sequence, which m2c prints as
`if ((s32) x >= 0) { v = (f32) x; } else { v = 2.0f * (f32) ((x >> 1) | (x & 1)); }`,
is rewritten to `v = (f32) (u32) x;` (write the plain cast of the unsigned value).
Not rewritten: float -> unsigned (`(u32)f`, `(u8)f`) shows as a compare with 2.1474836e9f
and two conversions - that is also just the plain cast.
Everything else m2c cannot model (VU0 macro ops, lqc2/sqc2, min.s/max.s) stays and
shows up as M2C_ERROR(unknown instruction ...) at the right place in the output.
A K&R-style definition in the context (`static void f(v) Vec *v; {`), which m2c refuses, is
given to it with a prototype header (batch 299).
The draft is only a start: write it so that tools/mwcc_try.py matches.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import funcasm  # noqa: E402

INSN = re.compile(r"^(\s*(?:/\*.*?\*/)?\s*)([a-z][\w.]*)(\s+)(.*?)\s*$")
WORD = re.compile(r"^(\s*/\*.*?\*/\s*)\.word\s+0x[0-9A-Fa-f]+\s+#\s*([^#]*?)\s*#.*$")
BRANCH = re.compile(r"^(b|j)[a-z0-9]*(\.[a-z]+)?$|^bc1[tf]l?$")


def preprocess(text: str) -> str:
    use_acc = "$f30" not in text and "$f31" not in text
    out, prev_mn = [], ""
    for line in text.split("\n"):
        m = WORD.match(line)
        if m and m.group(2) and not m.group(2).startswith("0x"):
            line = f"{m.group(1)}{m.group(2)}"
        m = INSN.match(line)
        if not m or line.lstrip().startswith((".", "glabel", "jlabel", "alabel", "dlabel", "endlabel", "nonmatching")):
            out.append(line)
            continue
        pre, mn, sp, ops = m.groups()
        o = [x.strip() for x in ops.split(",")]
        in_delay = bool(BRANCH.match(prev_mn))
        new = None
        if use_acc:
            if mn in ("mula.s", "adda.s", "suba.s") and len(o) == 2:
                new = [f"{mn[:3]}.s $f31, {o[0]}, {o[1]}"]
            elif mn in ("madd.s", "msub.s") and len(o) == 3 and not in_delay:
                new = [f"mul.s $f30, {o[1]}, {o[2]}", f"{'add' if mn == 'madd.s' else 'sub'}.s {o[0]}, $f31, $f30"]
            elif mn in ("madda.s", "msuba.s") and len(o) == 2 and not in_delay:
                new = [f"mul.s $f30, {o[0]}, {o[1]}", f"{'add' if mn == 'madda.s' else 'sub'}.s $f31, $f31, $f30"]
        if new:
            out += [f"{pre}{n}   /* was: {mn} {ops} */" for n in new]
        else:
            out.append(line)
        prev_mn = mn
    return "\n".join(out)


_X = r"[A-Za-z_][\w.\[\]]*(?:->[\w.\[\]]+)*"
UCVT_IF = re.compile(
    r"^(?P<ind>[ \t]*)if \(\(s32\) (?P<x>" + _X + r") >= 0\) \{\n"
    r"(?P=ind)[ \t]+(?P<v>" + _X + r") = \(f32\) (?P=x);\n"
    r"(?P=ind)\} else \{\n"
    r"(?P=ind)[ \t]+(?P=v) = 2\.0f \* \(f32\) \(\((?P=x) >> 1\) \| \((?P=x) & 1\)\);\n"
    r"(?P=ind)\}\n", re.M)
UCVT_TERN = re.compile(
    r"\(?\(s32\) (?P<x>" + _X + r") >= 0\)? \? \(f32\) (?P=x) : 2\.0f \* \(f32\) "
    r"\(\((?P=x) >> 1\) \| \((?P=x) & 1\)\)")


def jump_tables(text: str) -> str:
    """The function's jump tables (`jtbl_X` referenced by its code) as an .rodata block for
    m2c, copied from the asm data files (m2c fails with 'jump table is not provided'
    otherwise). Only `.word` lines between `dlabel jtbl_X` and `enddlabel jtbl_X`."""
    names = sorted(set(re.findall(r"\b(jtbl_[0-9A-Fa-f]{8})\b", text)))
    if not names:
        return ""
    out = []
    files = list((ROOT / "asm").rglob("*.s"))
    for name in names:
        if re.search(r"^\s*dlabel %s\b" % name, text, re.M):
            continue   # already in the function's file
        for fp in files:
            src = fp.read_text(errors="replace")
            m = re.search(r"^\s*dlabel %s\b(.*?)^\s*enddlabel %s\b" % (name, name), src, re.M | re.S)
            if m:
                words = [l.split("*/")[-1].strip() for l in m.group(1).splitlines() if ".word" in l]
                out += ["", ".section .rodata", "glabel %s" % name] + words
                break
    return "\n".join(out) + "\n" if out else ""


KNR = re.compile(r"^((?:[A-Za-z_]\w*[ \t*]+)+)(\w+)\s*\(\s*(\w+(?:\s*,\s*\w+)*)\s*\)\s*"
                 r"((?:[A-Za-z_][^;{}()=]*;\s*)+)\{", re.M)


def knr_to_proto(text: str) -> str:
    """K&R-style definition headers as prototype headers: `void f(a, b) int a; T *b; {` becomes
    `void f(int a, T *b) {` (a parameter without a declaration is an int)."""
    def one(m):
        types = {}
        for d in m.group(4).split(";"):
            parts = [p.strip() for p in d.split(",")]
            t = re.match(r"(.*?[\s*])(\w+)((?:\s*\[[^\]]*\])*)$", parts[0], re.S)
            if not t:
                continue
            base = t.group(1).rstrip(" \t\n*")
            types[t.group(2)] = " ".join(parts[0].split())
            for p in parts[1:]:
                n = re.search(r"\w+", p)
                if n:
                    types[n.group(0)] = f"{base} {p}"
        names = [n.strip() for n in m.group(3).split(",")]
        if not types or set(types) - set(names):
            return m.group(0)
        return f"{m.group(1)}{m.group(2)}({', '.join(types.get(n, 'int ' + n) for n in names)}) {{"
    return KNR.sub(one, text)


def context_file(unit: str, src: Path = None) -> str:
    """The unit's C file (or `src`, e.g. a staging file) run through cpp (INCLUDE_ASM lines
    vanish), for --context."""
    src = src or ROOT / "src" / f"{unit}.c"
    if not src.exists():
        return None
    p = subprocess.run(["cpp", "-P", "-undef", "-nostdinc", f"-I{ROOT / 'include'}", str(src)],
                       capture_output=True, text=True)
    if p.returncode != 0:
        sys.stderr.write(p.stderr)
        return None
    f = tempfile.NamedTemporaryFile("w", suffix=".c", delete=False)
    f.write(knr_to_proto(p.stdout.replace("inline ", "static ")))
    f.close()
    return f.name


def main():
    argv = sys.argv[1:]
    extra = argv[argv.index("--") + 1:] if "--" in argv else []
    argv = argv[:argv.index("--")] if "--" in argv else argv
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", help="address (0x1F90B0) or name")
    ap.add_argument("--ctx", action="store_true", help="use the function's C unit as m2c --context")
    ap.add_argument("--ctx-file", metavar="FILE",
                    help="use this C file as the context (e.g. a staging/<Unit>.c; tools/card.py)")
    ap.add_argument("--show-asm", action="store_true", help="print the preprocessed asm instead")
    a = ap.parse_args(argv)
    addr, name, size, unit = funcasm.lookup(a.func)
    path, text = funcasm.find(name, addr)
    if path is None:
        sys.exit(f"m2c.py: {name} not found under asm/")
    asm = preprocess(text) + jump_tables(text)
    if a.show_asm:
        print(asm)
        return 0
    with tempfile.NamedTemporaryFile("w", suffix=".s", delete=False) as f:
        f.write(asm)   # m2c knows glabel/jlabel/... itself
        tmp = f.name
    cmd = ["python3", "/opt/m2c/m2c.py", "-t", "mipsee-mwcc-c"]
    ctx = None
    if a.ctx_file:
        p = Path(a.ctx_file)
        ctx = context_file(None, p if p.is_absolute() else ROOT / p)
        if ctx:
            cmd += ["--context", ctx]
    elif a.ctx and unit:
        ctx = context_file(unit[:-2] if unit.endswith(".c") else unit)
        if ctx:
            cmd += ["--context", ctx]
    r = subprocess.run(cmd + extra + [tmp], capture_output=True, text=True)
    out = r.stdout
    # MWCC's unsigned int -> float sequence (bltz; srl; andi; or; cvt.s.w; add.s) comes out
    # of m2c as a branch; in the source it is a plain cast of an unsigned value
    out, n_u = UCVT_IF.subn(lambda m: "%s%s = (f32) (u32) %s;  /* m2c.py: unsigned -> float */\n"
                            % (m["ind"], m["v"], m["x"]), out)
    out, n_t = UCVT_TERN.subn(lambda m: "(f32) (u32) %s" % m["x"], out)
    # EE EABI passes arguments 5-8 in $t0-$t3; m2c (o32) reports them as unset registers
    pat = re.compile(r"M2C_ERROR\(/\* Read from unset register \$t([0-3]) \*/\)")
    if pat.search(out):
        out = pat.sub(lambda m: "arg%d" % (4 + int(m.group(1))), out)
        out = ("/* m2c.py: $t0-$t3 read before being set are EABI arguments 5-8, shown as\n"
               "   arg4..arg7 - add them to the function's parameter list. */\n") + out
    sys.stdout.write(out)
    sys.stderr.write(r.stderr)
    os.unlink(tmp)
    if ctx:
        os.unlink(ctx)
    return r.returncode


if __name__ == "__main__":
    sys.exit(main())
