/* func_001F6A10 (0x1F6A10, 0x510, tu_001F5F00) - PARKED, batch 182. 77.2% (80 bad, 325 / 324).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F5F00.c --variants staging/nonmatching/tu_001F5F00/func_001F6A10.c
 * Diff class: registers in the else branch (the unit's own troops f4C / f4E / f50 / f52). The
 * flag-0x20000 branch (the officer's troops e->f80 and its list) is exact up to the branch
 * offsets: a pointer to the three s16 at 0x80, the clamp input in an int local first
 * (`n = t->cur + t->max * a / 100; v = MAX(MIN(t->max, n), 1);`, s16 v), and a loop pointer p
 * of its own declared above e. In the else branch the original keeps 0x51EB851F in a3, the
 * old f4E in t1 and a copy of f4C in v1 (made in the delay slot of the first compare) and loads
 * f52 in the delay slot of `beqz b`; here a3 holds the f4C copy and v1 the constant, and one
 * instruction is extra. Tried: the else branch on the fields directly (64.8% - 70.1%), with
 * locals max / old / c2 (this, 77.2%); MIN((int)max, ...), `x > max ? max : x`. Leads: the
 * order / type of max, old, c2 (s16 vs int), n2 = c2 - old as its own local, the (s16) casts
 * on n in the b == 0 sum. The first clamp of each branch: an int n with the MAX(MIN()) on a
 * second line is what removed the extra sign extension. The pragma sweep (57 settings) changed
 * nothing. */
typedef struct {
    s16 max;            /* 0x80 */
    s16 cur;            /* 0x82 */
    s16 peak;           /* 0x84 */
} T1F5Tr;
/* Big4E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_001DB650.c's TdbE) */
typedef struct T1F5E {
    u8 pad00[4];
    struct T1F5E *f04;  /* 0x04 next */
    u8 pad08[0x80 - 8];
    T1F5Tr f80;         /* 0x80 troops */
    u8 pad86[0xC0 - 0x86];
} T1F5E;

//@ func_001F6A10 0x1f6a10
//== best
void func_001F6A10(Unit88 *arg, int a, int b, int c) {
    T1F5U *u = (T1F5U *)arg;
    T1F5E *p;
        T1F5E *e;
    T1F5Tr *t;
    int n;
    int k;
    s16 old;
    s16 w;
    s16 v;
    if (c && (u->flags & 0x20000)) {
        return;
    }
    if (u->flags & 0x20000) {
        e = (T1F5E *)&D_004E5BE0.e[u->f14];
        t = &e->f80;
        n = t->cur + t->max * a / 100;
            v = MAX(MIN(t->max, n), 1);
            t->cur = MAX(MIN(t->max, v), 0);
        if (t->peak < t->cur) {
            t->peak = t->cur;
        }
        if (b) {
            return;
        }
        for (p = e->f04; p != NULL; p = p->f04) {
                    t = &p->f80;
            n = t->cur + t->max * a / 100;
            v = MAX(MIN(t->max, n), 1);
            t->cur = MAX(MIN(t->max, v), 0);
            if (t->peak < t->cur) {
                t->peak = t->cur;
            }
        }
    } else {
        s16 max = u->f4C;
                s16 c2;
                old = u->f4E;
                n = old + max * a / 100;
                n = MAX(MIN(max, n), 1);
                u->f4E = MAX(MIN(max, (s16)n), 0);
                c2 = u->f52;
                if (b) {
                    k = MAX(MIN(u->f50, c2 + ((s16)n - old)), 1);
                    u->f52 = MAX(MIN(u->f50, (s16)k), 0);
                } else {
                    w = (s16)(u->f50 - max) / 9 * u->f74;
                    k = MAX(MIN(w, c2 - old + w * a / 100), 1);
                    n = (s16)n + (s16)k;
                    u->f52 = MAX(MIN(u->f50, (s16)n), 0);
                }
    }
}
