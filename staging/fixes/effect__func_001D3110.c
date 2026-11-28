/* FIX (batch 68 study, docs/notes/batch68.md): func_001D3110 (0x1D3110, 0xD0) MATCHES.
   Replaces the parked nonmatching/effect/func_001D3110.c (41.2%).
   Checked against src/effect.c (its INCLUDE_ASM line, unit unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001D3110.c
       ->  extern_tmpl  MATCH    0 bad  comp 51  100.0%
   What made it match: the local vector is the 3-member union FxVU (f32[4] first, then two
   4-float structs), copied from its .data template declared as an extern of that union:
   one copy per member = lq/sq + two lwc1/swc1 copies into the same slot (guide section 6
   "template double copy"). The packet tail is the post-increment form of the matched
   sibling func_001D2FD0 (`q = (Vec *)p; vu0CopyVector(q++, &v); p = (u32 *)q;`).
   An initialiser `FxVU v = {{1792.0f, 1936.0f, 0.0f, 1.0f}};` gives the same code but puts
   the template into the C object's .data - use the extern.
   To apply: the typedefs + extern go above the function (once per unit: the
   func_001D3230 fix uses the same two typedefs). D_00368D70 is used only here. */
//@ func_001D3110 0x1d3110
typedef struct { f32 x, y, z, w; } FxV4u;
typedef union { f32 a[4]; Vec q; FxV4u s; } FxVU;   /* 16-aligned through Vec */
extern FxVU D_00368D70;     /* .data template {1792, 1936, 0, 1} */
//== extern_tmpl
u32 *func_001D3110(u32 *p) {
    FxVU v = D_00368D70;
    Vec *q;
    p = pk_w2(p, 0x50000000, (u32)D_0035BFD0);
    p = pk_w2(p, 0x11000000, 0);
    p = pk_w2(p, 0x10000001, 0);
    p = pk_w2(p, 0x11000000, 0x6C010000);
    q = (Vec *)p;
    vu0CopyVector(q++, &v);
    p = (u32 *)q;
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}
