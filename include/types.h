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

/* Stage object, 0x70 bytes; array at SPR 0x1D0 (`*(Obj70 **)0x700001D0`), count from
 * func_00196F70(). Owner unknown (StgTexture.c, ObjAction.c). Offsets [V], meanings [I]. */
typedef struct {
    u8 pad00[0x50];  /* 0x00 matrix (0x30: position row; VU0 helpers take the object) */
    f32 f50;        /* 0x50 angle (StgTexture func_001FD330) */
    u16 f54;        /* 0x54 id (func_002081B0 / func_002081F0 key) */
    u16 f56;        /* 0x56 box index (StgTexture func_001FD490), 0xFFFF = none */
    u16 f58;        /* 0x58 0xFFFF = none */
    u8 f5A;         /* 0x5A */
    u8 f5B;         /* 0x5B */
    u32 f5C;        /* 0x5C bit per entry of the func_002081F0 record */
    u8 pad60;
    u8 f61;         /* 0x61 */
    u8 f62;         /* 0x62 */
    u8 f63;         /* 0x63 */
    u8 f64;         /* 0x64 flags (StgTexture func_001FD7C0) */
    u8 f65;         /* 0x65 flags (StgTexture func_001FD5F0) */
    u8 f66;         /* 0x66 state 0..5 */
    u8 pad67;
    u8 f68;         /* 0x68 */
    u8 f69;         /* 0x69 flags 1, 2, 4, 8, 0x40 (ObjAction) */
    u8 f6A;         /* 0x6A ObjAction slot index, 0xFF = none */
    u8 f6B;         /* 0x6B */
    u8 f6C;         /* 0x6C cell of the box min (StgTexture func_001FE330) */
    u8 f6D;
    u8 f6E;         /* 0x6E cell of the box max */
    u8 f6F;
} Obj70; /* 0x70 */

/* Node of a grid-cell object list (func_00194990, Stage.c; StgTexture.c, ObjAction.c).
 * id is u32: ObjAction's `id >> 3` is srl. */
typedef struct ObjNode {
    u32 id;                 /* 0x0 index into the SPR 0x1D0 Obj70 array */
    struct ObjNode *next;   /* 0x4 */
} ObjNode;

/* Stage header at *D_0039C4E8 (gp-relative pointer, owner unknown; Field.c, ObjAction.c) */
typedef struct {
    u8 pad0[0xB];
    u8 fB;              /* 0x0B 0xFF = unused */
} StageHdrEnt; /* 0x0C */
typedef struct {
    u8 pad000[0x56];
    u8 f56;             /* 0x056 (Field.c 0x1905A0: != 0) */
    u8 pad057[0x10A - 0x57];
    u8 f10A;            /* 0x10A number of f10C entries (ObjAction.c) */
    u8 pad10B;
    StageHdrEnt *f10C;  /* 0x10C */
} StageHdr;
extern StageHdr *D_0039C4E8;

/* Flag byte 0x4E18F0, inside a bigger lui-addressed object (StateDemo.c: b1,
 * MovieTelop.c: f3 = subtitle setting, 0 = off) */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;          /* bit 1 (StateDemo.c) */
    u8 b2 : 1;
    u8 f3 : 2;          /* bits 3-4 (MovieTelop.c) */
    u8 rest : 3;
    u8 pad[15];
} Flags4E18F0;
extern Flags4E18F0 D_004E18F0;

/* Pad state at 0x43FA4C (owner unknown; StateInitialize.c, SceneChapterTitle.c, saveload.c) */
typedef struct {
    u16 trig;      /* 0x00 (0x43FA4C) pressed buttons, 0x800 = start [I] */
    u16 rep;       /* 0x02 (0x43FA4E) buttons with auto-repeat? 0x1000/0x4000 = up/down [I] */
    u8 pad04[0x14];
    u8 f18;        /* 0x18 (0x43FA64) */
    u8 f19;        /* 0x19 (0x43FA65) */
} Pad43FA4C;
extern Pad43FA4C D_0043FA4C;

/* ---- variables (small objects the original addresses with lui/%lo: incomplete arrays,
 *      use [0]; see docs/decomp_guide.md "Idioms") ---- */

extern u8 D_004E5BCE[];     /* 0xFF = not ready (StateInitialize.c, StateDemo.c) */
extern int D_004E2DC0[];    /* game mode word: 2, 3 special (StateDemo.c, StgTexture.c) */
extern int D_004E2DF0[];    /* (StateDemo.c; SceneChapterTitle.c: + 0x6F = title file) */
extern int D_004E2DC4[];    /* (StateDemo.c; MovieTelop.c: telop language byte) */
extern int D_004E2DC8[];    /* stage words [5] (StateDemo.c, SeManager.c, StgTexture.c) */
extern int D_004E2DDC[];    /* (StateDemo.c, StgTexture.c) */
extern int D_004E2FA8[];    /* (StateDemo.c, StgTexture.c) */
extern u32 D_004E2F70[];    /* flag word in the game state block 0x4DEAB0.. */
extern u8 D_004E18F3[];     /* sound setting byte after D_004E18F0 (SeManager.c, StateConfig.c) */

/* stage index for the stage info table (StgTexture.c, DistantView.c; same code as in
 * StateDemo 0x1C6010) */
static inline int stg_cur(void) {
    if (D_004E2DC0[0] == 2) {
        return D_004E2DC8[D_004E2FA8[0] % 5];
    }
    return D_004E2DC8[0];
}

/* D_004E5BCE is neither 0 nor 0xFF: the original's inline (StateInitialize.c, StateDemo.c,
 * SceneChapterTitle.c); keeps the materialised 0/1 in the caller */
/* Pad helpers, inlined (StateInitialize.c, SceneChapterTitle.c). "return a && b;" does NOT
 * match (it is turned into branches); the if/return form materialises the bool first. */
inline int pad_ok(void) {
    if (D_0043FA4C.f18 & 1) {
        return (D_0043FA4C.f19 & 1) == 1;
    }
    return 0;
}

inline u16 pad_trig(void) {
    if (pad_ok()) {
        return D_0043FA4C.trig;
    }
    return 0;
}

inline u16 pad_rep(void) {
    if (pad_ok()) {
        return D_0043FA4C.rep;
    }
    return 0;
}

inline int ready_4E5BCE(void) {
    u8 x = D_004E5BCE[0];
    if (x == 0 || x == 0xFF) {
        return 0;
    }
    return 1;
}

/* ---- functions of units that are still asm ---- */

u64 func_001077F0(void *tex, int vram, int cbp);    /* tu_00106E30: texture upload, returns a handle */
void func_00118950(void *p, int c, u32 n);         /* tu_00118670: fill memory (ObjAction.c, tu_00147B30.c) */
void func_00118BC0(void *p, u32 size);              /* tu_00118670: clear memory */
void func_00118920(void *p, u32 qw);                /* tu_00118670: clear (StgTexture.c, ObjAction.c) */
void func_00118E30(void *dst, void *src, u32 size); /* tu_00118670: memcpy (sc_ubase.c, ObjAction.c) */
/* texture header returned by func_001072C0 (tu_00106E30?): u16 width at 0x14 [I] */
typedef struct {
    u8 pad0[0x14];
    u16 w;              /* 0x14 */
    u16 h;              /* 0x16 (SceneLoading.c) */
} TexInfo;
TexInfo *func_001072C0(void *tim);                  /* (SceneChapterTitle.c, SceneLoading.c) */
u64 *func_00105980(u64 tex, int a);                 /* GS packet for a texture handle (StateInitialize.c, SceneChapterTitle.c) */
void func_00105A20(u64 *p, int a);                  /* (StateInitialize.c, SceneChapterTitle.c) */
void func_001BF590(int, int, int);                  /* (StateInitialize.c, SceneChapterTitle.c) */
void func_00101440(int);                            /* (StateDemo.c, SceneChapterTitle.c) */
int func_00103810(int);                             /* returns the old value; saved and restored (SceneChapterTitle.c, saveload.c) */
int func_0017BD10(int);                             /* tu_0017B170_gs_dma */
ObjNode *func_00194990(int zone, int x, int y);     /* Stage.c: objects of a grid cell */
u32 func_00196F70(void);                            /* tu_00196E60: number of stage objects */
void func_001FCFA0(Obj70 *o, int a);                /* StgTexture.c (asm) */
/* tu_002081B0: byte k of object record id. The callee masks id to u16 (andi 0xFFFF), but
 * declared `int` here: StgTexture.c passes an `int id` without a mask. */
u8 func_002081B0(int id, int k);

/* current camera / view (0x1C0: view matrix), set by RelayCamera.c and others; 184 refs
 * (RelayCamera.c, StgTexture.c, Bullet.c) */
extern void *D_0039C4C0;

/* hit-test record (0x30): two point (vector) pointers, the character, flags. SecretsScene.c
 * and StgTexture.c run VU0 tests on it (scratchpad work area 0x6E0..0x73F, a copy at
 * SPR 0x720); the tests are done by func_00342130 (owner still asm). */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) HitVec;
typedef struct SecHit {
    void *f0;           /* 0x00 point */
    void *f4;           /* 0x04 point */
    Chara *f8;          /* 0x08 */
    float fC;           /* 0x0C */
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    union { int w; u8 b; } f18; /* 0x18 flags (word ops; the low byte is also tested alone) */
    u8 pad1C[4];
    HitVec f20;         /* 0x20 */
} SecHit;
u8 func_00342130(SecHit *h);
void func_00341980(SecHit *h, int a);   /* (SecretsScene.c, StgTexture.c) */

/* tu_002081B0: object record by id (u16: tu_00332E20 0x335920 masks the argument). Views:
 * entry count u16 at 0x4 and entry list at 0x30 (StgTexture.c Rec2081F0), two vectors at
 * 0x10 / 0x20 (ObjAction.c), 0x30 / 0x40 (tu_00332E20.c) */
void *func_002081F0(u16 id);

#endif /* TYPES_H */
