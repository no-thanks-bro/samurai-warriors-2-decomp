/* Draws image i / j of the unit's parts pack at a point with a colour and two scales.
   func_002B05B0 (SceneStageSel, 0x2B05B0) -- MATCH, batch 320 Part B: already C in the unit; only its
   parameters change places, the floats before c / b as in func_002B0550: the same code here, and its
   one caller func_002B2F90 sets f12 / f13 before t1 = b. Goes in together with that fix file.
   Edits outside the function: none. */
//@ func_002B05B0 0x2b05b0
//== fix
static void func_002B05B0(int i, int j, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1710(W.buf, i, j, pos, col, b, c, sx, sy);
}
