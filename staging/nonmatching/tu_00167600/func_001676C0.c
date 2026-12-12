/* func_001676C0 (0x1676C0, 0x270, tu_00167600) - PARKED, batch 183. 95.5% (10 bad, 156 / 156).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00167600.c --variants staging/nonmatching/tu_00167600/func_001676C0.c
 * Diff class: registers of the last loop (the blades at 0x58). The original keeps the counter
 * in s0, the blade in s1 and the loop's own copy of w (the induction pointer) in s2; here the
 * counter is s2 and the copy s0. Everything else is exact. What it took so far: one exit (if /
 * else, no early return); the kind ranges written `(u32)(w->f48 - 0x6C) <= 3` (with `< 4`, or
 * as a switch, the first operand of || / && became a value in v0 instead of `sltiu at`; the
 * switch makes a jump table, 60%); u32 counters; the last loop with its own counter j and
 * blade q (`u32 j; T167Rec *q;` in this order: 95.5%; with p / i shared with the other
 * blocks: 94.2% - 94.9%). The pragma sweep (57 settings) changed nothing. Leads: the last
 * loop as a while loop or with a pointer to w->r58, the first loop's counter shared with it,
 * the declaration order of i / p / q / j. */
//@ func_001676C0 0x1676C0
//== best
int func_001676C0(Chara *o, T167Wpn *w, int on, int on2, f32 f, int follow, u16 mask)
{
    int r = 0;
    u32 i;
    T167Rec *p;
    u32 j;
        T167Rec *q;
    

    if ((u32)(w->f48 - 0x6C) <= 3 || (u32)(w->f48 - 0x3C) <= 3) {
        if (w->r58[1] != NULL && w->r58[1]->b60_0) {
            func_00167600(o, w->r58[1], on, f);
            r = 1;
        }
    } else {
        if (w->r50[1] != NULL && w->r50[1]->b60_0) {
            for (i = 0; i < 2; i++) {
                if (w->r50[i] != NULL && w->r50[i]->b60_0) {
                    func_00167600(o, w->r50[i], on && (mask & (1 << i)), f);
                    r = 1;
                }
            }
        } else {
            p = w->r50[0];
            if (p != NULL && p->b60_0) {
                func_00167600(o, p, on && on2, f);
                r = 1;
                if (follow && p->f68 != NULL) {
                    func_0016DAE0(p, w->f68);
                }
            }
        }
        if (!((u32)(w->f48 - 0x30) <= 7) && !((u32)(w->f48 - 0x14) <= 7)) {
            for (j = 0; j < 2; j++) {
                q = w->r58[j];
                if (q != NULL && q->b60_0) {
                    func_00167600(o, q, on && on2, f);
                    r = 1;
                    if (follow && q->f68 != NULL) {
                        func_0016DAE0(q, w->f68);
                    }
                }
            }
        }
    }
    return r;
}
