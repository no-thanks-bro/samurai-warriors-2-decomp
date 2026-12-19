/* tu_00217F50: written from scratch in staging (batch 270). The file map's row
   0x217F50-0x218550 (2 functions; .data row 0x369490-0x3697E0, the three tables below).
   A VU1 pass of the stage (the same packet shapes as tu_00208EC0.c / tu_00204B00.c): its
   set-up func_00217F50 fills the two double-buffered pass headers D_0058D690 (0xE0 each:
   DMA words + seven floats of the stage's row k = D_0039C644 of D_00369750), the GS packet
   D_0058D850 (GIF tag, ALPHA_1, TEX0_1 from D_003689F0[0]) and seven 0x70-byte strip records
   D_0058D880 (GIF tag + two PACKED vertices: ST, RGBA from row k of D_00369490, XYZ from
   +-x, +-x / 2 of row k of D_003696C0); func_002181C0 (asm: its matrix loop is hand-written
   VU0 code with `addi`) sends them per frame when the camera sees the point.
   Both are called from effect.c; boundary: docs/notes/batch270.md, "Unit boundary". */
#include "common.h"
#include "types.h"          /* QVec */
#include "StgAmbient.h"     /* D_0039C644 (the stage variant) */

/* ---- types ---- */

/* a pass header (one per frame buffer), 0xE0 */
typedef struct {
    u32 w[4];           /* 0x00 DMA / VIF words */
    u8 pad10[0xB4];
    f32 fC4[7];         /* 0xC4 the stage's seven pass values */
} T217FPass;

typedef struct { u32 w[4]; } T217FW4;

/* a strip record: GIF tag (PACKED ST / RGBA / XYZ2, two loops) and two vertices, 0x70 */
typedef struct {
    u64 tag;            /* 0x00 */
    u64 regs;           /* 0x08 */
    f32 st0[4];         /* 0x10 */
    u32 col0[4];        /* 0x20 */
    u32 xyz0[4];        /* 0x30 */
    f32 st1[4];         /* 0x40 */
    u32 col1[4];        /* 0x50 */
    u32 xyz1[4];        /* 0x60 */
} T217FRec;

typedef struct {
    u32 w[4];           /* 0x00 DMA / VIF words */
    T217FRec r[7];      /* 0x10 */
} T217FStrip;

/* ---- data ---- */
extern T217FPass D_0058D690[2];     /* .bss */
extern u64 D_0058D850[2];           /* .bss GIF tag */
extern u64 D_0058D860[2];           /* .bss ALPHA_1 */
extern u64 D_0058D870[2];           /* .bss TEX0_1 */
extern T217FStrip D_0058D880;       /* .bss */
extern u64 D_003689F0[];            /* .data TEX0 per texture id (effect.c) */
extern T217FW4 D_00369490[5][7];    /* .data strip colours per stage row */
extern f32 D_003696C0[5][7];        /* .data strip half widths per stage row */
extern f32 D_00369750[5][7];        /* .data pass values per stage row */

/* ---- this unit's functions ---- */
void func_00217F50(void);
void func_002181C0(void);

/* func_00217F50: asm -- PARKED best 15.0% (schedule; base-register packet stores), staging/nonmatching/tu_00217F50/func_00217F50.c */

/* func_002181C0: asm */
