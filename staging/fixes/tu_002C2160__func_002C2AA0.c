/* func_002C2AA0 (tu_002C2160, 0x3A0) - MATCH, batch 288 (study): the parked file's best version with the first packet call's result named (`u64 g;` in the loop block; `g = func_00104B00(img, 0x1D00, k); p = func_00105980(func_00107000(g, func_00104E20(img, 0x3FFC, k)), 0);`): a named local passed straight to a call ranks among the declared locals, so it is numbered before ti and img / ti swap s5 / s4 (tools/regwhatif.py: swap r74 / r76; every declaration place of g matches). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants staging/fixes/tu_002C2160__func_002C2AA0.c */
/* func_002C2AA0 (0x2C2AA0, 0x3A0) -- PARKED, batch 188: best 96.1% (9 bad, 231 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002C2AA0.c --short
   Diff class: registers only (img and ti swap s4 / s5; every instruction in place).
   A list of n pack images at the positions t[i] (T2C2Pos, = ScenePreBattle.c's PbPos), the
   entry sel at full brightness, the others at 0.45; with f == 1 first the cursor bar
   func_0030C740 at t[sel].f4 - 2. The body is ScenePreBattle.c's PB_SLIDE (func_002D4CE0 /
   func_002D5160) without the slide: fixed size 0x88 x 0x1C, vram 0x1D00 instead of 0x1320.
   Called by func_002C7B50 (with D_0036D010, n 2) - the caller's prototype here is a guess
   from the registers.
   What decided the shape: PB_SLIDE's `i = 0; if (n > 0) for (; i < n; i++)` (two blez), the
   image address spelled out as in PB_SLIDE (CP_IMG(b, q->f8): 90.9%).
   Residual: the original keeps img in s5 and ti in s4 (sel's register, dead after the loop's
   `andi s7`); ours the other way round.
   Tried (4 runs + the pragma sweep): ternary / if-else for s, 10 orders of the five loop locals,
   `int i = 0;` (93.1%), img or ti at function scope, t[i] instead of q, CP_IMG; the 57 settings
   of tools/pragma_variants.py (none better).
   Next: give the image address its own block, or pass `img` through a `u8 *` / `CpBuf *`
   local, or ti read only through a copy of w / h taken right after func_001072C0. */
//@ func_002C2AA0 0x2c2aa0
void func_0030C740(int x, int y, int w, int h, int z, int a);
#define T2C2_ENT(b) ((CpEnt *)((u8 *)(b) + 0x10))
//== fix
void func_002C2AA0(CpBuf *b, T2C2Pos *t, u8 n, u8 sel, int k, int f)
{
    int i;
    if (f == 1) {
        func_0030C740(-0x3C, t[sel].f4 - 2, 0x100, 0x20, k, 0x80);
    }
    i = 0;
    if (n > 0) {
        for (; i < n; i++) {
            f32 s;
            u8 a;
            void *img;
            TexInfo *ti;
            u64 *p;
            u64 g;
            T2C2Pos *q = &t[i];
            s = (i == sel) ? 1.0f : 0.45f;
            img = (u8 *)b + b->size * T2C2_ENT(b)[q->f8].idx;
            ti = func_001072C0(img);
            g = func_00104B00(img, 0x1D00, k);
            p = func_00105980(func_00107000(g, func_00104E20(img, 0x3FFC, k)), 0);
            a = 128.0f * s;
            p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
            p[5] = SCE_GS_SET_UV(8, 8);
            p[7] = SCE_GS_SET_UV((ti->w - 1) << 4 | 8, (ti->h - 1) << 4 | 8);
            p[6] = SCE_GS_SET_XYZ(T2C2_X(q->f0), T2C2_Y(T2C2_SY(q->f4)), 0xFFFE);
            p[8] = SCE_GS_SET_XYZ(T2C2_X(q->f0 + 0x88), T2C2_Y(T2C2_SY(q->f4 + 0x1C)), 0xFFFE);
            func_00105A20(p, k);
        }
    }
}
