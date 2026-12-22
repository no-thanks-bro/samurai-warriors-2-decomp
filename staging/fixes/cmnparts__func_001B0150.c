/* Draws the glyph id at pos in a packet of its own, queued at depth k; returns its advance.
   func_001B0150 (cmnparts, 0x1B0150, 0x100) -- MATCH, batch 322 Part C (was parked at 96.8%,
   batches 303 / 316).
   NEEDS ONE EDIT OF THE UNIT FIRST (the two scales of the static func_001AF990 go between alpha and
   f, in its prototype, its definition and func_001AFF60's two calls; the unit stays clean) - in
   src/cmnparts.c, from the repo root:
     sed -i 's|int col, f32 sx, f32 sy, int alpha, int f)|int col, int alpha, f32 sx, f32 sy, int f)|; s|col, sx, sy, alpha, f)|col, alpha, sx, sy, f)|' src/cmnparts.c
   Then: tools/dk.sh python3 tools/check_fixes.py staging/fixes/cmnparts__func_001B0150.c
   Before that edit the arguments are in the wrong places. That is also the place of the scales in
   func_001AFF60's own parameter list. include/cmnparts.h stays as it is. */
//@ func_001B0150 0x1b0150
//== fix
f32 func_001B0150(int id, void *pos, int k, int col, int alpha, int f, f32 sx, f32 sy) {
    u64 *p;
    f32 r;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    r = func_001AF990(p, id, pos, col, alpha, sx, sy, f);
    func_00105A20(p, k);
    return r;
}
