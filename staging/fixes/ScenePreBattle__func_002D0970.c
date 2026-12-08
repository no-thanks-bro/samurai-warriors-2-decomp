/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_002D0970 (0x2d0970, ScenePreBattle) -- NOT A MATCH. Parked attempt: nonmatching/ScenePreBattle/func_002D0970.c (variants form, best `best`), plain 89.1% (74 bad).
   opt_dead_assignments off alone 95.5% (40 bad), with opt_pulloutconstants off on top 98.2% (14 bad); a third pragma (56 tried) changes nothing. opt_rebuildconditionals off alone 92.2%. Left (14 bad): the original keeps the byte at 0x461(s2) in a2 from its first load on; ours reloads it into v1 before the second use (CSE / register choice).
   Versions: `fix` = #pragma opt_dead_assignments off + #pragma opt_pulloutconstants off; `dead` = #pragma opt_dead_assignments off; `rebuildcond` = #pragma opt_rebuildconditionals off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002D0970.c
     -> fix         diff    14 bad  comp 669   98.2%
     -> dead        diff    40 bad  comp 669   95.5%  inconsistent: D_004E2FBE
     -> rebuildcond diff    53 bad  comp 668   92.2%
     -> plain       diff    74 bad  comp 668   89.1%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_002D0970 0x2d0970
typedef struct { int v[3]; } PbI3;
extern int D_0036D220[];        /* .data template: the name colours of the three kinds */
typedef struct { u8 pad0[0x18]; u8 *width; } PbFont;
extern PbFont D_00361E70;       /* cmnparts.c CpFont (its 0x18 = D_00361E88, the glyph widths) */
extern u8 D_004E2FBE[];         /* .bss: the name id of each kind */
//== fix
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

//== dead
#pragma push
#pragma opt_dead_assignments off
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

//== rebuildcond
#pragma push
#pragma opt_rebuildconditionals off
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

//== plain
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
