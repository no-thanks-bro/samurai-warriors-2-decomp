#!/usr/bin/env python3
"""Self-test of configure.py's split stamp (batch 271): does the digest see what splat sees?

Usage: tools/dk.sh python3 tools/test_configure_stamp.py [src/<unit>.c]   (default src/sc_ctrl.c)

Changes nothing in the repo: it writes changed copies of one C unit into a temporary
directory and compares what configure.splat_c_view() reads from them, then compares
configure.split_inputs_digest() for the real units and for a changed data range.
Every line must end in True; the exit code is 1 otherwise.
"""
import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
import configure as C  # noqa: E402

src_path = ROOT / (sys.argv[1] if len(sys.argv) > 1 else "src/sc_ctrl.c")
src = src_path.read_text(encoding="utf-8")
tmp = Path(tempfile.mkdtemp(prefix="stamp_test_"))
a, b, c, e = (tmp / f"{k}.c" for k in "abce")
a.write_text(src, encoding="utf-8")
# b: a function body edited, INCLUDE_ASM / INCLUDE_RODATA text inside comments
b.write_text(src.replace("return", "return ", 1) + '\n/* INCLUDE_ASM("asm/x", func_FAKE); */\n'
             '// INCLUDE_RODATA("asm/x", D_FAKE);\n', encoding="utf-8")
# c: the first INCLUDE_ASM line removed
first = re.search(r"^INCLUDE_ASM\(.*$", src, re.M)
c.write_text(src.replace(first.group(0) + "\n", "", 1) if first else src + "\nINCLUDE_ASM(\"x\", y);\n",
             encoding="utf-8")
# e: one defined function renamed in its definition
name = [n for n in sorted(C.splat_c_view(a)[0]) if n.startswith("func_")][0]
pos = re.search(r"^[^\n;]*\b" + re.escape(name) + r"\([^;]*?\{", src, re.M | re.S).start()
e.write_text(src[:pos] + src[pos:].replace(name + "(", name + "x(", 1), encoding="utf-8")

va, vb, vc, ve = (C.splat_c_view(p) for p in (a, b, c, e))
results = [
    ("comment / body edits keep splat's view", va == vb),
    ("an INCLUDE_ASM line removed changes it", va != vc),
    (f"a definition renamed ({name}) changes it", va != ve),
]
import os  # noqa: E402
os.chdir(ROOT)
units = C.load_units()
d0 = C.split_inputs_digest(units, C.text_units(units, C.load_map_units()))
units2 = [dict(u) for u in units]
k = next(i for i, u in enumerate(units2) if u["lang"] == "c")
units2[k]["rodata"] = None if units2[k]["rodata"] else (0x374300, 0x374310)
d2 = C.split_inputs_digest(units2, C.text_units(units2, C.load_map_units()))
results += [
    ("a digest is made", d0 is not None),
    ("the same inputs give the same digest", d0 == C.split_inputs_digest(units, C.text_units(units, C.load_map_units()))),
    ("a changed data range changes it", d0 != d2),
]
for p in (a, b, c, e):
    p.unlink()
tmp.rmdir()
for what, ok in results:
    print(f"{what}: {ok}")
sys.exit(0 if all(ok for _, ok in results) else 1)
