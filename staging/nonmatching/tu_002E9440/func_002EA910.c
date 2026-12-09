/* func_002EA910 (0x2EA910, 0x220, tu_002E9440) - PARKED, batch 154. 85.1% (22 bad, 134 / 131);
 * the pragma sweep finds nothing better (best is the plain version).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002E9440.c --variants staging/nonmatching/tu_002E9440/func_002EA910.c
 * Plays sound se on object obj: positionless sounds go to func_00244890 at once; bank 1 / 2
 * sounds play once per frame (bits in D_0059AAB8 f20 / f00[] / f10[]; obj 0 may repeat a
 * bank-1 sound), then the bank is remapped (flag) and func_002E9DB0 starts the voice.
 * Same: control flow and the bit tests. Different: (1) the original's `first` flag is
 * `beqz a0 -> 1; bnez a0 -> 0` (two branches; `switch (obj)` gives one, `obj == 0` sltiu);
 * (2) the original keeps ok, the case-1 compare constant and the temporaries in a3 and sets
 * ok = 1 once at a tail shared by both cases (`L60: a3 = 1`); ours uses t3 and two separate
 * `ok = 1`, 3 instructions shorter.
 * Tried (about 25 versions in 9 runs): if-chain / switch on the bank (switch: kept), the flag
 * as `obj == 0`, `!obj || !obj`, `obj ? 0 : 1`, a nested ternary, `switch (obj)` (kept); the
 * marking as an inline returning ok (same code), ok = 1 before the switch (worse), inline
 * parameters `obj == 0` / `!obj` / ternaries (worse, q gets folded). */
//@ func_002EA910 0x2ea910
//== best
int func_002EA910(u32 obj, int se, int flag) {
    Se3Queue *q;
    int b;
    int k;
    int first;
    int ok;
    u64 m;

    b = se >> 8;
    if (se3_flat(se)) {
        func_00244890(func_002EA880(se), 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    k = se & 0xFF;
    switch (obj) {
    case 0:
        first = 1;
        break;
    default:
        first = 0;
        break;
    }
    q = &D_0059AAB8;
    switch (b) {
    case 1:
        if (!first && (q->f20 & (1L << k))) {
            ok = 0;
        } else {
            q->f20 |= 1L << k;
            ok = 1;
        }
        break;
    case 2:
        m = 1L << (k & 0x3F);
        if ((m & q->f00[k >> 6]) || (q->f10[k >> 6] & m)) {
            ok = 0;
        } else {
            q->f00[k >> 6] |= m;
            ok = 1;
        }
        break;
    default:
        ok = 1;
        break;
    }
    if (!ok) {
        return 0;
    }
    if (flag) {
        se = se3_remap(se);
    }
    if ((se >> 8) >= 0xB5) {
        return 0;
    }
    return func_002E9DB0(obj, se);
}
