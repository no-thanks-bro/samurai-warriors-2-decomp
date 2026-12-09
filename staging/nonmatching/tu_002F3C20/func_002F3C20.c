/* func_002F3C20 (0x2F3C20, 0x3E0, tu_002F3C20) - PARKED, batch 160. 81.6% (45 bad, 245 / 245).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002F3C20.c --variants staging/nonmatching/tu_002F3C20/func_002F3C20.c
 * Builds the five 8-vertex strips D_005E68E0 (GIF tag 0x303E400000008008 / 0x412): a random grey
 * per strip (128 * (0.75 + (0.125 - (rand % 25) / 100))), a random height (-3250 + (250 - rand % 500)) / 3,
 * alpha by vertex pair (jump table jtbl_0038F8E0: 0-3 / 4-5 / 6-7) and the stage texture set
 * (f2 == 0x13), x = -300 / 300 by parity.
 * Exact: the whole integer side - stage index (stg_cur(), then the game mode through the GameState
 * member D_004DEAB0.f4310 for the fresh lui / lw), the record through `Info64 *inf` (DistantView /
 * SceneStageSel idiom), the switch, the parity if with the even case first, declarations
 * st, set, j, i, s, y, h (j before i).
 * Not exact: the colours of the hoisted float constants. The original has 0.75 f0, 128 f1,
 * 0.125 f2, 100 f3, temp f4, 1/3 f5, y f6, 3 f7, -3250 f8, 250 f9, h f10; here 128.0 is coloured last
 * (f9) and everything after it moves down by one.
 * Tried without a change (12 runs): every operand order of the colour expression (constant first /
 * last, the sum either way round), the colour through an inline returning int or f32, through a
 * two- or three-definition f32 local, declaration orders. Pragma sweep: treetransformation off gave
 * 81.6% before the Info64 fix (the same thing the record pointer fixes); nothing else helps.
 * func_002F4DD0 (the only caller) needs this function as static C above it (it does not write v0). */
//@ func_002F3C20 0x2F3C20
//== best
static void func_002F3C20(void) {
    int st;
    u16 set;
    u32 j;
    u32 i;
    T2F3Str8 *s;
    f32 y;
    f32 h;

    st = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        st = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        st = 0x55;
    }
    {
        Info64 *inf = &D_004C7844[0][st];
        set = inf->f2;
    }
    for (i = 0; i < 5; i++) {
        s = &D_005E68E0[i];
        s->tag[0] = 0;
        s->tag[1] = 0;
        s->tag[2] = 0x11000000;
        s->tag[3] = 0x6C190018;
        s->gif[0] = 0x303E400000008008;
        s->gif[1] = 0x412;
        s->v[0].c[0] = (int)(128.0f * (0.75f + (0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f)));
        s->v[0].c[1] = (int)(128.0f * (0.75f + (0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f)));
        s->v[0].c[2] = (int)(128.0f * (0.75f + (0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f)));
        s->v[0].c[3] = 0x80;
        h = (-3250.0f + (250.0f - (f32)(int)(T2F3_RAND() % 500))) / 3.0f;
        for (j = 0; j < 8; j++) {
            s->v[j].c[0] = s->v[0].c[0];
            s->v[j].c[1] = s->v[0].c[1];
            s->v[j].c[2] = s->v[0].c[2];
            switch (j) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (set == 0x13) {
                    s->v[j].c[3] = 0;
                } else {
                    s->v[j].c[3] = 0x46;
                }
                break;
            case 4:
            case 5:
                if (set == 0x13) {
                    s->v[j].c[3] = 0x60;
                } else {
                    s->v[j].c[3] = 0x46;
                }
                break;
            case 6:
            case 7:
                if (set == 0x13) {
                    s->v[j].c[3] = 0xC;
                } else {
                    s->v[j].c[3] = 9;
                }
                break;
            }
            y = (f32)(int)(j >> 1);
            s->v[j].p[1] = h * y;
            s->v[j].st[0] = 0.33333334f * y;
            if (!(j & 1)) {
                s->v[j].p[0] = -300.0f;
                s->v[j].st[1] = 0.0f;
            } else {
                s->v[j].p[0] = 300.0f;
                s->v[j].st[1] = 1.0f;
            }
            s->v[j].st[2] = 1.0f;
            s->v[j].st[3] = 0.0f;
            s->v[j].p[2] = 0.0f;
            s->v[j].p[3] = 1.0f;
        }
    }
}
