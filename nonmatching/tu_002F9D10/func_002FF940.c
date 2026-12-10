/* func_002FF940 (0x2FF940, 0xA20, tu_002F9D10) - PARKED, batch 171. 83.1% (156 bad, 645 / 643).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002F9D10.c --variants nonmatching/tu_002F9D10/func_002FF940.c
 * 7 runs. Exact: the list window, the three volume rows, the bar of image 0x4E, the BGM text
 * and the rules; b / s in s4 / s3 once the loop's packet reads its four fields first.
 * Left: the four output buttons. The chosen one (block 1): the original reads all four fields
 * of D_0038F9E0[s[0]] (four %hi/%lo bases) before the first store - macro T2F9_SNDP2 is close
 * (scheduling and registers only). The loop over the other three: the original reads v, a, h,
 * y before the RGBAQ store, x after the first UV store, scales y after the second UV store and
 * reads h again for the last XYZ word; no form tried gives that order (all four first, sy
 * first: 83.1%; v / h / y first with x and the second h direct, either store order: 76-79%;
 * through a pointer e: worse). Lead: the loop's packet may be a different macro (the store
 * order 4, 5, 7, 6, 8 of T2F9_SPR with the fields read in it), or an inline function. */
//@ func_002FF940 0x2FF940
//== best
typedef struct {
    T2F9Item e[6];
} T2F9L6;
/* an output button of the sound page (.rodata D_0038F9E0[4]) */
typedef struct {
    int x;
    int y;
    int h;
    int v;
} T2F9Snd;
extern int D_0036DD90[];        /* .data: the sound list (T2F9L6) */
extern int D_0036DCF0[];        /* .data: BGM id per sound-test index (StateConfig.c) */
extern u8 D_004E1889[];         /* .bss: BGM unlocked bits (StateConfig.c) */
extern char *D_00380E20[];      /* .rodata: BGM names */
extern char *D_00380EC0[];      /* .rodata: the name of a locked BGM */
extern T2F9Snd D_0038F9E0[];    /* .rodata */
extern char D_0038FA28[];       /* .rodata: the number format */
extern s16 D_0039C280, D_0039C282, D_0039C284, D_0039C286;
/* all four fields read before the first store */
#define T2F9_SNDP(e, set)                                                                \
    {                                                                                    \
        q = func_00105980(tex, 0);                                                       \
        q[3] = tex;                                                                      \
        set;                                                                             \
        {                                                                                \
            int h = (e).h;                                                               \
            int v = (e).v;                                                               \
            int x = (e).x;                                                               \
            int sy = T2F9_SY((e).y);                                                     \
            q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);               \
            q[5] = SCE_GS_SET_UV(8, v << 4 | 8);                                         \
            q[7] = SCE_GS_SET_UV(0x60 << 4 | 8, (h + v) << 4 | 8);                       \
            q[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(sy), 0xFFFE);                      \
            q[8] = SCE_GS_SET_XYZ(T2F9_PX(x + 0x60), T2F9_PY(T2F9_SY(h) + sy), 0xFFFE);  \
        }                                                                                \
        func_00105A20(q, 0);                                                             \
    }
/* the four fields read first, y scaled at the XYZ words */
#define T2F9_SNDP2(e, set)                                                               \
    {                                                                                    \
        q = func_00105980(tex, 0);                                                       \
        q[3] = tex;                                                                      \
        set;                                                                             \
        {                                                                                \
            int h = (e).h;                                                               \
            int v = (e).v;                                                               \
            int x = (e).x;                                                               \
            int y = (e).y;                                                               \
            int sy;                                                                      \
            q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);               \
            q[5] = SCE_GS_SET_UV(8, v << 4 | 8);                                         \
            q[7] = SCE_GS_SET_UV(0x60 << 4 | 8, (h + v) << 4 | 8);                       \
            sy = T2F9_SY(y);                                                             \
            q[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(sy), 0xFFFE);                      \
            q[8] = SCE_GS_SET_XYZ(T2F9_PX(x + 0x60), T2F9_PY(T2F9_SY(h) + sy), 0xFFFE);  \
        }                                                                                \
        func_00105A20(q, 0);                                                             \
    }
/* as R with the stores in the order 4, 5, 6, 7, 8 */
/* the sound page: the list window, the four output buttons (image 0x29 for the chosen one
   s[0], 0x28 for the others), the three volume rows (func_002FCE20), a bar of image 0x4E, the
   sound-test entry (its BGM name when unlocked, else D_00380EC0's, and its number) and five
   rules */
int func_002FF940(CpBuf *b, u8 *s, u8 sel) {
    u8 a;
        u64 *p[3];
        T2F9Box r;
        char name[0x88];
        char num[0x80];
        T2F9L6 l;
        u64 tex;
        u64 *q;
        int i;
        int k;
        T2F9Snd *e;
    r.x = D_0039C280;
        r.y = D_0039C282;
        r.w = D_0039C284;
        r.h = D_0039C286;
    l = *(T2F9L6 *)D_0036DD90;
    func_002FB0F0(b, l.e, &r, 6, sel, 0, 1);
    func_001B4EF0(&D_005E7100.a[0], NULL, &a, 0, 1.0f);
    tex = func_00104F90(CP_IMG(b, 0x29), 0x1D00, 0x3FFC, 0);
    T2F9_SNDP2(D_0038F9E0[k], k = s[0])
    tex = func_00104F90(CP_IMG(b, 0x28), 0x1D00, 0x3FFC, 0);
    for (i = 0; i < 4; i++) {
        if (i != s[0]) {
            T2F9_SNDP(D_0038F9E0[i], 0)
        }
    }
    func_002FCE20(b, 0xFE, 0x81, 0x80, s[1] + 1, 0);
    func_002FCE20(b, 0xFE, 0xA1, 0x80, s[2] + 1, 0);
    func_002FCE20(b, 0xFE, 0xC1, 0x80, s[3] + 1, 0);
    tex = func_00104F90(CP_IMG(b, 0x4E), 0x1D00, 0x3FFC, 0);
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(tex, 0);
    }
    p[0][3] = tex;
    p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[0][5] = SCE_GS_SET_UV(0x8, 0x8);
    p[0][7] = SCE_GS_SET_UV(0x128, 0x188);
    p[0][6] = SCE_GS_SET_XYZ(T2F9_PX(0xE8), T2F9_PY(T2F9_SY(0xE0)), 0xFFFE);
    p[0][8] = SCE_GS_SET_XYZ(T2F9_PX(0xFA), T2F9_PY(T2F9_SY(0xFB)), 0xFFFE);
    p[1][3] = tex;
    p[1][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[1][5] = SCE_GS_SET_UV(0x128, 0x8);
    p[1][7] = SCE_GS_SET_UV(0x2E8, 0x188);
    p[1][6] = SCE_GS_SET_XYZ(T2F9_PX(0xFA), T2F9_PY(T2F9_SY(0xE0)), 0xFFFE);
    p[1][8] = SCE_GS_SET_XYZ(T2F9_PX(0x1D6), T2F9_PY(T2F9_SY(0xFB)), 0xFFFE);
    p[2][3] = tex;
    p[2][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[2][5] = SCE_GS_SET_UV(0x2E8, 0x8);
    p[2][7] = SCE_GS_SET_UV(0x408, 0x188);
    p[2][6] = SCE_GS_SET_XYZ(T2F9_PX(0x1D6), T2F9_PY(T2F9_SY(0xE0)), 0xFFFE);
    p[2][8] = SCE_GS_SET_XYZ(T2F9_PX(0x1E8), T2F9_PY(T2F9_SY(0xFB)), 0xFFFE);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], 0);
    }
    k = D_0036DCF0[s[4]];
    if (D_004E1889[k >> 3] & (u8)(1 << (k % 8))) {
        func_00120C98(name, D_00380E20[(u8)k]);
        func_00120820((u8 *)num, D_0038FA28, s[4] + 1);
    } else {
        func_00120C98(name, D_00380EC0[0]);
        func_00120820((u8 *)num, D_0038FA28, s[4] + 1);
    }
    func_0030B420(num, 0x100, 0xE4, 0, 0, 6, 16.0f);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(name, 0x124, 0xE4, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    for (i = 0; i < 5; i++) {
        func_002FBB50(b, 1, 8, 0x79 + i * 0x20, 0, 0x1F0, 8, a, 0);
    }
    return 0;
}
