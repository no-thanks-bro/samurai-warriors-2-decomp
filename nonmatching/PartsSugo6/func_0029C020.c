/* func_0029C020 - a --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_0029C020.c --short
 * Score in the real unit (batch 55): best 154 bad, orig 460 / comp 440, 72.2%. Unchanged from staging.
 * Staging notes (staging/PartsSugo6.c, promoted in batch 55):
   PARKED (batch 53, 4 runs): best 72.2% (440/460 insns, 154 bad) with the
   form below. Certain: the switch (source order 0..4, 0xE, 0xF empty; 5; 9; 0xB gives the
   original beq chain 0xB, 9, 5, 0xF .. 0), the stack slots (q 0x40, u 0x30, p 0x20, t 0x10 =
   declaration order q, u, p, t), `!(3600.0f < d)` for the c.lt.s / bc1t tests, the first
   vu0SubVector through block-local pointers declared b then a (registers a0 / v0 / v1), the
   first f260 read through the global member (lw %lo(D_005C1570)) and the second through a
   block-local `PsSub *w`, func_002E8D30(1.0f) (f12 = the 1.0f of the w stores), the player
   loop (as ModelSugo6 func_002E8280's b4 / b5 / b6 chain). Residuals: (1) in the f260 block
   the original recomputes the whole square address (lui / sll / subu / addu, + 0x460) for the
   z select (no CSE, ~20 insns more), while in the player loop it reuses T + n * 14 like ours
   (forms tried: inline with int n, direct macro, a local n, an `s16 *e` per component, the
   pragma); (2) the player loop's register allocation: the original recomputes d[j]'s row
   (j * 12) inside the inner loop and keeps D_005C5C30 / &q / pl[j] / the table in a1 / a0 /
   a3 / v0 (ours hoists j * 12 and spills into t4 / t5); (3) operand evaluation order of the
   else-arm vu0SubVector. Not tried: opt_loop_invariants off, a 2-D table type for D_0038C9F0
   (80 records of 14 bytes per board). */
/* board square n's record (D_0038C9F0, 14 bytes: s16 x, z, ...; the small board's table is 0x460
   further on), re-evaluated at every use */
#define SG_SQ(n)                                                                          \
    (D_005C127A.size == 1 ? (s16 *)(D_0038C9F0 + (n) * 14)                                \
                          : (s16 *)(D_0038C9F0 + (n) * 14 + 0x460))
/* the board position of square n: (330 x, 0, 330 z, 1) */
static inline void ps_sqpos(QVec *p, int n) {
    p->x = 330.0f * SG_SQ(n)[0];
    p->y = 0.0f;
    p->z = 330.0f * SG_SQ(n)[1];
    p->w = 1.0f;
}
//@ func_0029C020 0x29C020
//== best
void func_0029C020(void) {
    PsSub *s = &D_005C1290.s;
    int j;
    switch (D_005C1290.s.f507) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0xE:
    case 0xF:
        break;
    case 5: {
        QVec q;
        QVec u;
        QVec p;
        QVec t;
        {
            f32 *b = D_005C1290.s.at;    /* operand registers: b, a declared in this order */
            f32 *a = D_005C1290.s.f240;
            vu0SubVector(&t, a, b);
        }
        if (!(3600.0f < vu0Distance2(&t, (void *)0x700000C0))) {
            vu0CopyVector(s->at, s->f240);
            vu0AddVector(s->eye, s->at, (f32 *)D_0038D300);
        } else {
            vu0SubVector(&u, s->f240, s->at);
            vu0Normalize(&u, &u);
            vu0ScaleVector(&u, &u, 60.0f);
            vu0AddVector(s->at, s->at, &u);
            vu0AddVector(s->eye, s->at, (f32 *)D_0038D300);
        }
        {
            PsSub *w = &D_005C1290.s;
            ps_sqpos(&p, D_005C1290.s.f260);
            vu0SubVector(&p, &p, w->f250);
            if (!(3600.0f < vu0Distance2(&p, (void *)0x700000C0))) {
                ps_sqpos(&p, w->f260);
                vu0CopyVector(w->f250, &p);
            } else {
                vu0Normalize(&p, &p);
                vu0ScaleVector(&p, &p, 60.0f);
                vu0AddVector(w->f250, w->f250, &p);
            }
            D_0039C4C0 = s;
        }
        for (j = 0; j < 4; j++) {
            int k;
            ps_sqpos(&q, SG_GAME->pl[j].fF);
            func_0029BA10(j, &q.x);
            vu0CopyVector(D_005C5C30.b[SG_GAME->pl[j].f22]->pos, &q);
            for (k = 0; k < 3; k++) {
                int f;
                if (k == 0) {
                    f = SG_GAME->pl[j].f24.b4 != 0;
                } else if (k == 1) {
                    f = SG_GAME->pl[j].f24.b5 != 0;
                } else {
                    f = SG_GAME->pl[j].f24.b6 != 0;
                }
                if (!f) {
                    ps_sqpos(&q, SG_GAME->pl[j].f11[k]);
                    vu0CopyVector(D_005C5C30.d[j][k]->pos, &q);
                }
            }
        }
        vu0CopyVector(D_005C5DB8.f->pos, s->f250);
        func_002E8D30(1.0f);
        func_001CF1F0();
        break;
    }
    case 9:
        if (D_005C1290.f7A == 0) {
            s->f507 = 10;
        }
        break;
    case 0xB:
        if (D_005C1290.f7A == 0) {
            s->f507 = 12;
        }
        break;
    }
}
