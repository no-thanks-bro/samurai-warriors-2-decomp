/* func_002D7320 (0x2D7320, 0x5A0, VU0) -- PARKED, batch 80 (VU0 pilot), 11 runs: a --variants file
   for the real unit. WAITS FOR func_002D2CF0 (0x2D2CF0, 0xB60, this unit, asm): with that function
   as a STATIC C function above this one, version `static_callee` MATCHES; with it asm, the best is
   `asm_callee` 98.6% (7 bad, orig 357 / comp 357).
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/nonmatching/ScenePreBattle/func_002D7320.c --short
   Results (batch 80; unit copy scratch_vu0/b80/ScenePreBattle.c = src/ScenePreBattle.c @ 5e3fc8f):
     asm_callee     diff  7 bad  comp 357  98.6%   (func_002D2CF0 INCLUDE_ASM, as now)
     static_callee  diff 15 bad  comp 359  96.1%   (same unit)
     static_callee  MATCH 0 bad  comp 357  100.0%  (scratch_vu0/b80/ScenePreBattle_stub.c: the INCLUDE_ASM
                    of func_002D2CF0 replaced by a STATIC leaf stub that never writes a1, its prototype
                    made static too; a GLOBAL stub gives 96.1% again)
   Residual (C around, not VU0): the original keeps `&q` in a1 across `jal func_002D2CF0` and passes
   it on to func_001914B0 without setting a1 again (the then-arm sets a1 for the join). The real
   0x2D2CF0 is a leaf that only reads a1 (it stores the two floats through it), and MWCC uses that
   only for a static callee defined above: a pointer variable `pp = q;` assigned in BOTH arms is then
   kept in a1. Every caller of func_002D2CF0 is in this unit (0x2D3850, 0x2D48F0, 0x2D7320, 0x2D78C0,
   0x2D7E80), so `static` is right; the parked 0x2D3850 / 0x2D48F0 / 0x2D7E80 may wait for it too.
   The VU0 blocks (vu0CopyVector, vu0ApplyMatrix, vu0ScaleVector: the body of func_002CEE80 inlined)
   are byte-exact from the second run. Other spellings that matter (all in both versions):
   - the projection written out at depth 1 (macro PB_PROJ): as a `static inline` helper, MWCC
     inlined vu0CopyVector into it but CALLED vu0ApplyMatrix / vu0ScaleVector (`jal`) - nested
     inlines in a function this large are not expanded (the same for an inline calling pb_inrect);
   - `if (d || rec.b2) return;` (one statement: the b2 test then branches over a `b epilogue`, the
     original's `beqz; nop; b; ld ra`; two separate ifs give `bnez a0, epilogue`);
   - declaration order buf, t, o (stack o 0xC0, t 0xD0, buf 0xE0), q before p (q 0x170, p 0x168);
   - `(int)` before the u8 cell bytes (the original converts them as int, no unsigned path);
   - the f4318 word through `((GameState *)&D_004DEAB0)->f4318[...]` (offset kept in the load), the
     else arm through D_004E2DC8; D_0038EBC0 / 4 as incomplete arrays (lui, not gp).
   Needs (local here, for the unit at promotion): PbUCell (PbUnit 0x46 / 0x47: add them to PbUnit),
   PbRec290 (D_0058DBA0 as 0x290-byte records, bit 2 of 0x283), D_0038EBA0 / D_0038EBC0 / D_0038EBC4
   (.rodata of this unit, kept extern). func_002D2CF0's second parameter is really a float pair
   (`f32 *`; the unit declares `int *t` from 0x2D48F0's use) - the cast stays until it is C.
   Sibling: func_002D78C0 (same file layout, same residual, same fix). */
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
//@ func_002D7320 0x2d7320
//== static_callee
void func_002D7320(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d)
{
    char buf[0x80];
    QVec t;
    QVec o;
    f32 q[2];
    f32 p[2];
    u8 col;
    int i;
    if (s->n1B8 <= 0) {
        return;
    }
    for (i = 0; i < s->n1B8; i++) {
        if (s->f180[i] == NULL) {
            break;
        }
        func_0030E9A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, f);
        if (func_002D7150(buf, s->f180[i], &col)) {
            PB_COL(col)
            PB_CELL(16.0f, 16.0f)
            func_00146630(buf, x + 0x10, y + 3 + i * 0x18, f, NULL);
            PB_CELL(16.0f, 16.0f)
            PB_COL(5)
        } else {
            func_001B0250(s->f180[i]->info->f0, s->f180[i]->info->f2, x + 0x10, y + 3 + i * 0x18, 0, f,
                          col, 0x80, 16.0f, 16.0f);
        }
    }
    if (d || ((PbRec290 *)D_0058DBA0)[W.f328].b2) {
        return;
    }
    for (i = 0; i < s->n1B8; i++) {
        PbUnit *u = s->f180[i];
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
        u = s->f180[i];
        if (!(u->flags & 0x400000) && (UBaseRec *)u->info - D_004C7850[0] != 0x215 && (u->flags & 0x40000)) {
            continue;
        }
        if ((u->flags & 0x400000) || pb_live(u->flags)) {
            func_002D5580(x + 8, y + 0x13 + i * 0x18, 0xB0, &o, f, u->f79, 1, 1);
        }
    }
}
//== asm_callee
void func_002D7320(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d)
{
    char buf[0x80];
    QVec t;
    QVec o;
    f32 q[2];
    f32 p[2];
    u8 col;
    int i;
    if (s->n1B8 <= 0) {
        return;
    }
    for (i = 0; i < s->n1B8; i++) {
        if (s->f180[i] == NULL) {
            break;
        }
        func_0030E9A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, f);
        if (func_002D7150(buf, s->f180[i], &col)) {
            PB_COL(col)
            PB_CELL(16.0f, 16.0f)
            func_00146630(buf, x + 0x10, y + 3 + i * 0x18, f, NULL);
            PB_CELL(16.0f, 16.0f)
            PB_COL(5)
        } else {
            func_001B0250(s->f180[i]->info->f0, s->f180[i]->info->f2, x + 0x10, y + 3 + i * 0x18, 0, f,
                          col, 0x80, 16.0f, 16.0f);
        }
    }
    if (d || ((PbRec290 *)D_0058DBA0)[W.f328].b2) {
        return;
    }
    for (i = 0; i < s->n1B8; i++) {
        PbUnit *u = s->f180[i];
        p[0] = 1000.0f * (int)((PbUCell *)u)->f46 + 500.0f;
        p[1] = 1000.0f * (int)((PbUCell *)u)->f47 + 500.0f;
        if (pb_inrect(p) && D_004E2FC3[0]) {
            q[0] = D_0038EBC0[0];
            q[1] = D_0038EBC4[0];
        } else {
            func_002D2CF0(u, (int *)q);
        }
        PB_PROJ(o, t, q);
        u = s->f180[i];
        if (!(u->flags & 0x400000) && (UBaseRec *)u->info - D_004C7850[0] != 0x215 && (u->flags & 0x40000)) {
            continue;
        }
        if ((u->flags & 0x400000) || pb_live(u->flags)) {
            func_002D5580(x + 8, y + 0x13 + i * 0x18, 0xB0, &o, f, u->f79, 1, 1);
        }
    }
}
