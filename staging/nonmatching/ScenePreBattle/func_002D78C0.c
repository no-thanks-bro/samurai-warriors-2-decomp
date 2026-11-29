/* func_002D78C0 (0x2D78C0, 0x5C0, VU0) -- PARKED, batch 80 (VU0 pilot), 2 runs: a --variants file
   for the real unit. The sibling of func_002D7320 (see its file for every spelling point): the same
   body for the second list of the side record (n1B9 / f198), the name drawn by func_00146F10 (boxed,
   0x80 x 0x10) instead of func_00146630, the marker drawn only when the unit's second flag word
   (PbUnit + 0x84) has no 0x8000, at x - 0x18 with argument 6 = 0. Stamped from 0x2D7320's best form.
   WAITS FOR func_002D2CF0 as a STATIC C function above (the same residual: &q kept in a1 across
   `jal func_002D2CF0`).
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/nonmatching/ScenePreBattle/func_002D78C0.c --short
   Results (batch 80): against src/ScenePreBattle.c @ 5e3fc8f as it is, asm_callee 98.6% (7 bad,
   orig 365 / comp 365, the same 7 instructions as 0x2D7320) and static_callee 95.6% (17 bad, comp
   367); static_callee MATCH 0 bad comp 365 against
   scratch_vu0/b80/ScenePreBattle_stub.c (static leaf stub of func_002D2CF0). Needs PbUF84 (PbUnit
   + 0x84: add the member to PbUnit at promotion) besides 0x2D7320's helpers. */
/* PbUnit seen by the list drawers: the grid cell bytes at 0x46 / 0x47 */
typedef struct {
    u8 pad0[0x46];
    u8 f46;         /* 0x46 cell x */
    u8 f47;         /* 0x47 cell y */
} PbUCell;
/* D_0058DBA0 as 0x290-byte records (W.f328 = the index), bit 2 of byte 0x283 */
typedef struct {
    u8 pad0[0x283];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 rest : 5;
    u8 pad284[0x290 - 0x284];
} PbRec290;
typedef struct { u8 pad0[0x84]; u32 f84; } PbUF84;   /* PbUnit + 0x84: a second flag word */
extern int D_0038EBA0[2][4];    /* .rodata: two screen rectangles x0, y0, x1, y1 */
extern f32 D_0038EBC0[];        /* .rodata */
extern f32 D_0038EBC4[];
/* the stage word (types.h stg_cur with the f4318 member kept in the load) */
static inline int pb_stage(void)
{
    if (D_004E2DC0[0] == 2) {
        return ((GameState *)&D_004DEAB0)->f4318[D_004E2FA8[0] % 5];
    }
    return D_004E2DC8[0];
}
/* cell point p inside one of the two rectangles (stages 3 / 4 only) */
static inline int pb_inrect(f32 *p)
{
    int k;
    if (pb_stage() == 3 || pb_stage() == 4) {
        for (k = 0; k < 2; k++) {
            if (p[0] > D_0038EBA0[k][0] && p[0] < D_0038EBA0[k][2] &&
                p[1] > D_0038EBA0[k][1] && p[1] < D_0038EBA0[k][3]) {
                return 1;
            }
        }
    }
    return 0;
}
static inline int pb_live(u32 fl)
{
    return (fl & 1) && !(fl & 0xC40002);
}
/* func_002CEE80's body at depth 1 (its result unused: the second fabs stays, its compare goes) */
#define PB_PROJ(out, t, pos)                                                            \
    func_001914B0(&t, pos);                                                             \
    vu0CopyVector(&out, &t);                                                            \
    vu0ApplyMatrix(&out, (u8 *)D_0039C4C0 + 0x100, &out);                               \
    vu0ScaleVector(&out, &out, 1.0f / out.w);                                           \
    if (256.0f < fabsf_ee(out.x - 2048.0f) || 112.0f < fabsf_ee(out.y - 2048.0f)) {     \
    }
//@ func_002D78C0 0x2d78c0
//== static_callee
void func_002D78C0(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d)
{
    char buf[0x80];
    QVec t;
    QVec o;
    f32 q[2];
    f32 p[2];
    u8 col;
    int i;
    if (s->n1B9 <= 0) {
        return;
    }
    for (i = 0; i < s->n1B9; i++) {
        if (s->f198[i] == NULL) {
            break;
        }
        func_0030E9A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, f);
        if (func_002D7150(buf, s->f198[i], &col)) {
            PB_COL(col)
            PB_CELL(16.0f, 16.0f)
            func_00146F10(buf, x + 0x10, y + 3 + i * 0x18, 0x80, 0x10, f, 0);
            PB_CELL(16.0f, 16.0f)
            PB_COL(5)
        } else {
            func_001B0250(s->f198[i]->info->f0, s->f198[i]->info->f2, x + 0x10, y + 3 + i * 0x18, 0, f,
                          col, 0x80, 16.0f, 16.0f);
        }
    }
    if (d || ((PbRec290 *)D_0058DBA0)[W.f328].b2) {
        return;
    }
    for (i = 0; i < s->n1B9; i++) {
        PbUnit *u = s->f198[i];
        f32 *pp;
        p[0] = 1000.0f * (int)((PbUCell *)u)->f46 + 500.0f;
        p[1] = 1000.0f * (int)((PbUCell *)u)->f47 + 500.0f;
        if (pb_inrect(p) && D_004E2FC3[0]) {
            q[0] = D_0038EBC0[0];
            q[1] = D_0038EBC4[0];
            pp = q;
        } else {
            pp = q;
            func_002D2CF0(u, (int *)pp);
        }
        PB_PROJ(o, t, pp);
        u = s->f198[i];
        if (!(u->flags & 0x400000) && (UBaseRec *)u->info - D_004C7850[0] != 0x215 && (u->flags & 0x40000)) {
            continue;
        }
        if (((u->flags & 0x400000) || pb_live(u->flags)) && !(((PbUF84 *)u)->f84 & 0x8000)) {
            func_002D5580(x - 0x18, y + 0x13 + i * 0x18, 0xB0, &o, f, u->f79, 0, 1);
        }
    }
}
//== asm_callee
void func_002D78C0(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d)
{
    char buf[0x80];
    QVec t;
    QVec o;
    f32 q[2];
    f32 p[2];
    u8 col;
    int i;
    if (s->n1B9 <= 0) {
        return;
    }
    for (i = 0; i < s->n1B9; i++) {
        if (s->f198[i] == NULL) {
            break;
        }
        func_0030E9A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, f);
        if (func_002D7150(buf, s->f198[i], &col)) {
            PB_COL(col)
            PB_CELL(16.0f, 16.0f)
            func_00146F10(buf, x + 0x10, y + 3 + i * 0x18, 0x80, 0x10, f, 0);
            PB_CELL(16.0f, 16.0f)
            PB_COL(5)
        } else {
            func_001B0250(s->f198[i]->info->f0, s->f198[i]->info->f2, x + 0x10, y + 3 + i * 0x18, 0, f,
                          col, 0x80, 16.0f, 16.0f);
        }
    }
    if (d || ((PbRec290 *)D_0058DBA0)[W.f328].b2) {
        return;
    }
    for (i = 0; i < s->n1B9; i++) {
        PbUnit *u = s->f198[i];
        p[0] = 1000.0f * (int)((PbUCell *)u)->f46 + 500.0f;
        p[1] = 1000.0f * (int)((PbUCell *)u)->f47 + 500.0f;
        if (pb_inrect(p) && D_004E2FC3[0]) {
            q[0] = D_0038EBC0[0];
            q[1] = D_0038EBC4[0];
        } else {
            func_002D2CF0(u, (int *)q);
        }
        PB_PROJ(o, t, q);
        u = s->f198[i];
        if (!(u->flags & 0x400000) && (UBaseRec *)u->info - D_004C7850[0] != 0x215 && (u->flags & 0x40000)) {
            continue;
        }
        if (((u->flags & 0x400000) || pb_live(u->flags)) && !(((PbUF84 *)u)->f84 & 0x8000)) {
            func_002D5580(x - 0x18, y + 0x13 + i * 0x18, 0xB0, &o, f, u->f79, 0, 1);
        }
    }
}
