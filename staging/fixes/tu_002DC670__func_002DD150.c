/* Counts the stun 0x15C and the timer 0x172 of c down by t frames; each time the stun has run a multiple of the step 0x170, f82 drops by one, at least 1 and at most f80, and f84 is kept at least f82.
   func_002DD150 (tu_002DC670, 0x200) - MATCH, batch 326 Part J (study; was 94.5%, [regs]). What made it match: the clamp to
   0..h[0] as an inline with s16 parameters around a minimum with INT parameters and an s16 result; the parked file had the
   minimum with s16 parameters, called twice. x stays an s16 local. No edit outside the function but the two inlines below.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002DC670__func_002DD150.c */

/* the lower of a and b */
static inline s16 t2de_low(int a, int b) {
    return (a < b) ? a : b;
}

/* the lower of n and m, at least 0 */
static inline s16 t2de_clamp0(s16 n, s16 m) {
    return (t2de_low(n, m) > 0) ? t2de_low(n, m) : 0;
}

//@ func_002DD150 0x2DD150
//== fix
void func_002DD150(Chara *c, f32 t) {
    s16 n;
    T2DEEnt *e;
    s16 *h;
    s16 x;
    int d;

    n = (int)((t > 1.0f) ? t : 1.0f);
    if (c->f15C > 0) {
        if (!(c->m.f30->f18 & 0x800)) {
            c->f15C = 0;
        } else {
            e = (T2DEEnt *)&D_004E5BE0.e[c->f178];
            d = 0xB4 - c->f15C;
            if (!(D_004E2F70[0] & 0x14280000) && !(e->fB8 & 2) && d % T2DE_170(c) == 0) {
                h = &e->f80;
                if (e->f82 > 0) {
                    x = e->f82 - 1;
                    if (x <= 0) {
                        x = 1;
                    }
                    h[1] = t2de_clamp0(h[0], x);
                    if (h[2] < h[1]) {
                        h[2] = h[1];
                    }
                }
            }
            if (n < c->f15C) {
                c->f15C -= n;
            } else {
                c->f15C = 0;
            }
        }
    }
    if (c->f172 > 0) {
        if (n < c->f172) {
            c->f172 -= n;
        } else {
            c->f172 = 0;
        }
        if (c->f172 == 0) {
            func_002EB0E0(c->f14E, 0x234);
            func_001536F0(c);
        }
    }
}
