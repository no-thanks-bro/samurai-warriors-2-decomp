/* tu_00181470: written from scratch as a staging file (batch 260). The file map's row
   tu_00181470 (0x181470-0x181970, 2 functions) with its .sbss row 0x39C4E0-0x39C4EC
   (D_0039C4E0, extern here). Boundary: docs/notes/batch260.md, "Unit boundary: tu_00181470"
   (perhaps one file with the next row, tu_00181970: the same battle entries).

   The battle entries' per-frame pass (func_001818A0, called by tu_001BF8E0.c's
   func_001C32E0): a player's entry (0x60000: the two players, 0xC: the two escorts) gets its
   mini-map marker (func_00181470), an escort counts its life block down, every other entry
   is stepped (func_0020D2C0, tu_0020A1F0.c). func_00181470 moves the player's marker quad of
   the player's own map (D_0058DBA0[side], MiniMap.c's MnMap; the second map only in the
   two-player mode, D_004E2F70 bit 1), hidden when it is outside the map's circle; for an
   escort it turns the escort's map on once (func_00219AA0) when its unit is flagged
   0x4000000, and clears the once-flag D_0039C4E0[k] otherwise. */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_004E2F70, D_0058DBA0, func_00191510 */
#include "macros.h"         /* SPR, SCE_GS_SET_XYZ */
#include "MiniMap.h"        /* func_00219AA0 */

/* ---- types ---- */

/* the unit's enum, a boolean */
typedef enum { T181_FALSE, T181_TRUE } T181Bool;

/* a world x / z pair (func_00191510) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T181XZ;

/* a unit slot (types.h Unit88), what this file reads */
typedef struct {
    u8 pad00[0x80];
    u32 flags;          /* 0x80 bit 0x4000000: the escort's map is on */
    u32 f84;            /* 0x84 */
} T181U; /* 0x88 */

/* the life block of a battle entry (+0x80; tu_0020A1F0.c's T20ALife) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 current */
    s16 f4;             /* 0x84 counted down to f2 */
    s16 f6;             /* 0x86 */
    s16 f8;             /* 0x88 */
    u8 padA[0x18 - 0xA];
} T181Life;

/* a battle entry (0xC0; tu_001BF8E0.c's T1BFE), what this file reads */
typedef struct T181E {
    u8 pad00[0xC];
    struct T181E *f0C;  /* 0x0C grab partner */
    T181U *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x80 - 0x18];
    T181Life f80;       /* 0x80 */
    u8 pad98[0xB8 - 0x98];
    u32 fB8;            /* 0xB8 flags: 1 used, 2, 0xC escort (4 of side 0), 0x10, 0x60000 player */
    u32 fBC;            /* 0xBC flags */
} T181E; /* 0xC0 */

/* the GS quad of a marker (MiniMap.c's MnQuad) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T181Quad; /* 0x50 */

/* a map's packet buffer (MiniMap.c's MnBuf), the player marker's quad */
typedef struct {
    u8 pad0000[0x9E10];
    T181Quad f9E10;     /* 0x9E10 */
} T181Buf;

/* the map's flag byte 0x283 (MiniMap.c's MnFlags) */
typedef struct {
    u8 b0 : 1;          /* on */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;          /* hidden */
    u8 b6 : 1;
    u8 b7 : 1;
} T181Fl;

/* a map object D_0058DBA0[2] (MiniMap.c's MnMap, 0x290) */
typedef struct {
    u64 tex;            /* 0x000 */
    T181Buf *buf[2];    /* 0x008 */
    u8 pad010[0x244 - 0x10];
    f32 f244;           /* 0x244 scale */
    u8 pad248[8];
    f32 f250;           /* 0x250 screen x */
    f32 f254;           /* 0x254 screen y */
    u8 pad258[8];
    f32 f260;           /* 0x260 player position */
    f32 f264;           /* 0x264 */
    u8 pad268[0x283 - 0x268];
    T181Fl fl;          /* 0x283 */
    u8 pad284[0x290 - 0x284];
} T181Map; /* 0x290 */
#define T181_MAP    ((T181Map *)D_0058DBA0)

/* ---- other units ---- */

extern T181E D_004F5940[];      /* = D_004E5BE0.e (a second symbol; tu_001BF8E0.c) */
extern int D_0039C4E0[2];       /* .sbss: an escort's map was turned on (per side) */

void func_0020D2C0(T181E *e);           /* tu_0020A1F0.c (T20AE *): an entry's step */

/* ---- this unit ---- */

void func_00181470(T181E *e);

/* func_00181470: NON-MATCHING (89.6%, scheduling only: the marker quad's 1.1666666f built late in the original), best attempt in nonmatching/tu_00181470/func_00181470.c */
INCLUDE_ASM("asm/nonmatchings/tu_00181470", func_00181470);

/* the entries' per-frame pass. The life block through l (kept in a1 for the store, the
   tu_0020A1F0.c form) */
//@ func_001818A0 0x1818A0
void func_001818A0(void)
{
    u32 i;
    T181E *e;

    for (i = 0, e = D_004F5940; i < 0x8F; i++, e++) {
        if (e->fB8 & 1) {
            if (e->fB8 & 0x6000C) {
                func_00181470(e);
            }
            if ((e->fB8 & 0xC) && !(e->fB8 & 0x10)) {
                T181Life *l = &e->f80;

                if (l->f4 > l->f2) {
                    l->f4--;
                }
            } else if (!(e->fB8 & 2)) {
                func_0020D2C0(e);
            }
        }
    }
}
