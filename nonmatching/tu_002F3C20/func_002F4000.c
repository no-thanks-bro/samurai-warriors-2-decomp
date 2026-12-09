/* func_002F4000 (0x2F4000, 0x2B0, tu_002F3C20) - PARKED, batch 160; batch 164: 90.0% (25 bad,
 * 170 / 170; was 14.1%, 22.8% with `#pragma dead_code off`).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002F3C20.c --variants nonmatching/tu_002F3C20/func_002F4000.c
 * Builds the four 6-vertex strips D_005E63E0 (GIF tag 0x303E400000008006 / 0x412): colour 0x40 /
 * 0x4C / 0x60, alpha 128 * (0.05 + (0.025 - (rand % 5) / 100)) for vertices 0, 2, 4, 5 (a switch:
 * the compare chain runs 5, 4, 2, 0) and 128 * (0.1 + ...) for 1, 3; then fixed st, and positions
 * x / -310 / -450 with two x values that step by 250 per strip (start -460 and -270).
 * Batch 164 (7 runs, ~110 versions): the memory-resident x values and the integer stores are
 * **integer copies of float locals**: four scalar f32 locals (x0 -460, x1 -270, y -310, z -450),
 * every vertex value written as `*(int *)&dst = *(int *)&x0;` (taking the address keeps x0 / x1
 * at sp 0x5C / 0x58; y / z are forwarded constants, hence `lui; dsll32; dsra32`), and the 0 / 1.0
 * after the inner loop as `*(int *)&dst = 0` / `0x3F800000` (as float stores they come from f3 / f4:
 * 57.6%). Declaration order j before i gives the loop registers (80.6% -> 90.0%). A local array /
 * union of the four gives 27.6%. The original probably had int (or union) vertex fields.
 * Left (25 bad): the colouring of two hoisted float constants - the original has 0.1 f2, 0.05 f3,
 * 128 f4, 0.025 f5, 100 f6, 250 f1; here 128 and 0.05 are swapped (f3 / f4), and the prologue's
 * schedule follows. Not moved by: 128 / 100 as int literals; the alpha through an inline with
 * every argument order (r, m, b / m, b, r / r, b with 128 in the body), an inline for the rand
 * part, the product written constant-last; switch layouts (default first 82.9%, cases 5, 4, 2, 0
 * 82.4%, if forms 16-80%). The same problem as func_002F3C20 (128 coloured out of place): both
 * likely need one fix. */
//@ func_002F4000 0x2F4000
//== best
static void func_002F4000(void) {
    f32 x0;
    f32 x1;
    f32 y;
    f32 z;
    u32 j;
    u32 i;
    T2F3Str6 *s;

    x0 = -460.0f;
    x1 = -270.0f;
    y = -310.0f;
    z = -450.0f;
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
        *(int *)&s->v[0].st[0] = 0;
        *(int *)&s->v[0].st[1] = 0;
        *(int *)&s->v[1].st[0] = 0;
        *(int *)&s->v[1].st[1] = 0x3F800000;
        *(int *)&s->v[2].st[0] = 0x3F800000;
        *(int *)&s->v[2].st[1] = 0x3F800000;
        *(int *)&s->v[3].st[0] = 0;
        *(int *)&s->v[3].st[1] = 0;
        *(int *)&s->v[4].st[0] = 0x3F800000;
        *(int *)&s->v[4].st[1] = 0;
        *(int *)&s->v[5].st[0] = 0;
        *(int *)&s->v[5].st[1] = 0x3F800000;
        *(int *)&s->v[0].p[0] = *(int *)&x0;
        *(int *)&s->v[0].p[1] = 0;
        *(int *)&s->v[0].p[2] = 0;
        *(int *)&s->v[1].p[0] = *(int *)&x0;
        *(int *)&s->v[1].p[1] = *(int *)&y;
        *(int *)&s->v[1].p[2] = 0;
        *(int *)&s->v[2].p[0] = *(int *)&x0;
        *(int *)&s->v[2].p[1] = 0;
        *(int *)&s->v[2].p[2] = *(int *)&z;
        x0 += 250.0f;
        *(int *)&s->v[3].p[0] = *(int *)&x1;
        *(int *)&s->v[3].p[1] = *(int *)&y;
        *(int *)&s->v[3].p[2] = 0;
        *(int *)&s->v[4].p[0] = *(int *)&x1;
        *(int *)&s->v[4].p[1] = 0;
        *(int *)&s->v[4].p[2] = *(int *)&z;
        *(int *)&s->v[5].p[0] = *(int *)&x1;
        *(int *)&s->v[5].p[1] = 0;
        *(int *)&s->v[5].p[2] = 0;
        x1 += 250.0f;
    }
}
