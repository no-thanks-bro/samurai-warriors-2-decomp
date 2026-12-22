/* func_003037D0 (0x3037D0, 0x520) - batch 328 Part C: MATCH (was 98.2%, one extra instruction).
 * What it is: starts the effect of a spawner row at a random cell of its kind, or near a random player who stands on one, aimed away from the row's centre.
 *
 * What made it match: the random pick and the player record are two nested inlines,
 * t303_chr(t303_pick(lst, cnt)). The element then is a value handed from one inline to the other
 * and MWCC folds the frame offset into its load (lw a1, 0xD0(a0)); with the read written inside the
 * vu0CopyVector operand it stays an address of its own (addiu a0, a0, 0xD0).
 * Outside the function: only the two inlines below. The function is a static
 * candidate (its only caller func_003031A0 is C in the unit). */
/* a random one of the n entries of l */
static inline int t303_pick(int *l, int n)
{
    return l[n ? t302_rand() % n : 0];
}

/* player record i */
static inline Chara *t303_chr(int i)
{
    return &D_00484350[i];
}

//@ func_003037D0 0x3037D0
//== fix
Eff *func_003037D0(T302Rec *r)
{
    u8 cell[2];
    int lst[2];
    T302XZ xz;
    QVec w;
    QVec v;
    QVec d;
    T302Col col;
    T302Fx *fx = t305_fx((T302Fx *)((u8 *)D_0039C4F0 + 0x10), r->d05);

    if (r->d06 == 0) {
        u8 *c;
        int n;
        col.n = 0;
        col.f0 = (u8 *)r;
        func_001907E0(func_00302F90, &col);
        n = col.n;
        if (n > 0) {
            c = (u8 *)&col.list[n ? t302_rand() % n : 0];
            v.x = c[0] * 5000 + t302_rand() * 5000 / 0xFFFF;
            v.y = func_00193780(0);
            v.z = c[1] * 5000 + t302_rand() * 5000 / 0xFFFF;
            v.w = 1.0f;
            v.y = func_001FA700(&v);
        } else {
            return 0;
        }
    } else {
        T304Idx i;
        int cnt = 0;
        for (i = 0; i < 2; i++) {
            if (((T304Cam *)D_004C4130)[i].b0) {
                func_00191510(&xz, &D_00484350[i].f40);
                cell[0] = (int)xz.x / 5000;
                cell[1] = (int)xz.z / 5000;
                if (func_00190F50(cell, r->d03)) {
                    lst[cnt++] = i;
                }
            }
        }
        if (cnt != 0) {
            vu0CopyVector(&v, &t303_chr(t303_pick(lst, cnt))->f40);
            v.x += 2000.0f * func_00300360(-1.0f, 1.0f);
            v.z += 2000.0f * func_00300360(-1.0f, 1.0f);
            xz.x = v.x;
            xz.z = v.z;
            cell[0] = (int)xz.x / 5000;
            cell[1] = (int)xz.z / 5000;
            if (func_00190F50(cell, r->d03)) {
                v.y = func_001FA700(&v);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    vu0CopyVector(&w, (void *)0x70000030);
    w.x = r->f08;
    w.z = r->f0C;
    vu0SubVector(&d, &v, &w);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    return func_00303D30(fx, &v, &d, r->d1C);
}
