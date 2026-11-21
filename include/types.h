/* types.h - declarations shared by several C units whose owner is unknown or still asm.
 * When the owner becomes C, move its entries to the owner's header. Keep one copy of each
 * declaration (docs/decomp_guide.md, "Conventions"). */
#ifndef TYPES_H
#define TYPES_H

#include "common.h"

/* ---- types ---- */

/* Packed resource file loaded from LINKDATA: a count, then (offset, size) pairs; offsets
 * are relative to the start of the block that holds the table. Sub-tables are bare
 * PackEntry arrays without a count. (sc_sysmsg.c, RelayCamera.c) */
typedef struct {
    u32 ofs;
    u32 size;
} PackEntry;

typedef struct {
    u32 count;
    PackEntry e[1];
} PackHeader;

/* Game mode block at 0x39C894 (owner unknown). StateInitialize.c, StateDemo.c, ev_config.c. */
typedef struct {
    int prev; /* 0x39C894 */
    int cur;  /* 0x39C898 */
    int next; /* 0x39C89C */
    int req;  /* 0x39C8A0 */
} Mode39C894;
extern Mode39C894 D_0039C894;

/* Character object, 0x630 bytes; table of 143 at 0x484350 (D_00484350, SeManager.c).
 * SecretsScene.c and StgTexture.c pass pointers to it. Offsets [V], meanings [I]. */
typedef struct Chara {
    u8 pad000[0x90];
    float f90[4];       /* 0x90 position (vector; StgTexture passes &f90 to VU0 code) */
    u8 pad0A0[0x118 - 0xA0];
    int f118;           /* 0x118 kind (0x3C special, 0x3D..0x3F checked by SeManager) */
    int f11C;           /* 0x11C (StgTexture 0x1FCEE0: nonzero = ...) */
    u8 pad120[0x14E - 0x120];
    u8 f14E;            /* 0x14E */
    u8 pad14F[0x178 - 0x14F];
    s16 f178;           /* 0x178 index into D_004E5BE0.e[] */
    u8 pad17A[0x185 - 0x17A];
    u8 f185;            /* 0x185 */
    u8 pad186[0x198 - 0x186];
    s8 b0 : 1;          /* 0x198 */
    s8 b1 : 1;
    u8 pad199[0x28C - 0x199];
    struct Chara *f28C; /* 0x28C */
    u8 pad290[0x630 - 0x290];
} Chara; /* 0x630 */
extern Chara D_00484350[143];  /* SeManager.c, StgTexture.c */

/* Big object at 0x4E5BE0 (253 functions in 65 units use it): 0x184 unit slots of 0x88
 * bytes; slots 2 and 3 (0x4E5CF0, 0x4E5D78) are the two players. (SeManager.c, StateDemo.c) */
typedef struct {
    u8 pad[5];
    u8 chara;           /* 0x05 character id */
} UnitInfo;
typedef struct {
    u8 pad00[8];
    UnitInfo *info;     /* 0x08 */
    u8 pad0C[0x80 - 0xC];
    u32 flags;          /* 0x80 bit 0: active, bit 10 (0x400): checked by SeManager 0x245560 */
    u8 pad84[4];
} Unit88; /* 0x88 */
typedef struct {
    u8 data[0xC0];
} Obj4F5940;
typedef struct {
    Unit88 unit[0x184];             /* 0x0000 */
    u8 padCE20[0xFD60 - 0xCE20];
    Obj4F5940 e[1];                 /* 0xFD60 (= 0x4F5940), indexed by Chara.f178 */
} Big4E5BE0;
extern Big4E5BE0 D_004E5BE0;

/* Big game-state block at 0x4DEAB0 (owner unknown). StateDemo.c indexes chara[]/flags[],
 * SeManager.c the two players. */
typedef struct {
    u8 pad0[0x2C];
    u8 f2C;             /* +0x2C */
    u8 pad2D[0xEC - 0x2D];
} GameChara; /* 0xEC */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x14];
    int active;         /* 0x18 */
    u8 pad1C[0x2C];
} GsPlayer; /* 0x48 */
typedef struct {
    GameChara chara[0x24];          /* 0x0000 */
    u8 pad2130[0x2144 - 0x24 * 0xEC];
    u8 flags[0x40];                 /* 0x2144 bit array */
    u8 pad2184[0x4340 - 0x2184];
    GsPlayer pl[2];                 /* 0x4340 */
} GameState;
extern GameState D_004DEAB0;

/* Stage info record, 0x64 bytes; the table pointer D_004C7844 is lui-addressed (use [0]).
 * Index = stage, or 0x54 / 0x55 in game modes 2 / 3 (StateDemo.c, StgTexture.c). */
typedef struct {
    u8 f0;              /* 0x0 (StateDemo.c) */
    u8 f1;
    u16 f2;             /* 0x2 stage texture set: LINKDATA BNS 0x58D + f2 (StgTexture.c) */
    u8 pad4[0x60];
} Info64; /* 0x64 */
extern Info64 *D_004C7844[];

/* ---- variables (small objects the original addresses with lui/%lo: incomplete arrays,
 *      use [0]; see docs/decomp_guide.md "Idioms") ---- */

extern u8 D_004E5BCE[];     /* 0xFF = not ready (StateInitialize.c, StateDemo.c) */
extern int D_004E2DC0[];    /* game mode word: 2, 3 special (StateDemo.c, StgTexture.c) */
extern int D_004E2DC8[];    /* stage words [5] (StateDemo.c, SeManager.c, StgTexture.c) */
extern int D_004E2DDC[];    /* (StateDemo.c, StgTexture.c) */
extern int D_004E2FA8[];    /* (StateDemo.c, StgTexture.c) */
extern u32 D_004E2F70[];    /* flag word in the game state block 0x4DEAB0.. */

/* ---- functions of units that are still asm ---- */

u64 func_001077F0(void *tex, int vram, int cbp);    /* tu_00106E30: texture upload, returns a handle */
void func_00118BC0(void *p, u32 size);              /* tu_00118670: clear memory */
int func_0017BD10(int);                             /* tu_0017B170_gs_dma */

#endif /* TYPES_H */
