"""Build src/<Unit>.c from a harness-only staging file and splat's skeleton (a promotion).

Usage (after the unit's row is in config/units.csv and configure.py has written the skeleton):
    tools/dk.sh python3 tools/promote.py <Unit> [--check]

Reads staging/<Unit>.c and the skeleton src/<Unit>.c (configure's file: only INCLUDE_ASM
lines), keeps every line of the staging file and replaces each asm placeholder by the
function's INCLUDE_ASM line:
    /* func_X: asm */                                    -> INCLUDE_ASM(...)
    /* func_X: asm -- PARKED <why>, staging/nonmatching/<Unit>/func_X.c */
                                                         -> a one-line NON-MATCHING comment
                                                            pointing at nonmatching/<Unit>/
                                                            + INCLUDE_ASM(...)
(the comment's short form, batch 245: `/* func_X: NON-MATCHING (84.7%[, <why>]), best attempt in
nonmatching/<Unit>/func_X.c */` - score first, no staging path; add the diff class by hand)
(the comment may run over several lines). The old `asm. PARKED` + `#if 0` form (batch 55) is
refused: move such a block to nonmatching/ first. The function order (tags + placeholders)
must equal the skeleton's INCLUDE_ASM order, else nothing is written. --check only compares.
Moving staging/nonmatching/<Unit>/*.c to nonmatching/<Unit>/ is left to the caller (plain mv).
"""
import re
import sys


def short_why(text):
    """The text after PARKED in the short form of the src files: `84.7%` or `84.7%, <rest>`.
    Batch 245: the staging forms `(staging/nonmatching/U/f.c, best 84.7%)` and `best 99.1%
    (staging/nonmatching/U/f.c)` gave doubled parentheses and the staging path."""
    why = re.sub(r'\s*\*/\s*$', '', text).strip()
    why = re.sub(r',?\s*staging/nonmatching/\S+?\.c\s*,?', ' ', why).strip()
    while why.startswith('(') and why.endswith(')'):
        why = why[1:-1].strip()
    why = re.sub(r'\(\s*\)', '', why)
    why = re.sub(r'\bbest\s+(?=\d+(\.\d+)?%)', '', why)
    why = re.sub(r'\s+', ' ', why).strip(' ,;')
    m = re.search(r'\d+(\.\d+)?%', why)
    if m and m.start() > 0:  # the score first
        rest = (why[:m.start()] + why[m.end():]).strip(' ,;')
        why = m.group(0) + (', ' + rest if rest else '')
    # batch 265: `best 93.0% (prologue schedule)` gave `(93.0% (prologue schedule))`
    why = re.sub(r'^(\d+(?:\.\d+)?%)\s*\(([^()]*)\)', r'\1, \2', why)
    return why


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    check = '--check' in sys.argv
    if len(args) != 1:
        print(__doc__)
        sys.exit(2)
    unit = args[0]
    skel_path = 'src/%s.c' % unit
    stg = open('staging/%s.c' % unit).read().split('\n')
    skel = open(skel_path).read()
    if '//@ ' in skel:
        print('error: %s already has //@ tags (not a fresh skeleton)' % skel_path)
        sys.exit(1)
    order = re.findall(r'INCLUDE_ASM\("asm/nonmatchings/%s", (\w+)\);' % unit, skel)
    inc = 'INCLUDE_ASM("asm/nonmatchings/%s", %%s);' % unit
    out, seq, parked = [], [], []
    i, n = 0, len(stg)
    while i < n:
        line = stg[i]
        m_tag = re.match(r'^//@ (\w+) ', line)
        m_ph = re.match(r'^/\* (\w+): asm \*/\s*$', line)
        m_pk = re.match(r'^/\* (\w+): asm -- PARKED(.*)$', line)
        if m_tag:
            seq.append(m_tag.group(1))
            out.append(line)
        elif m_ph:
            seq.append(m_ph.group(1))
            out.append(inc % m_ph.group(1))
        elif m_pk:
            name = m_pk.group(1)
            text = m_pk.group(2)
            while not stg[i].rstrip().endswith('*/'):
                i += 1
                text += ' ' + stg[i].strip()
            out.append('/* %s: NON-MATCHING (%s), best attempt in nonmatching/%s/%s.c */'
                       % (name, short_why(text), unit, name))
            out.append(inc % name)
            seq.append(name)
            parked.append(name)
        elif re.match(r'^/\* \w+: asm', line):
            print('error: unhandled placeholder at line %d: %s' % (i + 1, line))
            sys.exit(1)
        elif line.strip() == '#if 0':
            print('error: #if 0 block at line %d: move it to nonmatching/ first' % (i + 1))
            sys.exit(1)
        else:
            out.append(line)
        i += 1
    if seq != order:
        print('ORDER MISMATCH: staging %d functions, skeleton %d' % (len(seq), len(order)))
        for a, b in zip(seq, order):
            if a != b:
                print('  staging %s  skeleton %s' % (a, b))
        sys.exit(1)
    tags = sum(1 for l in out if l.startswith('//@ '))
    incs = sum(1 for l in out if l.startswith('INCLUDE_ASM('))
    print('%s: %d functions, %d C (tagged), %d INCLUDE_ASM, parked: %s'
          % (unit, len(seq), tags, incs, ' '.join(parked) or '-'))
    if check:
        print('check only: nothing written')
        return
    open(skel_path, 'w', newline='\n').write('\n'.join(out))
    print('wrote', skel_path)


if __name__ == '__main__':
    main()
