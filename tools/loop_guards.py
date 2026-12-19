"""Find constant-init loop guards in the game's MWCC functions (batch 90's scanner, batch 91).

usage: tools/dk.sh python3 tools/loop_guards.py [--unit NAME]

A guard = `daddu rX, zero, zero` / `addiu rX, zero, K` followed (rX not redefined) by
`slti/sltiu at, rX, imm` and a `beqz at` forward branch that is a real loop guard (not a loop
head test). MWCC keeps such a guard only for a loop whose counter has an enum type (docs/guide/idioms.md
"Loop pragmas as plain C", rule (A)): write that loop's counter as an enum when the function is
decompiled. Prints one line per function: address, unit, C / asm / C+pragma state (from
src/*.c), guard count, and the guard addresses. A bound from memory (slt / sltu with a register)
is not caught. The `beqz` may lie up to GUARD_GAP instructions after the compare (batch 93: was
8, which missed StateShop 0x2E0BD0's main loop, 10 apart) as long as no other branch / jump and
no other write of $at lies between them. Reads the ELF (disc/SLUS_214.62); ~10 s."""
import csv, re, struct, sys, glob
import rabbitizer

GUARD_GAP = 40
ELF = 'disc/SLUS_214.62'
d = open(ELF, 'rb').read()
phoff, = struct.unpack_from('<I', d, 0x1C)
phnum, = struct.unpack_from('<H', d, 0x2C)
segs = []
for i in range(phnum):
    t, off, va, pa, fsz, msz, fl, al = struct.unpack_from('<8I', d, phoff + 32 * i)
    if t == 1 and fsz:
        segs.append((va, off, fsz))


def word(va):
    for sva, off, fsz in segs:
        if sva <= va < sva + fsz:
            return struct.unpack_from('<I', d, off + va - sva)[0]
    return None


# C state per function from src/*.c
state = {}
for f in glob.glob('src/*.c'):
    txt = open(f).read()
    for m in re.finditer(r'INCLUDE_ASM\("[^"]+",\s*(func_[0-9A-F]+)\)', txt):
        state[m.group(1).upper()] = 'asm'
    prag = False
    for line in txt.split('\n'):
        if line.startswith('#pragma push'):
            prag = True
        elif line.startswith('#pragma pop'):
            prag = False
        m = re.match(r'^[A-Za-z].*\b(func_[0-9A-F]{8})\s*\(', line)
        if m and not line.rstrip().endswith(';'):
            state[m.group(1).upper()] = 'C+pragma' if prag else 'C'

unit = None
if '--unit' in sys.argv:
    unit = sys.argv[sys.argv.index('--unit') + 1]


def btarget(ix):
    s = ix.disassemble()
    m = re.search(r'\. \+ 4 \+ \((-?0x[0-9A-Fa-f]+) << 2\)', s)
    if not m:
        return None
    return ix.vram + 4 + (int(m.group(1), 16) << 2)


def real_guard(ins, k, j, jj):
    """the compare is not inside a loop that starts at / after the init, and some backward
    branch after the guard jumps to a head between the guard and the guard's target"""
    a0 = ins[k].vram
    aj = ins[j].vram
    t = btarget(ins[jj])
    if t is None:
        return False
    back_ok = False
    for ix in ins:
        bt = btarget(ix)
        if bt is None or bt > ix.vram:
            continue
        if a0 <= bt <= aj:
            return False            # the compare is a loop head test
        if ins[jj].vram < bt < t and ix.vram < t:
            back_ok = True
    return back_ok


rows = list(csv.DictReader(open('config/functions.csv')))
total = 0
for r in rows:
    if r['class'] != 'mwcc':
        continue
    if unit and r['tu_name'] != unit:
        continue
    a = int(r['addr'], 16)
    n = int(r['size'], 16) // 4
    ins = []
    for k in range(n):
        w = word(a + 4 * k)
        ins.append(rabbitizer.Instruction(w, vram=a + 4 * k))
    guards = []
    for k, ix in enumerate(ins):
        s = ix.disassemble()
        m = re.match(r'(daddu|addiu)\s+\$(\w+),\s*\$zero,\s*(\$zero|[-0x0-9A-Fa-f]+)$', s)
        if not m:
            continue
        r_ = m.group(2)
        for j in range(k + 1, min(k + 12, n)):
            s2 = ins[j].disassemble()
            m2 = re.match(r'(slti|sltiu)\s+\$at,\s*\$' + r_ + r',\s*(\S+)$', s2)
            if m2:
                # the beqz may sit well after the slti (the scheduler fills the gap with the loop
                # preheader's set-up: 10 instructions in StateShop 0x2E0BD0, batch 93); stop at
                # any other branch / jump or a new write of $at
                for jj in range(j + 1, min(j + GUARD_GAP, n)):
                    s3 = ins[jj].disassemble()
                    if re.match(r'(beqz\s+\$at|beq\s+\$at,\s*\$zero)', s3):
                        if real_guard(ins, k, j, jj):
                            guards.append('%X' % ins[k].vram)
                        break
                    if re.match(r'(b|j)\w*\s', s3) or re.match(r'\w+\s+\$at,', s3):
                        break
                break
            # redefinition of r_
            if re.match(r'\w+\s+\$' + r_ + r',', s2) and not s2.startswith(
                    ('sw', 'sb', 'sh', 'sd', 'sq', 'swc1', 'beq', 'bne', 'blez', 'bgtz', 'bltz', 'bgez')):
                break
    if guards:
        total += 1
        nm = 'FUNC_%08X' % a
        print('%08X %-18s %-9s %3d  %s' % (a, r['tu_name'], state.get(nm, '-'), len(guards), ' '.join(guards)))
print('functions with a constant-init guard:', total)
