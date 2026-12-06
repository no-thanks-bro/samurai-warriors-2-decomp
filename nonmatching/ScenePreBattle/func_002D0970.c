/* func_002D0970 (0x2D0970, 0xA70) -- PARKED, batch 101: best 89.1% (74 bad, comp 668 vs orig 668).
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
   Ideas left: the font pointer as a later web of a reused pointer variable (rule (4) of the
   guide's "Register numbering" block); t->f460 read into a variable that is reused later. */
//@ func_002D0970 0x2d0970
typedef struct { int v[3]; } PbI3;
extern int D_0036D220[];        /* .data template: the name colours of the three kinds */
typedef struct { u8 pad0[0x18]; u8 *width; } PbFont;
extern PbFont D_00361E70;       /* cmnparts.c CpFont (its 0x18 = D_00361E88, the glyph widths) */
extern u8 D_004E2FBE[];         /* .bss: the name id of each kind */
//== best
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
