/* func_002F4DD0 (0x2F4DD0, 0x150, tu_002F3C20) - PARKED, batch 160: MATCH (84 / 84) as soon as
 * func_002F3C20 and func_002F4000 are static C functions defined above it; this file carries
 * their drafts in its head, so the check below prints MATCH.
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002F3C20.c --variants staging/nonmatching/tu_002F3C20/func_002F4DD0.c
 * Why: both callees are leaves that never write v0 (no jal, no $v0 in their asm), and the
 * original's slot loop and clear loop keep their temporaries out of v0 (v1 / a0 / a1) - the guide's
 * "v0 vs v1 for a short temp" rule: with an extern or asm callee they come out one register lower.
 * Promote it together with the two callees (or when both match). Not a pragma matter, so no sweep. */
//@ func_002F4DD0 0x2F4DD0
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

static void func_002F4000(void) {
    f32 d[4];
    f32 *q = d;
    u32 i;
    u32 j;
    T2F3Str6 *s;

    q[3] = -460.0f;
    q[2] = -270.0f;
    q[0] = -310.0f;
    q[1] = -450.0f;
    for (i = 0; i < 4; i++) {
        s = &D_005E63E0[i];
        s->tag[0] = 0;
        s->tag[1] = 0;
        s->tag[2] = 0x11000000;
        s->tag[3] = 0x6C130018;
        s->gif[0] = 0x303E400000008006;
        s->gif[1] = 0x412;
        for (j = 0; j < 6; j++) {
            s->v[j].c[0] = 0x40;
            s->v[j].c[1] = 0x4C;
            s->v[j].c[2] = 0x60;
            switch (j) {
            case 0:
            case 2:
            case 4:
            case 5:
                s->v[j].c[3] = (int)(128.0f * (0.05f + (0.025f - (f32)(int)(T2F3_RAND() % 5) / 100.0f)));
                break;
            default:
                s->v[j].c[3] = (int)(128.0f * (0.1f + (0.025f - (f32)(int)(T2F3_RAND() % 5) / 100.0f)));
                break;
            }
            s->v[j].st[2] = 1.0f;
            s->v[j].st[3] = 0.0f;
            s->v[j].p[3] = 1.0f;
        }
        s->v[0].st[0] = 0.0f;
        s->v[0].st[1] = 0.0f;
        s->v[1].st[0] = 0.0f;
        s->v[1].st[1] = 1.0f;
        s->v[2].st[0] = 1.0f;
        s->v[2].st[1] = 1.0f;
        s->v[3].st[0] = 0.0f;
        s->v[3].st[1] = 0.0f;
        s->v[4].st[0] = 1.0f;
        s->v[4].st[1] = 0.0f;
        s->v[5].st[0] = 0.0f;
        s->v[5].st[1] = 1.0f;
        s->v[0].p[0] = q[3];
        s->v[0].p[1] = 0.0f;
        s->v[0].p[2] = 0.0f;
        s->v[1].p[0] = q[3];
        s->v[1].p[1] = q[0];
        s->v[1].p[2] = 0.0f;
        s->v[2].p[0] = q[3];
        s->v[2].p[1] = 0.0f;
        s->v[2].p[2] = q[1];
        q[3] += 250.0f;
        s->v[3].p[0] = q[2];
        s->v[3].p[1] = q[0];
        s->v[3].p[2] = 0.0f;
        s->v[4].p[0] = q[2];
        s->v[4].p[1] = 0.0f;
        s->v[4].p[2] = q[1];
        s->v[5].p[0] = q[2];
        s->v[5].p[1] = 0.0f;
        s->v[5].p[2] = 0.0f;
        q[2] += 250.0f;
    }
}

//== best
void func_002F4DD0(void) {
    u32 i;
    T2F3Rec *r;
    T2F3Slot *s;

    D_0039C75C = 0;
    D_0039C220 = 0xFF;
    for (i = 0, r = D_005E0B80; i < 0xFF; i++, r++) {
        func_00118BC0(r, 0x40);
        r->f00 = i;
    }
    D_0039C760 = 0;
    D_0039C224 = 0x40;
    for (i = 0; i < 0x40; i++) {
        s = &D_005E4BE0[i];
        func_00118BC0(s, 0x60);
        s->f59 = i;
        s->f58 = 0x28;
        s->tag[0] = 0;
        s->tag[1] = 0;
        s->tag[2] = 0x11000000;
        s->tag[3] = 0x6C040013;
        vu0CopyMatrix(s->m, (void *)0x70000000);
    }
    for (i = 0; i < 0x28; i++) {
        D_005E4B40[i] = NULL;
    }
    func_002F3C20();
    func_002F4000();
    D_0039C764 = 0;
    D_0039C768 = 0;
    D_0039C76C = 0;
}
