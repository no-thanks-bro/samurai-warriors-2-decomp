/* FIX (batch 68 study, docs/notes/batch68.md): func_001D3230 (0x1D3230, 0xD0) MATCHES.
   Never attempted before (the parked func_001D3110's note named it as the same family).
   Checked against src/effect.c (its INCLUDE_ASM line, unit unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001D3230.c
       ->  extern_tmpl  MATCH    0 bad  comp 51  100.0%
   Same code as func_001D3110 with the template D_00368D80 and the microcode block
   D_0035CD00 (both used only here). To apply together with the func_001D3110 fix: keep ONE
   copy of the FxV4u / FxVU typedefs (above the first of the two functions); declare
   D_0035CD00 next to the unit's `extern u8 D_0035BFD0[];`. */
//@ func_001D3230 0x1d3230
typedef struct { f32 x, y, z, w; } FxV4u;
typedef union { f32 a[4]; Vec q; FxV4u s; } FxVU;   /* 16-aligned through Vec */
extern FxVU D_00368D80;     /* .data template {1792, 1936, 0, 1} */
extern u8 D_0035CD00[];     /* vu1 microcode block sent by the DMA call tag */
//== extern_tmpl
u32 *func_001D3230(u32 *p) {
    FxVU v = D_00368D80;
    Vec *q;
    p = pk_w2(p, 0x50000000, (u32)D_0035CD00);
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
