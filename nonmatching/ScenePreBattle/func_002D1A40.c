/* func_002D1A40 (0x4B0) -- PARKED (batch 62), best 33.9%: 278 bad, orig 298 / comp 295.
   Re-run (batch 63, promoted: against the INCLUDE_ASM line of src/ScenePreBattle.c; score
   re-measured there, unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants nonmatching/ScenePreBattle/func_002D1A40.c --short
   (needs src/ScenePreBattle.c's PbTile type, D_0036D230 and the pb_tile inline below).

   The structure is right: the first loop (12 x ALPHA packet + texture packet into pk[i], the
   slot stored and re-read around the second func_00107040), the third loop (func_00105AE0) and
   the second loop's skeleton (record pointer / &pk[i] / i IVs t6 / t5 / t4, the hoisted
   RGBAQ word t3, 0x88888889 t2, 0xFFFE << 32 t1, the SPR lui t7, the `bnez flip` to a
   duplicated mirrored block) all come out like the original. What differs is the schedule
   inside the two tile blocks: the original loads the record fields in the order vh, v, uw, y,
   u, h, w, x (flip block: y, vh, uw, u, v, h, w, x), computes the y * 640 product early and runs
   out of t-registers (s0 / s1 / s2 used as temporaries, frame 0x70 with s2 saved); ours loads
   uw, u, v, vh, h, y, w, x with no s2 (frame 0x60). The flipped block draws from x + w with width
   -w (`subu (x + w), w` for the second x) - a call of the same inline with (x + w, -w).
   Tried (4 runs): the inline (best), a macro, block-local copies in the original load order, the
   UV corners precomputed in the caller, an inline taking the record, inline bodies that modify
   or take the address of their parameters, indexed D_0036D230[i] instead of the pointer. Next
   idea: write the two blocks out in full with different expression shapes, or study how MWCC
   orders an inline's argument evaluation (batch 54 saw "value arguments loaded last to first"). */
static inline void pb_tile(u64 *p, int x, int y, int w, int h, int u, int v, int uw, int vh)
{
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((uw - 1 + u) << 4 | 8, (vh - 1 + v) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(y)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(PB_X(w + x), PB_Y(PB_SY(h + y)), 0xFFFE);
}
//@ func_002D1A40 0x2d1a40
//== best
void func_002D1A40(void)
{
    u64 *pk[12];
    int i;
    for (i = 0; i < 12; i++) {
        u64 *p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
        p[3] = 0x43;                        /* ALPHA_2 */
        func_00105490(p);
        pk[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F55), 0);
        pk[i][3] = func_00107040(D_004E3078[0], 0x3F55);
    }
    for (i = 0; i < 12; i++) {
        PbTile *t = &D_0036D230[i];
        if (t->flip == 0) {
            pb_tile(pk[i], t->x, t->y, t->w, t->h, t->u, t->v + 0x48, t->uw, t->vh);
        } else {
            pb_tile(pk[i], t->x + t->w, t->y, -t->w, t->h, t->u, t->v + 0x48, t->uw, t->vh);
        }
    }
    for (i = 0; i < 12; i++) {
        func_00105AE0(pk[i]);
    }
}
