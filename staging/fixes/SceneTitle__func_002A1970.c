/* Draws the title menu: the 6 or 7 entries on their curve (f6 1 / 2: the menu scrolls by one entry,
   3 / 4: the entries spread out from the centre or gather there; f5 counts 15 frames down), the
   chosen entry's glow and the name plate below it.
   func_002A1970 (SceneTitle, 0x2A1970, 0x1E30, VU0 + FPU) -- MATCH, batch 318 Part A.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneTitle__func_002A1970.c
   Its 7-byte table is a local array's initialiser: the unit's row in config/units.csv needs the
   .sdata range 0x39C190-0x39C198 (docs/notes/batch318.md, Part A). */
/* a curve point as a vector; the four control points from point k on into the matrix M (ST_SEG
   with the matrix named) */
#define ST_CPT(V, k)                                                                    \
    V.x = D_0038D390[k].x;                                                              \
    V.y = D_0038D390[k].y;                                                              \
    V.z = 0.0f;                                                                         \
    V.w = 0.0f;
#define ST_CSEG(M, k)                                                                   \
    ST_CPT(M.r[0], k)                                                                   \
    ST_CPT(M.r[1], k + 1)                                                               \
    ST_CPT(M.r[2], k + 2)                                                               \
    ST_CPT(M.r[3], k + 3)
/* the point of the menu's curve at T (0..4, wrapped round) into r[0], r[1]. N = the number of the
   function's locals q, out, m, mc: the stack has the five copies mc below all the others, so they
   are not locals of the block; as an inline, vu0CopyMatrix / vu0ApplyMatrix stay calls */
#define ST_CURVE(N, T)                                                                  \
    {                                                                                   \
        int x;                                                                          \
        int y;                                                                          \
        f32 t = T;                                                                      \
        f32 u;                                                                          \
                                                                                        \
        if (0.0f > t) {                                                                 \
            t += 4.0f;                                                                  \
        }                                                                               \
        if (4.0f <= t) {                                                                \
            t -= 4.0f;                                                                  \
        }                                                                               \
        if (1.0f >= t) {                                                                \
            ST_CSEG(m##N, 0)                                                            \
        } else if (2.0f >= t) {                                                         \
            t -= 1.0f;                                                                  \
            ST_CSEG(m##N, 3)                                                            \
        } else if (3.0f >= t) {                                                         \
            t -= 2.0f;                                                                  \
            ST_CSEG(m##N, 6)                                                            \
        } else if (4.0f >= t) {                                                         \
            t -= 3.0f;                                                                  \
            ST_CSEG(m##N, 9)                                                            \
        }                                                                               \
        u = 1.0f - t;                                                                   \
        q##N.x = u * u * u;                                                             \
        q##N.y = 3.0f * t * u * u;                                                      \
        q##N.z = 3.0f * t * t * u;                                                      \
        q##N.w = t * t * t;                                                             \
        vu0CopyMatrix(&mc##N, &m##N);                                                   \
        vu0ApplyMatrix(&out##N, &mc##N, &q##N);                                         \
        st_out(&x, &y, &out##N);                                                        \
        r[0] = x;                                                                       \
        r[1] = y;                                                                       \
    }
/* the wrapper of the pack image pair (i, j), defined below */
static void func_002A7670(int i, int j, s16 *pt, int a, int c, int b, f32 sx, f32 sy);

//@ func_002A1970 0x2a1970
//== fix
static void func_002A1970(void)
{
    u8 a;        /* the name plate's alpha */
    u8 c[4];
    s16 r[4];    /* the image's rect: x, y, w, h (-1: its own size) */
    f32 p[3];    /* the entry's place on the curve, its alpha, its scale */
    QVec q1, out1;
    StMat m1;
    QVec q2, out2;
    StMat m2;
    QVec q3, out3;
    StMat m3;
    QVec q4, out4;
    StMat m4;
    QVec q5, out5;
    StMat m5;
    StMat mc1, mc2, mc3, mc4, mc5;
    StWork *const w = &D_005C1860;
    int n;
    int cnt;
    int i;
    int j;
    int k;
    f32 s;
    f32 v;

    n = st_is1() ? 3 : 2;
    r[0] = 0;
    r[1] = 0;
    r[2] = -1;
    r[3] = -1;
    cnt = st_is1() ? 7 : 6;
    j = (w->f7 + cnt - n) % cnt;
    for (i = 0; cnt > i; i++) {
        k = j >= 5 ? j + 1 : j;
        if (w->f6 == 3) {
            func_002A07B0(p, i);
        } else if (w->f6 == 4) {
            func_002A0A40(p, i);
        } else {
            func_002A0180(p, i);
        }
        ST_CURVE(1, p[0])
        func_002A7670(k + 3, 0xB, r, (int)p[1], 1, 1, p[2], p[2]);
        if (j == w->f7) {
            if (w->f6 == 3) {
                ST_CURVE(2, p[0])
                func_002A7610(k + 3, r, (int)(128.0f - p[1]), 1.0f - p[2], 1.0f - p[2], 1, 2);
            } else if (w->f6 == 4) {
                s = 1.0f - (f32)w->f5 / 15.0f;
                ST_CURVE(3, ST_V3(i)->x)
                v = 128.0f + 128.0f * s;
                c[0] = v;
                c[1] = v;
                c[2] = v;
                c[3] = 0x80;
                func_002A76E0(k + 3, r, c, 1.0f, 1.0f, 1, 2);
            } else {
                ST_CURVE(4, ST_V3(i)->x)
                func_002A7610(k + 3, r, (int)(128.0f - p[1]), 1.0f - p[2], 1.0f - p[2], 1, 2);
            }
        }
        j = (j + 1) % cnt;
    }
    if (w->f6 == 3) {
        s = 1.0f - (f32)w->f5 / 15.0f;
        s = s * s;
    } else {
        s = 1.0f - (f32)w->f5 / 15.0f;
    }
    ST_CURVE(5, (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x)
    func_002A11B0(r[0], r[1], s);
    r[2] = 384.0f * s;
    r[3] = 58.0f * s * s;
    func_002A0C60(r, (int)(128.0f * s));
    a = 0x80;
    {
        /* the pack images of the entries' name plates */
        u8 tab[7] = {0x37, 0x35, 0x36, 0x3A, 0x33, 0x39, 0x34};

        func_001B4EF0(&w->lerp[6], r, &a, 0, 1.0f);
        func_002A7550(0x3B, r, 0x80, 1, 1);
        if (w->f6 == 1) {
            func_002A7550(tab[(w->f7 + 1) % cnt], r, 0x80 - a, 1, 1);
        } else if (w->f6 == 2) {
            func_002A7550(tab[(w->f7 + cnt - 1) % cnt], r, 0x80 - a, 1, 1);
        }
        func_002A7550(tab[w->f7], r, a, 1, 1);
    }
}
