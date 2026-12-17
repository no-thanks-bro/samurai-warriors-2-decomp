/* tu_0031D9C0: written from scratch as a staging file (batch 246). The file map's row
   tu_0031D9C0 (0x31D9C0-0x31DD00, 2 functions), between tu_0030BFF0.c and BriefingCmnParts.c.

   One icon of the common texture-pack image 0x3F6D (the pack handle D_004E3078, as
   tu_0030BFF0.c's windows 0x3F5A .. 0x3F77) as a GS sprite: func_0031DC50 (called by nine
   units, tu_0030BFF0 among them) builds the packet around func_0031D9C0, which fills the
   texture, RGBAQ, UV and XYZ words from the icon table D_00398940 (36 records of 16 bytes:
   u, v, w, h in texels). y is scaled 640/480 * 448/512 and divided by the SPR 0x154 word
   (the twins: tu_0030BFF0.c's T315_SY / T315_PY sprites). Boundary: docs/notes/batch246.md
   ("Unit boundary: tu_0031D9C0") - it may be the end of tu_0030BFF0.c.

   Data used:
     .rodata 0x398940-0x398B80  the icon table D_00398940 - extern (the unit's only .rodata;
                                no range needed)
     .bss    D_004E3078         the texture pack handle (types.h) - extern */

#include "common.h"
#include "macros.h"         /* SCE_GS_SET_RGBAQ / UV / XYZ, SPR */

/* an icon of the image: texel rectangle (u, v) - (u + w, v + h) */
typedef struct {
    int u;              /* 0x0 */
    int v;              /* 0x4 */
    int w;              /* 0x8 */
    int h;              /* 0xC */
} T31DIcon; /* 0x10 */

/* GS sprite coordinates (tu_0030BFF0.c's T315_PX / PY / SY) */
#define T31D_PX(v) ((v) * 16 + 0x7000)
#define T31D_PY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T31D_SY(y) ((y) * 640 / 480 * 448 / 512)

extern const T31DIcon D_00398940[];  /* .rodata 0x398940-0x398B80, 36 icons */
extern u64 D_004E3078[];        /* .bss the texture pack handle (types.h) */

u64 func_00107040(u64 h, int id);           /* texture of a pack by id (types.h) */
u64 *func_00105980(u64 tex, int a);         /* GS packet for a texture handle (types.h) */
void func_00105A20(u64 *p, int a);          /* (types.h) */
void func_0031D9C0(u64 *p, int i, int x, int y, int z, int a);   /* asm (parked): the sprite words */

/* func_0031D9C0: asm -- PARKED (staging/nonmatching/tu_0031D9C0/func_0031D9C0.c, best 84.7%) */

//@ func_0031DC50 0x31DC50
void func_0031DC50(int i, int x, int y, int z, int k, int a) {
    u64 *p = func_00105980(func_00107040(D_004E3078[0], 0x3F6D), 0);
    func_0031D9C0(p, i, x, y, z, a);
    func_00105A20(p, k);
}
