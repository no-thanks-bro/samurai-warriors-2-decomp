/* func_002D0970 (0x2D0970, 0xA70) -- PARKED, batch 101: then 89.1% (74 bad, comp 668 vs orig 668; batch 115: 3 more runs, no change).
   best 98.2% (14 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_dead_assignments off / opt_pulloutconstants off` around the
   function (staging/fixes/ScenePreBattle__func_002D0970.c, applied here); the version before it is kept as
   `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
   Re-run:
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants nonmatching/ScenePreBattle/func_002D0970.c --short
   The team's name row: by t->f460 (1-3 kinds) one name centred at x (func_001B0C70), two names
   at x - 0x14 / x + 0x14 (func_001B0D90 / func_001B0C70) with a sprite (texture 0x3F57,
   alpha a) between them, or three names with two sprites between them, centred on their total
   width (name widths 16 * glyph width / 20 of the cmnparts font, as func_002D2CF0 / cmnparts
   func_001B0D90). Name colours from a PbI3 copy of the .data template D_0036D220.
   Structure and every instruction kind match (the if-chain, the inline width computed 2, 0, 1
   then 0 and 1 again, the sprite macros, the CSE'd z / y words, the sq / lq spill). Residual =
   colouring only: the original keeps the font pointer &D_00361E70 in a1 and t->f460 in a2 (ours
   a2 / a1); from that follow the case-3 registers of the widths (orig W2 v1, id0 a2, W0 v0,
   id1 a0; ours a1 / a0 / v1 / v0) and the spill slots of x0 / x1 (orig 0xB0 / 0xC0).
   What was tried (9 runs): `switch` instead of the if-chain (worse, 670 instructions), the
   total width in 4 orders (no change), the font pointer: a local (needed: a direct
   `D_00361E70.width` folds into `lw %lo(D_00361E88)`, 82%), declared first / after the copy /
   last / as `const` / assigned by a statement / inside the inline (80%), the inline's
   parameter order, t->f460 in an `int` / `u8` local declared before or after it (no change),
   declaration orders of x0 / x1 / f (89.1% with x1 first). By the batch-96 numbering rule the
   font pointer must be numbered after the t->f460 value; a declared local is numbered before
   the optimiser's temps.
   Batch 115 (3 runs, 34 versions, none better than 89.1%): (1) the head as statements in all 6
   orders of the copy / `f = &D_00361E70;` / `n = t->f460;`, with no n, a u8 n or an int n;
   (2) the font pointer as a later web (f first holds `(PbFont *)D_0036D220` for the copy: 87.9%,
   the f460 value then goes to a0), in `p` (`p = (u64 *)&D_00361E70;`, p's later webs the
   sprites: 89.1%), from an inline `pb_font()` returning it (89.1%); (3) t->f460 read into x0 /
   xa / xb (reused later) or a first-declared `int n` (89.1%), into x1 (88.6%), each also with f
   declared last or assigned by a statement. Nothing moves f460 / the font out of a1 / a2: the
   original gives the font the LOWER register, so it must be numbered after the f460 value; a
   constant address assigned once is not a "real" web (guide: it is forward-substituted and ranks
   below the parameters), and a first web that is a constant address does not split f either.
   In branch 1 the original also loads t->f461[0] into a2 (f460's register, dead there; ours a3
   because a2 still holds the font).
   Ideas left: a font pointer that is a real web - a value with two unfolded definitions or one
   that comes from a load (e.g. a `PbFont *` read from memory or returned by a non-inline call
   in the original); check cmnparts.c's callers of D_00361E70 for the original's spelling.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r160 one value in
   ours, v1 / a2 in the original. */
//@ func_002D0970 0x2d0970
typedef struct { int v[3]; } PbI3;
extern int D_0036D220[];        /* .data template: the name colours of the three kinds */
typedef struct { u8 pad0[0x18]; u8 *width; } PbFont;
extern PbFont D_00361E70;       /* cmnparts.c CpFont (its 0x18 = D_00361E88, the glyph widths) */
extern u8 D_004E2FBE[];         /* .bss: the name id of each kind */
//== best
#pragma push
#pragma opt_dead_assignments off
#pragma opt_pulloutconstants off
static inline int pb_namew(PbFont *f, int id)
{
    int w;
    if (id + 0x297 >= 0x2C8) {
        w = 0;
    } else {
        w = 16.0f * f->width[id + 0x297] / 20.0f;
    }
    return w;
}
#define PB_NW(i) pb_namew(f, D_004E2FBE[t->f461[i]])
#define PB_NAME(i, nx) func_001B0C70(D_004E2FBE[t->f461[i]], nx, y, z, k, col.v[t->f461[i]], 5, 0x80, 16.0f, 16.0f)
#define PB_SPR(x0)                                                                      \
    p = func_00105980(4, 0);                                                            \
    p[3] = func_00107040(D_004E3078[0], 0x3F57);                                        \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);                      \
    p[5] = SCE_GS_SET_UV(0x908, 0x788);                                                 \
    p[7] = SCE_GS_SET_UV(0xA78, 0x8F8);                                                 \
    p[6] = SCE_GS_SET_XYZ(PB_X(x0), PB_Y(PB_SY(y - 5)), 0xFFFE - z);                    \
    p[8] = SCE_GS_SET_XYZ(PB_X((x0) + 0x18), PB_Y(PB_SY(y + 0x13)), 0xFFFE - z);        \
    func_00105A20(p, k);
void func_002D0970(int x, int y, int z, int k, u8 a, PbTeam *t)
{
    PbI3 col = *(PbI3 *)D_0036D220;
    u64 *p;
    int x1;
    int x0;
    PbFont *f = &D_00361E70;
    int xa;
    int xb;

    if (t->f460 == 1) {
        PB_NAME(0, x - PB_NW(0) / 2);
    } else if (t->f460 == 2) {
        PB_SPR(x - 0xC);
        func_001B0D90(D_004E2FBE[t->f461[0]], x - 0x14, y, z, k, col.v[t->f461[0]], 5, 0x80, 16.0f, 16.0f);
        PB_NAME(1, x + 0x14);
    } else if (t->f460 == 3) {
        x0 = x - (PB_NW(0) + 0x50 + PB_NW(1) + PB_NW(2)) / 2;
        xa = x0 + PB_NW(0) + 8;
        x1 = xa + 0x20;
        xb = x1 + PB_NW(1) + 8;
        PB_SPR(xa);
        PB_SPR(xb);
        PB_NAME(0, x0);
        PB_NAME(1, x1);
        PB_NAME(2, xb + 0x20);
    }
}
#pragma pop

//== nopragma
static inline int pb_namew(PbFont *f, int id)
{
    int w;
    if (id + 0x297 >= 0x2C8) {
        w = 0;
    } else {
        w = 16.0f * f->width[id + 0x297] / 20.0f;
    }
    return w;
}
#define PB_NW(i) pb_namew(f, D_004E2FBE[t->f461[i]])
#define PB_NAME(i, nx) func_001B0C70(D_004E2FBE[t->f461[i]], nx, y, z, k, col.v[t->f461[i]], 5, 0x80, 16.0f, 16.0f)
#define PB_SPR(x0)                                                                      \
    p = func_00105980(4, 0);                                                            \
    p[3] = func_00107040(D_004E3078[0], 0x3F57);                                        \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);                      \
    p[5] = SCE_GS_SET_UV(0x908, 0x788);                                                 \
    p[7] = SCE_GS_SET_UV(0xA78, 0x8F8);                                                 \
    p[6] = SCE_GS_SET_XYZ(PB_X(x0), PB_Y(PB_SY(y - 5)), 0xFFFE - z);                    \
    p[8] = SCE_GS_SET_XYZ(PB_X((x0) + 0x18), PB_Y(PB_SY(y + 0x13)), 0xFFFE - z);        \
    func_00105A20(p, k);
void func_002D0970(int x, int y, int z, int k, u8 a, PbTeam *t)
{
    PbI3 col = *(PbI3 *)D_0036D220;
    u64 *p;
    int x1;
    int x0;
    PbFont *f = &D_00361E70;
    int xa;
    int xb;

    if (t->f460 == 1) {
        PB_NAME(0, x - PB_NW(0) / 2);
    } else if (t->f460 == 2) {
        PB_SPR(x - 0xC);
        func_001B0D90(D_004E2FBE[t->f461[0]], x - 0x14, y, z, k, col.v[t->f461[0]], 5, 0x80, 16.0f, 16.0f);
        PB_NAME(1, x + 0x14);
    } else if (t->f460 == 3) {
        x0 = x - (PB_NW(0) + 0x50 + PB_NW(1) + PB_NW(2)) / 2;
        xa = x0 + PB_NW(0) + 8;
        x1 = xa + 0x20;
        xb = x1 + PB_NW(1) + 8;
        PB_SPR(xa);
        PB_SPR(xb);
        PB_NAME(0, x0);
        PB_NAME(1, x1);
        PB_NAME(2, xb + 0x20);
    }
}
