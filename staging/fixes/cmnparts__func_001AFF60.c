/* Writes the glyphs b and, when it differs, a into the packet p, moving pos[0] on; returns their
   number, the advance goes to *out.
   func_001AFF60 (cmnparts, 0x1AFF60, 0x1F0, FPU) -- MATCH (batch 316 Part G): needs
   func_001AF990 static C above it (staging/fixes/cmnparts__func_001AF990.c), scales after col.
   Edits outside the function come first, in the prototypes near the top of src/cmnparts.c:
       static f32 func_001AF990(u64 *p, int id, QVec *pos, int col, f32 sx, f32 sy, int alpha, int f);
       int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, u32 *out, f32 sx, f32 sy);
   (the second one is for cmnparts__func_001B04F0.c).
   Check: tools/dk.sh python3 tools/check_fixes.py --unit-file <copy with those edits>
          staging/fixes/cmnparts__func_001AF990.c staging/fixes/cmnparts__func_001AFF60.c
          staging/fixes/cmnparts__func_001B04F0.c */
//@ func_001AFF60 0x1aff60
//== fix
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out) {
    f32 x0 = pos[0];
    f32 r = func_001AF990(p, b, (QVec *)pos, col, sx, sy, alpha, f);
    if (f != 0) {
        pos[0] += r + (int)(8.0f * sx / 20.0f);
    } else {
        pos[0] += (int)(8.0f * sx / 20.0f) + 0.8f * r;
    }
    if (a != b) {
        pos[0] += func_001AF990(p + 10, func_0019CDF0(a), (QVec *)pos, col, sx, sy, alpha, f);
    }
    if (out != NULL) {
        *out = pos[0] - x0;
    }
    return a != b ? 2 : 1;
}
