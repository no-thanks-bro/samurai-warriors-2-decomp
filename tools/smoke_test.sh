#!/usr/bin/env bash
# Toolchain smoke test - needs no game data. Re-run any time:
#
#   tools/smoke_test.sh            (from Git Bash / Linux; re-executes itself in Docker)
#   tools/dk.sh bash /work/tools/smoke_test.sh
#   .\tools\dk.ps1 bash /work/tools/smoke_test.sh      (PowerShell)
#   SMOKE_KEEP=1 ... keeps the generated files in build/smoke_test/
#
# What it proves:
#   1. GNU as (-march=r5900) assembles EE-specific code (lq/sq, MMI, 3-operand
#      mult, pipeline-1 ops, VU0 macro ops) to the correct encodings.
#   2. ld links it at 0x00100000 with a minimal linker script; readelf/objcopy work.
#   3. rabbitizer (independent decoder) agrees with every encoded instruction.
#   4. spimdisasm disassembles the linked ELF.
#   5. splat round trip: split the toy ELF (whole file, PS2 style), re-assemble,
#      re-link, objcopy -O binary  ->  byte-identical to the original ELF.
#   6. decompals' PS2 binutils produce the same .text bytes.
#   7. Reports how GNU as treats the R5900 short-loop erratum (informational).
# Exit code 0 = all checks passed.
set -euo pipefail

if [[ "${SW2_TOOLCHAIN:-}" != 1 ]]; then
    here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    exec "$here/dk.sh" env SMOKE_KEEP="${SMOKE_KEEP:-0}" bash /work/tools/smoke_test.sh "$@"
fi

CROSS=mips-linux-gnu-
ASFLAGS=(-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections)
T="$(mktemp -d /tmp/sw2-smoke.XXXXXX)"
# SMOKE_KEEP=1 keeps the work files in build/smoke_test/ (gitignored) for inspection.
cleanup() {
    if [[ "${SMOKE_KEEP:-0}" == 1 && -d /work ]]; then
        rm -rf /work/build/smoke_test && mkdir -p /work/build && cp -r "$T" /work/build/smoke_test
        echo "(work files kept in build/smoke_test/)"
    fi
    rm -rf "$T"
}
trap cleanup EXIT
cd "$T"

fails=0
pass() { printf '  [PASS] %s\n' "$*"; }
fail() { printf '  [FAIL] %s\n' "$*"; fails=$((fails + 1)); }
info() { printf '  [INFO] %s\n' "$*"; }

echo "== tool versions"
info "$(${CROSS}as --version | head -1)"
info "$(${CROSS}ld --version | head -1)"
info "$(splat --version 2>&1 | tail -1)"
info "$(spimdisasm --version 2>&1 | tail -1)"
info "rabbitizer $(python3 -c 'import importlib.metadata as m; print(m.version("rabbitizer"))')"
info "$(objdiff-cli --version 2>&1 | head -1)"
info "$(mips-ps2-decompals-as --version | head -1) [decompals PS2 fork]"
info "wibo: $(wibo --version 2>&1 | head -1)"
m2c --help >/dev/null 2>&1 && info "m2c: ok" || fail "m2c --help"
asm-differ --help >/dev/null 2>&1 && info "asm-differ: ok" || fail "asm-differ --help"

# --------------------------------------------------------------------------
echo "== 1-2. assemble + link R5900 code"
cat > smoke.s <<'EOF'
.set noat
.set noreorder

.section .text, "ax"
.globl _start
.type _start, @function
_start:
    lui       $a0, %hi(data_words)
    addiu     $a0, $a0, %lo(data_words)
    lq        $t0, 0x0($a0)          # 128-bit load
    lq        $t1, 0x10($a0)
    paddw     $t2, $t0, $t1           # MMI0: parallel add word
    pextlw    $t3, $t0, $t1           # MMI0: parallel extend lower word
    pcpyld    $t4, $t2, $t3           # MMI2: parallel copy lower doubleword
    sq        $t2, 0x20($a0)          # 128-bit store
    mult      $v0, $a1, $a2           # EE 3-operand mult
    mult1     $v0, $a1, $a2           # pipeline-1 multiply
    madd1     $v0, $a1, $a2
    div1      $zero, $a1, $a2
    mflo1     $v1
    qmfc2     $t5, $vf1               # VU0 macro mode
    vadd.xyzw $vf1, $vf2, $vf3
    jr        $ra
    nop
.size _start, . - _start

# Kept in its own function: rabbitizer 1.16.x does not decode the EE's
# 3-operand multu (rd != 0), so spimdisasm emits the whole function as .word.
.globl multu3_fn
.type multu3_fn, @function
multu3_fn:
    multu     $v1, $a1, $a2           # EE 3-operand multu
    jr        $ra
    nop
.size multu3_fn, . - multu3_fn

.section .data, "aw"
.balign 16
.globl data_words
data_words:
    .word 1, 2, 3, 4, 5, 6, 7, 8
    .space 16

.section .rodata, "a"
.balign 8
.globl smoke_str
smoke_str:
    .asciz "SW2 smoke test"
    .balign 8

.section .bss, "aw", @nobits
.balign 16
.globl smoke_bss
smoke_bss:
    .space 64
EOF

cat > smoke.ld <<'EOF'
OUTPUT_ARCH(mips)
ENTRY(_start)
SECTIONS
{
    . = 0x00100000;
    .text   : { *(.text) }
    .data   : { *(.data) }
    .rodata : { *(.rodata) }
    .bss (NOLOAD) : { *(.bss) }
    /DISCARD/ : { *(.MIPS.abiflags) *(.reginfo) *(.pdr) *(.gnu.attributes) *(.comment) *(.mdebug*) }
}
EOF

if ${CROSS}as "${ASFLAGS[@]}" -o smoke.o smoke.s; then pass "as -march=r5900 assembled smoke.s"; else fail "as"; exit 1; fi
if ${CROSS}ld -EL -z max-page-size=0x1000 --no-warn-rwx-segments -T smoke.ld -o smoke.elf smoke.o; then
    pass "ld linked smoke.elf"; else fail "ld"; exit 1; fi
${CROSS}objcopy -O binary -j .text smoke.elf smoke_text.bin && pass "objcopy -O binary (.text)" || fail "objcopy"

hdr="$(${CROSS}readelf -h smoke.elf)"
grep -q 'Machine:.*MIPS' <<<"$hdr" && pass "readelf: Machine = MIPS" || fail "readelf machine"
grep -q 'Entry point address:.*0x100000' <<<"$hdr" && pass "readelf: entry = 0x100000" || fail "readelf entry"
flags="$(grep 'Flags:' <<<"$hdr" | sed 's/^ *Flags: *//')"
grep -q '5900' <<<"$flags" && pass "readelf: e_flags has 5900 ($flags)" || fail "e_flags: $flags"
taddr="$(${CROSS}readelf -SW smoke.elf | awk '{for (i = 1; i <= NF; i++) if ($i == ".text") { print $(i + 2); exit }}')"
[[ "$taddr" == 00100000 ]] && pass ".text VMA = 0x00100000" || fail ".text VMA = $taddr"

# Expected encodings (hand-derived from the EE Core Instruction Set Manual).
# 'x' = relocated, checked by mnemonic only. Trailing '!' = known rabbitizer gap
# (word must match; rabbitizer may report it as invalid).
cat > expected.txt <<'EOF'
x        lui
x        addiu
78880000 lq
78890010 lq
71095008 paddw
71095c88 pextlw
714b6389 pcpyld
7c8a0020 sq
00a61018 mult
70a61018 mult1
70a61020 madd1
70a6001a div1
70001812 mflo1
482d0800 qmfc2
4be31068 vadd.xyzw
03e00008 jr
00000000 nop
00a61819 multu!
03e00008 jr
00000000 nop
EOF

if ! python3 - smoke_text.bin expected.txt <<'EOF'
import struct, sys, rabbitizer
data = open(sys.argv[1], "rb").read()
exp = [l.split() for l in open(sys.argv[2]) if l.strip()]
words = struct.unpack("<%dI" % (len(data) // 4), data)
bad = 0
if len(words) != len(exp):
    print(f"  [FAIL] .text has {len(words)} words, expected {len(exp)}"); bad += 1
for i, (w, (ew, emn)) in enumerate(zip(words, exp)):
    ins = rabbitizer.Instruction(w, vram=0x100000 + i * 4, category=rabbitizer.InstrCategory.R5900)
    text = ins.disassemble()
    tok = text.split()[0]
    ok_word = ew == "x" or int(ew, 16) == w
    gap = emn.endswith("!")
    emn = emn.rstrip("!")
    # rabbitizer spells the no-interlock COP2 moves as e.g. "qmfc2.ni"
    ok_mn = tok == emn or tok.startswith(emn + ".")
    if gap and ok_word and not ok_mn:
        print(f"  [INFO] +0x{i*4:02x}: {w:08x} ({emn} rd,rs,rt) encoded correctly by gas; "
              f"rabbitizer {rabbitizer.__version__} cannot decode it (known gap) -> '{text.split('#')[0].strip()}'")
        continue
    if not (ok_word and ok_mn):
        bad += 1
        print(f"  [FAIL] +0x{i*4:02x}: {w:08x} '{text}' expected {ew} {emn}")
if bad == 0:
    print(f"  [PASS] all {len(words)} instruction words have the expected encoding, rabbitizer (R5900) decodes each one as expected")
sys.exit(1 if bad else 0)
EOF
then
    fails=$((fails + 1))
fi

# --------------------------------------------------------------------------
echo "== 4. spimdisasm on the linked ELF"
if spimdisasm elfObjDisasm --instr-category r5900 smoke.elf spim_out >spim.log 2>&1 && grep -rqs 'paddw' spim_out; then
    pass "spimdisasm elfObjDisasm -> $(grep -rl 'paddw' spim_out | head -1 | sed "s#$T/##")"
else
    fail "spimdisasm elfObjDisasm (see log below)"; tail -20 spim.log
fi

# --------------------------------------------------------------------------
echo "== 5. splat round trip (whole-file split -> rebuild -> byte compare)"
mkdir rt && cp smoke.elf rt/smoke.elf && cd rt
python3 - <<'EOF'
# Generate a PS2-style splat config for the toy ELF from its section headers.
import hashlib
from elftools.elf.elffile import ELFFile
data = open("smoke.elf", "rb").read()
with open("smoke.elf", "rb") as f:
    elf = ELFFile(f)
    s = {sec.name: sec for sec in elf.iter_sections()}
    text, dat, rod, bss = s[".text"], s[".data"], s[".rodata"], s[".bss"]
    end_alloc = rod["sh_offset"] + rod["sh_size"]
    syms = {sym.name: sym["st_value"] for sym in elf.get_section_by_name(".symtab").iter_symbols()}
    yaml = f"""name: smoke
sha1: {hashlib.sha1(data).hexdigest()}
options:
  basename: smoke
  target_path: smoke.elf
  elf_path: build/smoke.elf
  base_path: .
  platform: ps2
  compiler: EEGCC
  asm_path: asm
  src_path: src
  build_path: build
  ld_script_path: smoke.ld
  section_order: [".text", ".data", ".rodata", ".bss"]
  auto_link_sections: [".data", ".rodata", ".bss"]
  find_file_boundaries: False
  create_undefined_funcs_auto: True
  undefined_funcs_auto_path: undefined_funcs_auto.txt
  create_undefined_syms_auto: True
  undefined_syms_auto_path: undefined_syms_auto.txt
  symbol_addrs_path: [symbol_addrs.txt]
  subalign: null
segments:
  - [0, databin, elf_header]
  - name: main
    type: code
    start: 0x{text['sh_offset']:X}
    vram: 0x{text['sh_addr']:X}
    bss_size: 0x{bss['sh_size']:X}
    subsegments:
      - [0x{text['sh_offset']:X}, asm, text]
      - [0x{dat['sh_offset']:X}, data, data]
      - [0x{rod['sh_offset']:X}, rodata, rodata]
      - {{ type: bss, vram: 0x{bss['sh_addr']:X}, name: bss }}
  - [0x{end_alloc:X}, databin, elf_trailer]
  - [0x{len(data):X}]
"""
open("smoke.yaml", "w").write(yaml)
open("symbol_addrs.txt", "w").write(
    f"_start = 0x{syms['_start']:X}; // type:func\n"
    f"multu3_fn = 0x{syms['multu3_fn']:X}; // type:func\n")
EOF

cat > build.py <<'EOF'
# Minimal configure+build, the same shape real projects use (configure.py + splat API).
import subprocess, sys
from pathlib import Path
import splat.scripts.split as split
split.main([Path("smoke.yaml")], modes="all", verbose=False)
objs = []
for e in split.linker_writer.entries:
    if e.object_path is None or not e.src_paths:
        continue
    src = Path(e.src_paths[0]); obj = Path(e.object_path)
    if obj in objs:  # one entry per section of the same file
        continue
    obj.parent.mkdir(parents=True, exist_ok=True)
    if src.suffix == ".s":
        cmd = ["mips-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi", "-G0",
               "-no-pad-sections", "-Iinclude", "-o", str(obj), str(src)]
    else:
        sys.exit(f"unexpected source type: {src}")
    subprocess.run(cmd, check=True)
    objs.append(obj)
print(f"  [INFO] splat produced {len(objs)} objects: " + ", ".join(str(o) for o in objs))
EOF
if python3 build.py > split.log 2>&1; then
    grep '\[INFO\]' split.log || true
    pass "splat split + assemble"
    if grep -q 'paddw' asm/text.s && grep -q 'vadd.xyzw' asm/text.s; then
        pass "splat/spimdisasm emitted real EE mnemonics in asm/text.s (not .word)"
    else
        fail "asm/text.s lacks EE mnemonics"; head -40 asm/text.s
    fi
    ld_args=(-EL --no-warn-rwx-segments -T undefined_syms_auto.txt -T undefined_funcs_auto.txt -T smoke.ld -Map build/smoke.map -o build/smoke.elf)
    if ${CROSS}ld "${ld_args[@]}" > ld.log 2>&1 && ${CROSS}objcopy -O binary build/smoke.elf build/smoke.bin; then
        a="$(sha1sum < smoke.elf | cut -d' ' -f1)"; b="$(sha1sum < build/smoke.bin | cut -d' ' -f1)"
        if [[ "$a" == "$b" ]]; then
            pass "rebuilt file is byte-identical to the original ELF (sha1 $a, $(stat -c %s smoke.elf) bytes)"
        else
            fail "rebuilt sha1 $b != original $a"; cmp -l smoke.elf build/smoke.bin | head -10
        fi
    else
        fail "re-link"; cat ld.log
    fi
else
    fail "splat split/assemble (log follows)"; tail -30 split.log
fi
cd "$T"

# --------------------------------------------------------------------------
echo "== 6. decompals PS2 binutils give identical .text"
mips-ps2-decompals-as "${ASFLAGS[@]}" -o smoke_dp.o smoke.s
${CROSS}objcopy -O binary -j .text smoke.o a.bin
${CROSS}objcopy -O binary -j .text smoke_dp.o b.bin
cmp -s a.bin b.bin && pass "mips-ps2-decompals-as .text == mips-linux-gnu-as .text" || fail "decompals as differs"

# --------------------------------------------------------------------------
echo "== 7. R5900 short-loop erratum handling (informational)"
# gas enables -mfix-r5900 by default with -march=r5900: in a short loop it will
# not move an instruction into the branch delay slot (reorder mode only).
# Under .set noreorder (what splat emits) the bytes are left untouched.
cat > loop_noreorder.s <<'EOF'
.set noreorder
.text
loop:
    addiu $a0, $a0, -1
    bnez  $a0, loop
    addiu $a1, $a1, 1
    jr    $ra
    nop
EOF
cat > loop_reorder.s <<'EOF'
.text
loop:
    addiu $a0, $a0, -1
    addiu $a1, $a1, 1
    bnez  $a0, loop
    jr    $ra
EOF
size_of() { ${CROSS}objcopy -O binary -j .text "$1" "$1.bin" && stat -c %s "$1.bin"; }
for f in loop_noreorder loop_reorder; do
    ${CROSS}as "${ASFLAGS[@]}" -o $f.o $f.s 2>/dev/null
    ${CROSS}as "${ASFLAGS[@]}" -mno-fix-r5900 -o ${f}_nofix.o $f.s 2>/dev/null
    info "$f.s: default (fix on) = $(size_of $f.o) bytes, -mno-fix-r5900 = $(size_of ${f}_nofix.o) bytes"
done

echo
if [[ $fails == 0 ]]; then echo "SMOKE TEST: PASS"; else echo "SMOKE TEST: FAIL ($fails failed checks)"; exit 1; fi
