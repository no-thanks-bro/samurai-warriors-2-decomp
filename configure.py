#!/usr/bin/env python3
"""Configure the Samurai Warriors 2 (SLUS_214.62) decomp build.

Runs inside the toolchain container (see docs/build.md):

    tools/dk.sh python3 configure.py        # split with splat + write build.ninja
    tools/dk.sh ninja                       # assemble, link, objcopy, sha1 check

Steps done here:
  1. splat split of config/SLUS_214.62.yaml  -> asm/, assets/, include/macro.inc,
     build/SLUS_214.62.ld, build/undefined_{funcs,syms}_auto.txt
  2. post-split fixups (see fixup_asm / fixup_undefined_auto)
  3. build.ninja: as -> ld -> objcopy -> tools/check.py

Options: --skip-split (only rewrite build.ninja from the existing split),
         --clean (delete asm/, assets/, build/ first).
"""
import argparse
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CONFIG = Path("config/SLUS_214.62.yaml")
BASENAME = "SLUS_214.62"
ORIGINAL = Path("disc") / BASENAME
BUILD = Path("build")
LD_SCRIPT = BUILD / f"{BASENAME}.ld"
UNDEF_SYMS = BUILD / "undefined_syms_auto.txt"
UNDEF_FUNCS = BUILD / "undefined_funcs_auto.txt"
ELF = BUILD / f"{BASENAME}.elf"
BIN = BUILD / BASENAME
MAP = BUILD / f"{BASENAME}.map"

CROSS = "mips-linux-gnu-"
ASFLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
LDFLAGS = "-EL --no-warn-rwx-segments"
CONFIG_INPUTS = [CONFIG, Path("config/symbol_addrs.txt"), Path("config/reloc_addrs.txt")]


# --------------------------------------------------------------------------
# 1. split
def run_split() -> None:
    import splat.scripts.split as split  # imported here so --skip-split works without splat

    # No splat cache: a full split takes ~10 s and the cache would skip
    # rewriting asm/ files that were deleted or edited by hand.
    split.main([CONFIG], modes=["all"], verbose=False, use_cache=False)


# --------------------------------------------------------------------------
# 2. fixups
_WORD_RE = re.compile(r"^(\s+/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+)\.word\s+0x([0-9A-F]{8})\b.*$")


def fixup_asm(asm_dir: Path) -> int:
    """EE `cvt.w.s` -> `trunc.w.s`.

    The EE has no rounding cvt.w.s: opcode 0x46000024 (COP1.S funct 0x24) always
    truncates. GNU as -march=r5900 rejects `cvt.w.s` and encodes `trunc.w.s` as
    exactly that word, so rabbitizer 1.16.2 (gnu mode) prints it as a raw `.word`.
    Rewriting it as `trunc.w.s fd, fs` keeps the bytes and keeps the function
    readable (and digestible by m2c). Only words with fmt=S, ft=0, funct=0x24.
    """
    changed = 0
    for path in sorted(asm_dir.rglob("*.s")):
        text = path.read_text()
        if "cvt.w.s" not in text:
            continue
        out = []
        n = 0
        for line in text.split("\n"):
            m = _WORD_RE.match(line)
            if m:
                w = int(m.group(2), 16)
                if (w & 0xFFFF003F) == 0x46000024:  # COP1, fmt=S, ft=0, funct=0x24
                    fs, fd = (w >> 11) & 31, (w >> 6) & 31
                    line = f"{m.group(1)}trunc.w.s  $f{fd}, $f{fs}"
                    n += 1
            out.append(line)
        if n:
            path.write_text("\n".join(out))
            changed += n
    return changed


_DEF_RE = re.compile(r"^\s*(?:glabel|alabel|dlabel|jlabel|ehlabel)\s+(\S+)", re.M)


def fixup_undefined_auto(asm_dir: Path) -> int:
    """Drop entries from undefined_*_auto.txt that the asm defines itself.

    splat 0.50.1 lists some symbols in undefined_syms_auto.txt / _funcs_auto.txt
    although spimdisasm emits them (alternate entry points, unaligned data
    symbols created while splitting strings). A linker-script assignment
    overrides the object's definition, so those symbols became ABSOLUTE and
    would not move with the code. Removing them keeps them section-relative.
    """
    defined = set()
    for path in asm_dir.rglob("*.s"):
        defined.update(_DEF_RE.findall(path.read_text()))
    removed = 0
    for auto in (UNDEF_SYMS, UNDEF_FUNCS):
        if not auto.exists():
            continue
        keep = []
        for line in auto.read_text().splitlines():
            m = re.match(r"\s*([\w.$]+)\s*=", line)
            if m and m.group(1) in defined:
                removed += 1
                continue
            keep.append(line)
        auto.write_text("".join(l + "\n" for l in keep))
    return removed


# --------------------------------------------------------------------------
# 3. build.ninja
def objects_from_ld_script() -> list:
    """Object files in link order, as listed in splat's linker script."""
    objs = []
    for m in re.finditer(r"^\s*(\S+\.o)\(\.\w+\);", LD_SCRIPT.read_text(), re.M):
        o = Path(m.group(1))
        if o not in objs:
            objs.append(o)
    return objs


def source_for(obj: Path) -> Path:
    # splat: build/<path>.s.o  <-  <path>.s   (c files will follow the same scheme)
    rel = obj.relative_to(BUILD)
    return rel.with_suffix("")


class Ninja:
    def __init__(self):
        self.lines = []

    def var(self, k, v):
        self.lines.append(f"{k} = {v}")

    def rule(self, name, command, description=None, **kw):
        self.lines.append(f"rule {name}")
        self.lines.append(f"  command = {command}")
        if description:
            self.lines.append(f"  description = {description}")
        for k, v in kw.items():
            self.lines.append(f"  {k} = {v}")
        self.lines.append("")

    def build(self, outs, rule, ins=(), implicit=(), order_only=(), variables=None):
        esc = lambda p: str(p).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")
        s = f"build {' '.join(esc(o) for o in outs)}: {rule}"
        if ins:
            s += " " + " ".join(esc(i) for i in ins)
        if implicit:
            s += " | " + " ".join(esc(i) for i in implicit)
        if order_only:
            s += " || " + " ".join(esc(i) for i in order_only)
        self.lines.append(s)
        for k, v in (variables or {}).items():
            self.lines.append(f"  {k} = {v}")

    def text(self):
        return "\n".join(self.lines) + "\n"


def write_ninja(objs: list) -> None:
    n = Ninja()
    n.lines.append("# Generated by configure.py - do not edit.")
    n.var("cross", CROSS)
    n.var("asflags", ASFLAGS)
    n.var("ldflags", LDFLAGS)
    n.lines.append("")
    n.rule("configure", "python3 configure.py", "Re-running configure.py (splat split)", generator="1", pool="console")
    n.rule("as", "${cross}as $asflags -o $out $in", "AS $in")
    n.rule("ld", f"${{cross}}ld $ldflags -T {UNDEF_SYMS} -T {UNDEF_FUNCS} -T {LD_SCRIPT} -Map {MAP} -o $out",
           "LD $out")
    n.rule("objcopy", "${cross}objcopy -O binary $in $out", "OBJCOPY $out")
    n.rule("check", f"python3 tools/check.py $in {ORIGINAL} --map {MAP}", "CHECK $in", pool="console")

    n.build(["build.ninja"], "configure", implicit=["configure.py", *CONFIG_INPUTS])
    n.lines.append("")
    for obj in objs:
        src = source_for(obj)
        if src.suffix != ".s":
            sys.exit(f"configure.py: no rule for {src} (only .s for now)")
        n.build([obj], "as", [src], implicit=["include/macro.inc"])
    n.lines.append("")
    n.build([ELF], "ld", objs, implicit=[LD_SCRIPT, UNDEF_SYMS, UNDEF_FUNCS])
    n.build([BIN], "objcopy", [ELF])
    # `check` never exists as a file, so it runs (and prints OK/FAIL) every time.
    n.build(["check"], "check", [BIN])
    n.lines.append("default check")
    Path("build.ninja").write_text(n.text())


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--skip-split", action="store_true", help="reuse the existing split, only rewrite build.ninja")
    ap.add_argument("--clean", action="store_true", help="delete asm/, assets/ and build/ before splitting")
    a = ap.parse_args()

    import os
    os.chdir(ROOT)
    if not ORIGINAL.exists():
        sys.exit(f"configure.py: {ORIGINAL} not found - extract the disc first (docs/build.md)")

    if a.clean:
        for d in ("asm", "assets", "build"):
            shutil.rmtree(d, ignore_errors=True)

    if not a.skip_split:
        run_split()
        n = fixup_asm(Path("asm"))
        print(f"configure.py: cvt.w.s -> trunc.w.s: {n} instructions")
        n = fixup_undefined_auto(Path("asm"))
        print(f"configure.py: removed {n} self-defined symbols from undefined_*_auto.txt")
    elif not LD_SCRIPT.exists():
        sys.exit("configure.py: --skip-split needs an existing split (run without it first)")

    objs = objects_from_ld_script()
    write_ninja(objs)
    print(f"configure.py: wrote build.ninja ({len(objs)} objects)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
