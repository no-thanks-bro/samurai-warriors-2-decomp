/* func_001E8BE0 (0x1E8BE0, 0x5E0, tu_001E2F60) - PARKED. Batch 184 (3 runs): best 93.9% (27 bad,
 * 376 / 376), was 75.9% (batch 179) / 48.9% (batch 177).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E8BE0.c
 * What moved it (batch 184):
 *  - the event record read **directly**, `E2_EVD->` = `(&D_00582340[D_0039C5C0])` (the unit's
 *    extern is `E2Ev D_00582340[]` since batch 184; the unit's cast view E2_EV stays for every
 *    other function - the unit is 61/61 either way): a store through the cast view made MWCC
 *    reload the side index D_0039C5C0 at the second loop's head and after it, while the original
 *    keeps it in t0 (75.9% -> 91.0%); the first read `func_001DE9D0(E2_EV->fF0)` stays a cast
 *    view (the original keeps 0xF0 in the displacement; the direct form folds it into %lo);
 *    E2_SET direct as well made it worse (73.9% / 84.1%);
 *  - the last loop's inner counter is `j` (a reuse web, numbered after u / v) instead of a
 *    fresh `i` (91.2% -> 93.9%; `c` works the same).
 * Left (27 bad): (1) the first loop's address of E2_EVD: the original overwrites the side in t0
 *    (`subu t0, a0, t0`) and builds the record address in a2 with `lui a2` early; ours keeps t0
 *    and uses a1 / a2 the other way, and `addiu s4, sp, 0x78` (w = lk) sits later; (2) the last
 *    loop's s-registers: the original has k = s3, u = s2, v = s1, j = s0, ours k = s2, u = s1,
 *    v = s3 - v is numbered too early. Tried: a fresh u16 counter for the last loop (declared
 *    first or last: 92.3%), the first loop's fF0 test as a cast view (same 93.9%).
 * Leads: u / v as separate locals per loop (the first loop passing the calls' results straight),
 *    the n = 0 / lk clear order of the older header (below).
 * Older header (batch 177): the event's side-model set-up (caller tu_001DEA00 func_001E1210):
 * when s->f00 & 1, count the linked models (E2_EV->f68 bits below func_001DE9D0(E2_EV->fF0)),
 * give up at three, set E2_SET->n = cnt + 4 * n, func_001E3EE0(); then per model k of the
 * event's fF0 bits: remember the linked ones' four-slot rows (lk[2], cleared with `= {0}`), load
 * id fF4[k] / f134[k] (func_001E42A0 / 4310 / 4150 / 4730) and the f70[k] file (f6C bits); then
 * give each remembered row four free model slots, load the linked models, set D_0039C5C8 and
 * call func_001E8B70. The original sets n = 0 (s0) in the delay slot of the `= {0}` clear loop,
 * before the flag test; MWCC sinks `int n = 0` below the test. func_001E4310 returns u16. */
#define E2_EVD (&D_00582340[D_0039C5C0])
u16 func_001E4150(u16 id);
void func_001E4730(u16 k, u16 id, int a);
int func_001DE9D0(int n);
static inline u32 e2_bit1(u16 k) {
    return 1 << k;
}
static inline u16 *e2_lkp(u16 k) {
    return E2_SET->f30[k];
}
static inline u16 e2_f4(u16 k) {
    return E2_EV->fF4[k];
}
static inline u16 e2_f134(u16 k) {
    return E2_EV->f134[k];
}
static inline void e2_mdl(u16 k) {
    E2O10 *o = &E2_SET->f08[k];
    func_00147F60(o);
    func_00147F80(E2_EV->f70[k], o);
    E2_SET->f14[k] = 0;
    E2_SET->f24[k] |= 0x20;
}
//@ func_001E8BE0 0x1E8BE0
//== best
void func_001E8BE0(E2Scr *s) {
    int n = 0;
    u16 *lk[2] = {0};
    int cnt;
    u16 k;
    u16 **w;
    u32 bit;
    u16 u;
    u16 v;
    int j;
    int c;
    int i;
    if (!(s->f00 & 1)) {
        return;
    }
    
    cnt = func_001DE9D0(E2_EV->fF0);
    for (k = 0; k < cnt; k++) {
        if (e2_lnk(k)) {
            n++;
        }
    }
    if (n >= 3) {
        return;
    }
    E2_SET->n = cnt + n * 4;
    func_001E3EE0();
    w = lk;
    for (k = 0; k < E2_SET->n; k++) {
        bit = 1 << k;
        if (bit & E2_EVD->fF0) {
            if (bit & E2_EVD->f68) {
                *w++ = E2_SET->f30[k];
            }
            u = func_001E4310(func_001E42A0(E2_EVD->fF4[k]));
            v = func_001E4150(E2_EVD->f134[k]);
            func_001E4730(k, u, v);
            if (bit & E2_EVD->f6C) {
                E2O10 *o = &E2_SET->f08[k];
                func_00147F60(o);
                func_00147F80(E2_EVD->f70[k], o);
                E2_SET->f14[k] = 0;
                E2_SET->f24[k] |= 0x20;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        if (lk[j] == NULL) {
            break;
        }
        c = 0;
        for (k = 0; k < E2_SET->n; k++) {
            u32 m = e2_bit1(k);
            if (!(m & E2_EVD->fF0)) {
                lk[j][c] = k;
                c++;
                E2_EVD->fF0 |= m;
                if (c >= 4) {
                    break;
                }
            }
        }
    }
    for (k = 0; k < E2_SET->n; k++) {
        if (e2_lnk(k)) {
            u = func_001E4310(func_001E42A0(e2_f4(k)));
            v = func_001E4150(e2_f134(k));
            for (j = 0; j < 4; j++) {
                func_001E4730(E2_SET->f30[k][j], u, v);
            }
        }
    }
    D_0039C5C8[0] = 0x20;
    D_0039C5C8[3] = 0x50;
    D_0039C5C8[1] = 0x20;
    D_0039C5C8[2] = 0x20;
    func_001E8B70();
}
