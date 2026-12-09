/* func_002F4000 (0x2F4000, 0x2B0, tu_002F3C20) - PARKED, batch 160. 14.1% (199 bad, 168 / 170);
 * 22.8% with `#pragma dead_code off` (pragma sweep, core set).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002F3C20.c --variants staging/nonmatching/tu_002F3C20/func_002F4000.c
 * Builds the four 6-vertex strips D_005E63E0 (GIF tag 0x303E400000008006 / 0x412): colour 0x40 /
 * 0x4C / 0x60, alpha 128 * (0.05 + (0.025 - (rand % 5) / 100)) for vertices 0, 2, 4, 5 (a switch:
 * the compare chain runs 5, 4, 2, 0) and 128 * (0.1 + ...) for 1, 3; then fixed st, and positions
 * x / -310 / -450 with two x values that step by 250 per strip (start -460 and -270).
 * Wrong structure, not a spelling: the original keeps the two x values in stack memory (sp 0x5C =
 * -460, 0x58 = -270, a 16-byte local at 0x50), copies them with lw / sw and adds 250 with lwc1 /
 * add.s / swc1; every vertex constant (0, 1.0, -310, -450) is stored from an integer register, and
 * -310 / -450 are built as `lui; dsll32; dsra32` - the sign extension of a forwarded lw. That looks
 * like a memory-resident local array (4 floats at sp 0x50: -310, -450, -270, -460?) whose constant
 * entries were forwarded into the stores; every local array / QVec / pointer / volatile form
 * tried here is promoted to float registers (swc1 stores) instead.
 * Next: find what keeps a 4-float local in memory (address passed to an inline or a
 * variable index in an unrolled loop), then the constant set-up order. */
//@ func_002F4000 0x2F4000
//== best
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
