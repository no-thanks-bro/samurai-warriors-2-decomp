/* func_002D48F0 (0x3F0) -- PARKED ON SIGHT (batch 62), first draft 49.0% (49.8% since batch 81: `PbPt t`; 131 bad, orig 249 /
   comp 153). The guide's unsolved class (decomp_guide.md section 7, "a local vector initialised
   from its .data template with BOTH an element-wise lwc1/swc1 copy and an lq/sq block copy";
   backlog study candidate "the .data template double copy"): the 4 x 4 template D_0036D450 is
   copied to sp+0x50 three times - 4 x lq/sq (plus a second `sq` of row 0), then lwc1/swc1 of rows
   1-3, then lwc1/swc1 of all 16 floats - before func_00205D80. Our struct copy gives only lq/sq.
   The rest of the draft is believed right (two copy loops of the template with row 3 = the
   side's QVec positions at PbSide + 0x00 / + 0xC0, two marker loops over f180 / f198 with
   func_002D2CF0 / func_00205BD0(k, &m[i]); the frame is 0x3A0: m at 0x50, b[6] at 0x90,
   a[6] at 0x210, t at 0x398). Retry only after the template-copy study.
   Re-run (batch 63, promoted: against the INCLUDE_ASM line of src/ScenePreBattle.c; score
   re-measured there, unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants nonmatching/ScenePreBattle/func_002D48F0.c --short
   (needs src/ScenePreBattle.c's PbMat / PbSide / PbUnit types and the D_0036D450 / func_002D2CF0 /
   func_00205BD0 / func_00205D80 / func_00205DC0 declarations). */
//@ func_002D48F0 0x2d48f0
//== best
void func_002D48F0(int unused, PbSide *s)
{
    PbMat m = *(PbMat *)D_0036D450;
    PbMat b[6];
    PbMat a[6];
    int i;
    PbPt t;          /* func_002D2CF0's target point (was int t before batch 81) */
    func_00205D80();
    for (i = 0; i < s->n1B8; i++) {
        a[i] = m;
        a[i].v[3] = ((PbMat *)s)->v[i];
    }
    for (i = 0; i < s->n1B9; i++) {
        b[i] = m;
        b[i].v[3] = ((PbMat *)s)->v[12 + i];
    }
    for (i = 0; i < s->n1B8; i++) {
        if (func_002D2CF0(s->f180[i], &t) == 0) {
            if (s->f180[i]->flags & 0x400000) {
                func_00205BD0(8, &a[i]);
            } else if (s->f180[i]->flags & 0x200) {
                func_00205BD0(0, &a[i]);
            } else {
                func_00205BD0(3, &a[i]);
            }
        }
    }
    for (i = 0; i < s->n1B9; i++) {
        if (func_002D2CF0(s->f198[i], &t) == 0) {
            PbUnit *u = s->f198[i];
            if (u->flags & 0x400000) {
                func_00205BD0(u->f79 + 8, &b[i]);
            } else if (u->flags & 0x200) {
                func_00205BD0(u->f79, &b[i]);
            } else {
                func_00205BD0(u->f79 + 3, &b[i]);
            }
        }
    }
    func_00205DC0();
}
