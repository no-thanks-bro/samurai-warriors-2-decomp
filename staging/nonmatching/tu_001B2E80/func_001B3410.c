/* func_001B3410 - NON-MATCHING (batch 282): best 98.7% (6 bad, orig 389 / compiled 389 insns)
 * against staging/tu_001B2E80.c (a --variants file: the version below replaces the
 * function's placeholder there). Diff class: registers - only the two constants of the
 * random-turn call `func_001B2E80(&e->f50, -3.1415927f, 3.1415927f, 0.0f)`: ours builds
 * -pi / pi in v1 / v0, the original in a0 / v1 (same instructions, same order).
 * tools/regwhatif.py: no renumbering, the interference graph differs - in ours one
 * constant temp web reaches from the 180.0f of the f42 block (+0x1cc) to the pi of the f40
 * block (+0x2c4), the original has two values there (something keeps v0 busy in the f40
 * block of the original).
 * Everything else is the original's: the combined early return, f96 as if / else, int k
 * for the effect id, `a->f40 > 0` (blez), the ready test as an int inline `? 1 : 0` with a
 * u32 index (staging file's blt_mdl_ready; u8 or `!= 0` give sltu or 1-4 more misses).
 * Tried (5 runs): KD u8 / int, RET nested / combined, F96 if / ternary, F40 `> 0` / `!= 0`
 * (16 versions), the ready test (8 forms), the call as an inline wrapper (constants inside
 * or as its arguments), lo / hi in locals, `0` for 0.0f - all 98.7%; the full pragma sweep
 * (57 settings): none better.
 * Lead: the f42 / f41 block (outer product, func_002DBE10, vu0Micro70, ApplyMatrix) in
 * another shape - the degree conversions in locals or an inline, the axis normalised into
 * another local - to split the constant web; or a value live across the f40 block.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001B2E80.c --variants staging/nonmatching/tu_001B2E80/func_001B3410.c --short
 */
//@ func_001B3410 0x1b3410
//== best
void func_001B3410(Bullet *e, BulletOwner *a, BulletVec *b, BulletVec *c, Chara *o) {
    BulletVec t1;
    BulletVec t0;
    BulletVec m[4];
    BulletVec ax;
    int k;
    int s;
    if (o != NULL && o->b19C_7 && (o->f15A == 3 || (a->f30 & 0x8000000))) {
        return;
    }
    e->f70 = a;
    e->f74 = (int)a->f39;
    e->f78 = (int)a->f36;
    e->f7C = (int)a->f3C;
    e->f80 = (int)a->f38;
    e->f88 = o;
    if (o != NULL) {
        e->f96 = o->f154;
    } else {
        e->f96 = 3;
    }
    if (a->f17 == 0xFF) {
        e->f84 = 0.0f;
        e->b1 = 1;
    } else {
        e->f84 = (int)a->f17;
        e->b1 = 0;
    }
    vu0CopyVector(&e->f00, b);
    if (o != NULL && (a->f41 != 0 || a->f42 != 0)) {
        vu0OuterProduct(&ax, c, &D_00377170);
        vu0Normalize(&ax, &ax);
        func_002DBE10(m, &ax, 3.1415927f * a->f42 / 180.0f);
        vu0Micro70(m, m, 3.1415927f * a->f41 / 180.0f);
        vu0ApplyMatrix(&e->f10, m, c);
    } else {
        vu0CopyVector(&e->f10, c);
    }
    vu0CopyVector(&e->f20, &e->f10);
    if (a->f40 > 0) {
        func_001B2E80(&e->f50, -3.1415927f, 3.1415927f, 0.0f);
    } else {
        e->f50.x = 0.0f;
        e->f50.y = 0.0f;
        e->f50.z = 0.0f;
        e->f50.w = 0.0f;
    }
    e->f60.x = 0.0f;
    e->f60.y = 0.0f;
    e->f60.z = 0.0f;
    e->f60.w = 0.0f;
    if (a->f30 & 0x8000) {
        e->fA4 = func_001B2F90(&e->f10, b, e->f88, 0.5235988f, 0.0f);
        if (e->fA4 != NULL) {
            vu0SubVector(&e->f10, &e->fA4->f90, &e->f00);
            vu0Normalize(&e->f10, &e->f10);
            vu0CopyVector(&e->f20, &e->f10);
        }
        e->fA4 = NULL;
    } else if (a->f30 & 0x10000) {
        e->fA4 = func_001B2F90(&e->f10, b, e->f88, 0.5235988f, 0.0f);
        vu0Normalize(&e->f10, &e->f10);
    } else {
        e->fA4 = NULL;
    }
    vu0ScaleVector(&t0, &e->f10, e->f74);
    vu0ScaleVector(&t1, &e->f20, e->f7C);
    vu0AddVector(&e->f30, &t1, &e->f00);
    vu0CopyVector(&e->f40, &e->f30);
    e->b0 = 1;
    e->fB0 = 0;
    if (a->f30 & 1) {
        e->f00.y = e->f30.y = func_001FA700(&e->f30);
    }
    k = a->f45;
    if (k != 0xFF) {
        if (e->b3) {
            k = D_0036C630[k];
        }
        func_00257A50(k, &e->f98, &e->f9C, &e->fB8, &e->f30, &e->f10, e->f88);
    }
    s = a->f26;
    if (s != 0xFFFF && s != 0) {
        if (e->f88 != NULL && (e->f88->f158 == 0x58 || e->f88->f158 == 0x59 || e->f88->f158 == 0x5A || e->f88->f158 == 0x5B)) {
            s += e->f88->f158 - 0x58;
        }
        if (blt_mdl_ready(s)) {
            e->fA0 = func_001C5B70();
            if (e->fA0 != NULL) {
                func_00150070(e->fA0, &D_00515060[s]);
                e->fA0->used = 1;
            }
        }
    }
    e->fA8 = 0;
    e->fAC = 0;
}
