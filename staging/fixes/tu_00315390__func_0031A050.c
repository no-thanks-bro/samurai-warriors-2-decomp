/* Fix file, batch 202 (harness only). func_0031A050 (0x31A050, 0x880) -- NOT A MATCH (best
   81.0%, 138 bad, 521 of 541 instructions; with `#pragma opt_dead_assignments off` 86.7%, no
   pragma matches). Do not apply; the next attempt starts here.
   What it is: the rank page t's frame (ScenePreBattle.c, tu_002BBF00.c, tu_002F9D10.c call it
   with t = 0..3): eight sprites of texture 0x3F61 - row 0 and rows 1-3 of the page's (y, h)
   records over x .. x + 0x200, two short plates per row 2 / 3 (x + 0x210 .. x + 0x1B0 .. x,
   y + 0x1C, 0x14 high), drawn with key k (the 4th argument; the 3rd and 6th are not used) -
   then func_00319D40's colour band(s) at the bottom of the record rows (D_003986B0 kind
   colours: t 0 / 1 row 0 colour 0, t 2 row 1 colour 1, t 3 rows 2 and 3 colour 2).
   Found (each moved the score; all kept below):
   - the table is indexed `n + i` with `int n = t * 4;` (the original's `sll 2` at the top and
     a second `sll 3` later: (y, h) records of 8 bytes, four per page - not T315Rank's 32-byte
     record indexed by t, which gives one `sll 5`);
   - the sprites through an inline taking (xa, ya, xb, h) with `h + ya` for the far corner
     (both table words read before the sprite's stores; written in place: 30%);
   - p[0] made before a `for (i = 1; i < 8; i++)` creation loop (the original's first
     iteration is outside the loop);
   - the short plates as `for (i = 0; i < 2; i++)` with rows i + 2 and sprites i * 2 + 4 / + 5
     (a loop from 2 counts to 4: `slti 4`);
   - the bands as `if (t == 0 || t == 1) ... else if (t == 2) ... else if (t == 3)` (the
     original's `sltiu 2` range test; a switch gives a beq chain).
   What is left: the original takes the table words by their own symbols (D_0036DFE4 +
   n * 8 for row 0's h, spilled with sq / lq like the loop's start pointer &row[n + 1]) - that
   needs the table DECLARED as (y, h) rows (`extern T315RankE D_0036DFE0[];`, harness test with
   a renamed extern: the length becomes exactly 541 instructions, 69.9%); the cast view below
   (the unit's T315Rank kept) adds the field offsets to one base register instead (521
   instructions). With the declared rows, the inline's single-use `h` is read late (after the
   sprite's position store: MWCC substitutes it at its use), while the original reads it
   right after the record's y. Tried without effect or worse: a local `yb = h + ya` first in
   the inline, the position words before the colour words, the sprites as a macro or with
   explicit locals, the record passed by value (both words read first, 546 instructions,
   67.2%). The next try: the declared rows with h used twice or read through a
   two-definition local (agent brief, "two-definition local") so it stays at the call.
   For a real fix the unit's T315Rank becomes the (y, h) row type (func_0031A8D0 reads rows
   t * 4 + 2 / + 3: `.f10` / `.f18` -> `[t * 4 + 2].y` / `[t * 4 + 3].y`, to be checked).
   Checked (batch 202), the unit and include/ as on 2026-12-13:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00315390.c --variants staging/fixes/tu_00315390__func_0031A050.c
     -> best  diff  138 bad  comp 521  81.0% */
//@ func_0031A050 0x31a050
/* the rank-page records seen as (y, h) rows (T315Rank's 8 words = 4 rows) */
typedef struct {
    int y;
    int h;
} T315RankE;
#define T315_RK(i) (((T315RankE *)D_0036DFE0)[n + (i)])
/* a colour record of the table D_003986B0 (also in the func_003183B0 fix file: keep one) */
typedef struct {
    u8 r, g, b, a;
} T315Rgb;
extern T315Rgb D_003986B0[];
/* one sprite of texture 0x3F61: grey 0x80, texel corners uv0 / uv1, screen corners xa / ya -
   xb / h + ya at depth 0xFFFE */
static inline void t315_spr(u64 *q, u64 uv0, u64 uv1, int xa, int ya, int xb, int h)
{
    q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q[5] = uv0;
    q[7] = uv1;
    q[6] = SCE_GS_SET_XYZ(T315_PX(xa), T315_PY(T315_SY(ya)), 0xFFFE);
    q[8] = SCE_GS_SET_XYZ(T315_PX(xb), T315_PY(T315_SY(h + ya)), 0xFFFE);
}
//== best
void func_0031A050(int x, int y, int c, int k, int t, int a)
{
    u64 *p[8];
    int i;
    int n = t * 4;

    p[0] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
    p[0][3] = func_00107040(D_004E3078[0], 0x3F61);
    for (i = 1; i < 8; i++) {
        p[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
        p[i][3] = func_00107040(D_004E3078[0], 0x3F61);
    }
    t315_spr(p[0], SCE_GS_SET_UV(0x1988, 0x8), SCE_GS_SET_UV(0x19F8, 0x5F8), x + 0x200, y + T315_RK(0).y, x, T315_RK(0).h);
    for (i = 1; i < 4; i++) {
        t315_spr(p[i], SCE_GS_SET_UV(0x608, 0x1D48), SCE_GS_SET_UV(0x678, 0x1D78), x + 0x200, y + T315_RK(i).y, x, T315_RK(i).h);
    }
    for (i = 0; i < 2; i++) {
        t315_spr(p[i * 2 + 4], SCE_GS_SET_UV(0x8, 0x1D48), SCE_GS_SET_UV(0x5F8, 0x1D78), x + 0x210, y + T315_RK(i + 2).y + 0x1C, x + 0x1B0, 0x14);
        t315_spr(p[i * 2 + 5], SCE_GS_SET_UV(0x608, 0x1D48), SCE_GS_SET_UV(0x678, 0x1D78), x + 0x1B0, y + T315_RK(i + 2).y + 0x1C, x, 0x14);
    }
    for (i = 0; i < 8; i++) {
        func_00105A20(p[i], k);
    }
    if (t == 0 || t == 1) {
        func_00319D40(x, y + T315_RK(0).y + T315_RK(0).h - 0x28, 0, 0x200, 0x28, &D_003986B0[0].r, 0, 0x33);
    } else if (t == 2) {
        func_00319D40(x, y + T315_RK(1).y + T315_RK(1).h - 0x28, 0, 0x200, 0x28, &D_003986B0[1].r, 0, 0x33);
    } else if (t == 3) {
        func_00319D40(x, y + T315_RK(2).y + T315_RK(2).h - 0x28, 0, 0x200, 0x28, &D_003986B0[2].r, 0, 0x33);
        func_00319D40(x, y + T315_RK(3).y + T315_RK(3).h - 0x28, 0, 0x200, 0x28, &D_003986B0[2].r, 0, 0x33);
    }
}
