/* Raises the troops of a unit by a percent of their maximum: an officer's own and its list's, or a troop
   unit's two counts (with b the second one follows the first).
   func_001F6A10 (tu_001F5F00, 0x1F6A10, 0x510) -- MATCH, batch 322 Part H (was parked at 77.2%, batch
   182). No edit outside the function.
   What matched, all in the else branch: the clamp result in an s16 local, `v = MAX(MIN(max, n), 1);`
   (77.2% -> 85.8%); the division and the product in two statements (operand order of the mult); then
   the branch's own locals instead of the first branch's v, TOGETHER with u->f50 in an s16 local in the
   last arm (either alone: 71.9% / 86.1%). */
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
//== fix
void func_001F6A10(Unit88 *arg, int a, int b, int c) {
    T1F5U *u = (T1F5U *)arg;
    T1F5E *p;
    T1F5E *e;
    T1F5Tr *t;
    int n;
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
        s16 old = u->f4E;
        s16 cur;
        s16 add;
        s16 max2;
        s16 cur2;
        n = old + max * a / 100;
        cur = MAX(MIN(max, n), 1);
        u->f4E = MAX(MIN(max, cur), 0);
        cur2 = u->f52;
        if (b) {
            n = cur2 + (cur - old);
            add = MAX(MIN(u->f50, n), 1);
            u->f52 = MAX(MIN(u->f50, add), 0);
        } else {
            s16 cap = u->f50;
            max2 = cap - max;
            max2 = max2 / 9 * u->f74;
            n = cur2 - old + max2 * a / 100;
            add = MAX(MIN(max2, n), 1);
            n = cur + add;
            u->f52 = MAX(MIN(cap, (s16)n), 0);
        }
    }
}
