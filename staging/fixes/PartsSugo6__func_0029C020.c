/* What it is: one frame of the board camera: the view point and the look-at mark move 60 units a frame
 * towards their targets, then every player's piece and side pieces are put on their squares.
 *   tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_0029C020.c
 * func_0029C020 (PartsSugo6, 0x730): MATCH (batch 330 Part D; was 72.2%). No edit outside the function: it stays global (tu_0027C110 and
 * tu_00327170 call it), no data range (its vector D_0038D300 stays the INCLUDE_RODATA above it).
 * What made it match: the square's address taken twice, once with an int and once with a u32 index
 * (ps_cells / ps_cellsu), for the look-at mark, with the int one twice for the pieces; the side pieces'
 * bits, squares and objects through inlines with u32 indices. */
//@ func_0029C020 0x29C020
//== fix
/* a square of the board size s, int and u32 square (tu_0027C110.c's t27_cells / t27_cellsu) */
static inline PsCell *ps_cells(int s, int sq) {
    if (s == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline PsCell *ps_cellsu(int s, u32 sq) {
    if (s == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the position of board square n; the first form computes the square's address twice, the second once */
static inline void ps_sqpos(QVec *p, int n) {
    p->x = 330.0f * ps_cells(D_005C127A.size, n)->x;
    p->y = 0.0f;
    p->z = 330.0f * ps_cellsu(D_005C127A.size, n)->z;
    p->w = 1.0f;
}
static inline void ps_sqposi(QVec *p, int n) {
    p->x = 330.0f * ps_cells(D_005C127A.size, n)->x;
    p->y = 0.0f;
    p->z = 330.0f * ps_cells(D_005C127A.size, n)->z;
    p->w = 1.0f;
}
/* side piece k of player j: 1 = hidden (ps_hid with u32 indices), its square, its object */
static inline int ps_hidu(u32 j, u32 k) {
    if (k == 0) {
        return SG_GAME->pl[j].f24.b4 != 0;
    }
    if (k == 1) {
        return SG_GAME->pl[j].f24.b5 != 0;
    }
    return SG_GAME->pl[j].f24.b6 != 0;
}
static inline int ps_sideu(u32 j, u32 k) {
    return SG_GAME->pl[j].f11[k];
}
static inline PsObjD *ps_objdu(u32 j, u32 k) {
    return D_005C5C30.d[j][k];
}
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
            f32 *a = s->f240;
            vu0CopyVector(s->at, a);
            vu0AddVector(s->eye, s->at, (f32 *)D_0038D300);
        } else {
            f32 *b = s->at;
            f32 *a = s->f240;
            vu0SubVector(&u, a, b);
            vu0Normalize(&u, &u);
            vu0ScaleVector(&u, &u, 60.0f);
            vu0AddVector(s->at, s->at, &u);
            vu0AddVector(s->eye, s->at, (f32 *)D_0038D300);
        }
        {
            PsSub *w = &D_005C1290.s;
            f32 *c;
            ps_sqpos(&p, D_005C1290.s.f260);
            c = w->f250;
            vu0SubVector(&p, &p, c);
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
            ps_sqposi(&q, SG_GAME->pl[j].fF);
            func_0029BA10(j, &q.x);
            vu0CopyVector(D_005C5C30.b[SG_GAME->pl[j].f22]->pos, &q);
            for (k = 0; k < 3; k++) {
                if (!ps_hidu(j, k)) {
                    ps_sqposi(&q, ps_sideu(j, k));
                    vu0CopyVector(ps_objdu(j, k)->pos, &q);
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
