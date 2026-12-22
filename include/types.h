/* types.h - declarations shared by several units. */
#ifndef TYPES_H
#define TYPES_H

#include "common.h"
#include "tu_00100DE0.h"   /* the display / vsync / DMA functions */
#include "tu_0019D020.h"   /* the unit names / titles / stat bonuses */
#include "tu_00103060.h"   /* the pads: T103Pad (= Pad68 below), D_0043FA00, func_00103810 ... */

/* ---- types ---- */

/* Packed resource file loaded from LINKDATA: a count, then (offset, size) pairs; offsets are
 * relative to the start of the block that holds the table. Sub-tables are bare PackEntry arrays
 * without a count. */
typedef struct {
    u32 ofs;
    u32 size;
} PackEntry;

typedef struct {
    u32 count;
    PackEntry e[1];
} PackHeader;

/* Game mode block at 0x39C894 */
typedef struct {
    int prev; /* 0x39C894 */
    int cur;  /* 0x39C898 */
    int next; /* 0x39C89C */
    int req;  /* 0x39C8A0 */
} Mode39C894;
extern Mode39C894 D_0039C894;
#define MODE_NONE 0x1C  /* no mode requested: next / req >= MODE_NONE */

/* 16-byte vector (x, y, z, w) of the shared structs below. Named QVec because many units define
   their own `Vec` with the same layout; tu_00151020.c writes `typedef QVec Vec;`. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) QVec;

struct Chara;
struct MotSet;

/* attack / hit record (Act.f14, third argument of func_00152AA0) */
typedef struct Atk {
    u8 pad00[4];
    u8 f04;             /* 0x04 */
    u8 f05;             /* 0x05 first active frame (func_00152DA0) */
    u8 f06;             /* 0x06 last active frame */
    s8 f07;             /* 0x07 (func_00153770: Mov f4C) */
    u8 pad08[0x12 - 8];
    u16 f12;            /* 0x12 the parts it hits, a bit each (Chara.f148; tu_00167600) */
    u8 pad14[2];
    u8 f16;             /* 0x16 (func_0015AEF0: the flags of frames below both f05 and f16) */
    u8 f17;  /* 0x17 with f16: the frames its effects start in (func_00159A80; both 0xFF = none) */
    u8 f18;             /* 0x18 effect record (func_00159A80) */
    u8 f19;             /* the reaction kind it causes (1..5, 6 = held; func_002DCFC0) */
    u8 f1A;             /* 0x1A voice id at frame f1B (func_0015EE50; 0xE: the shout 0x16) */
    u8 f1B;             /* 0x1B frame, 0xFF = none */
    u16 f1C;            /* 0x1C flags (bit 0: func_00156AF0) */
    u8 f1E;             /* 0x1E 0xFF = none (func_0015E9D0 id) */
    u8 pad1F;
    s16 f20;            /* 0x20 frame, < 0 = none (func_0015AEF0: the facing update before it) */
    s16 f22;            /* 0x22 frame of the next action (func_0015C240) */
    u8 pad24[4];
    u32 f28;            /* 0x28 flags (0x40000000) */
    u32 f2C;            /* 0x2C flags (0x400) */
    u8 pad30[0xB8 - 0x30];
    u32 fB8;            /* 0xB8 flags (0x26C) */
} Atk;

/* Current action record of a character (Mov.f30 / f34). tu_00151020.c. */
typedef struct {
    u16 f00;            /* 0x00 action id */
    u8 pad02[4];
    s16 f06;            /* 0x06 */
    u16 f08;            /* 0x08 0xFFFF = none (func_00156450: second weapon slot) */
    u16 f0A;            /* 0x0A 0xFFFF = none (func_00156450: first weapon slot) */
    u8 f0C;             /* 0x0C sound id at frame f0D (func_0015EE50; func_0015E9D0 id) */
    u8 f0D;             /* 0x0D frame, 0xFF = none */
    u8 f0E;             /* 0x0E second sound id */
    u8 f0F;             /* 0x0F its frame, 0xFF = none */
    f32 f10;            /* 0x10 gravity of the fall (func_0015C640: func_00155830) */
    struct Atk *f14;    /* 0x14 attack record (tu_00151020.c Atk) */
    u32 f18;            /* 0x18 flags */
    u32 f1C;            /* 0x1C flags */
} Act;

/* Movement block of a character, Chara + 0x1E0 (0xB0 bytes). tu_00151020.c. */
typedef struct {
    QVec v00;           /* 0x1E0 */
    QVec v10;           /* 0x1F0 knock-back direction */
    QVec v20;           /* 0x200 */
    Act *f30;           /* 0x210 current action */
    Act *f34;           /* 0x214 previous action */
    Act *f38;           /* 0x218 next action (func_0015C240) */
    f32 f3C;            /* 0x21C */
    u8 pad40[4];
    f32 f44;            /* 0x224 */
    f32 f48;            /* 0x228 speed */
    f32 f4C;            /* 0x22C */
    f32 f50;            /* 0x230 (func_00157F00 clears it with the facing update) */
    f32 f54;            /* 0x234 */
    f32 f58;            /* 0x238 direction (atan2) */
    u8 pad5C[4];
    f32 f60;            /* 0x240 rotation angle (func_001589F0: vu0Micro60) */
    f32 f64;            /* 0x244 (func_00153B50: 5.0f) */
    f32 f68;            /* 0x248 (tu_0016B6D0 func_0016B830: func_00278360's second argument) */
    f32 f6C;            /* 0x24C turn rate (0x20AC50: the step per frame is 4 degrees * f6C) */
    Act *f70;           /* 0x250 second action (func_00159A80, func_0015DF70) */
    f32 f74;            /* 0x254 its motion time */
    s16 f78;            /* 0x258 effect id, -1 = none (func_00159A80) */
    u8 pad7A[2];
    s8 b7C_0 : 1;       /* 0x25C */
    s8 b7C_1 : 1;
    u8 pad7D[3];
    s16 f80[6];         /* 0x260 effect ids, -1 = free */
    u8 pad8C[4];
    struct Chara *f90;  /* 0x270 lock-on target */
    u8 f94;             /* 0x274 */
    u8 f95;             /* 0x275 */
    u8 f96;             /* 0x276 */
    u8 pad97[0x9C - 0x97];
    s8 b9C_0 : 1;       /* 0x27C */
    s8 b9C_1 : 1;
    s8 b9C_2 : 1;
    s8 b9C_3 : 1;
    s8 b9C_4 : 1;
    s8 b9C_5 : 1;
    s8 b9C_6 : 1;
    s8 b9C_7 : 1;
    u8 pad9D[3];
    struct Chara *fA0;  /* 0x280 grab link: holder */
    struct Chara *fA4;  /* 0x284 grab link: held */
    struct Chara *fA8;  /* 0x288 */
    struct Chara *fAC;  /* 0x28C (SecretsScene.c 0x1FA7F0) */
} Mov; /* 0xB0 */

/* Character object, 0x630 bytes; table of 143 at 0x484350 (D_00484350). */
typedef struct Chara {
    u8 pad000[0x40];
    QVec f40;           /* 0x040 */
    QVec f50;           /* 0x050 rotation? (.y = direction) */
    QVec f60;           /* 0x060 scale (x used as scalar) */
    QVec f70;           /* 0x070 */
    QVec f80;           /* 0x080 */
    QVec f90;           /* 0x090 position (StgTexture passes &f90 to VU0 code) */
    QVec fA0;           /* 0x0A0 */
    QVec fB0;           /* 0x0B0 */
    QVec fC0;           /* 0x0C0 */
    u8 pad0D0[0x40];
    struct MotSet *f110; /* 0x110 motion set (tu_00151020.c MotSet) */
    struct Chara *f114; /* 0x114 */
    union {
        int f118;       /* 0x118 kind (0x3C special, 0x3D..0x3F checked by SeManager) */
        u8 b118;        /* 0x118 its low byte (effect.c 0x1CCC00 passes it as a u8) */
    };
    int f11C;           /* 0x11C (StgTexture 0x1FCEE0: nonzero = ...) */
    u64 f120;           /* 0x120 bits, one per hit part (tu_00167600) */
    int f128;           /* 0x128 sound handle, -1 = none (func_00156AF0) */
    u8 pad12C[4];
    void *f130;         /* 0x130 model resource object (HorseModel.c func_002F3B80) */
    u8 pad134[8];
    u32 f13C;           /* 0x13C flags */
    int f140;           /* 0x140 (tu_00167600) */
    struct Chara *f144; /* 0x144 the last attacker (tu_00167600) */
    u16 f148;           /* 0x148 */
    u16 f14A;           /* 0x14A */
    u8 f14C;
    u8 f14D;            /* 0x14D */
    u8 f14E;            /* 0x14E side / player index */
    u8 f14F;            /* 0x14F */
    u8 pad150[4];
    u8 f154;            /* 0x154 */
    u8 f155;            /* 0x155 side (MotionManager.c 0x173C10) */
    u8 f156;            /* 0x156 */
    u8 f157;            /* 0x157 */
    u8 f158;
    u8 f159;            /* 0x159 */
    u8 f15A;            /* 0x15A */
    u8 f15B;            /* 0x15B index into D_00484350 */
    u16 f15C;           /* 0x15C */
    u16 f15E;           /* 0x15E countdown in battle frames (func_0015EE50) */
    f32 f160;           /* 0x160 */
    f32 f164;           /* 0x164 */
    f32 f168;           /* 0x168 timer (tu_00167600) */
    struct Chara *f16C; /* 0x16C (func_00155830: effect owner on landing, then cleared) */
    u8 pad170[2];
    u16 f172;           /* 0x172 */
    u16 f174;           /* 0x174 */
    u16 f176;           /* 0x176 (func_0020E140: nonzero scales a hit's damage) */
    s16 f178;           /* 0x178 index into D_004E5BE0.e[] */
    u8 pad17A[2];
    u8 f17C;            /* 0x17C */
    u8 pad17D;
    u8 f17E;            /* 0x17E */
    u8 f17F;            /* 0x17F level? (x60, x100/3) */
    u8 f180;            /* 0x180 (MotionManager.c: row of D_00378680) */
    u8 f181;            /* 0x181 (func_00155830) */
    u8 f182;            /* 0x182 */
    u8 f183;
    u8 f184;            /* 0x184 (tu_00167600: passed to the trail functions) */
    u8 f185;            /* 0x185 (SecretsScene.c) */
    u8 f186;            /* 0x186 (tu_00167600) */
    u8 f187;            /* 0x187 countdown: the slow-down f18A (func_0015EE50) */
    u16 f188;           /* 0x188 */
    u8 f18A;
    u8 f18B;            /* 0x18B (tu_00167600) */
    u8 pad18C[4];
    s16 f190;           /* 0x190 */
    u16 f192;           /* 0x192 (func_0015AEF0: nonzero adds flag 0x1000) */
    u16 f194;           /* 0x194 countdown: f157 (func_0015EE50) */
    u8 f196;            /* 0x196 (func_00156AF0) */
    u8 pad197;
    s8 b198_0 : 1;      /* 0x198 */
    s8 b198_1 : 1;      /* (SeManager.c) */
    s8 b198_2 : 1;
    s8 b198_3 : 1;      /* the stage object of this character is drawn by func_00204F90 */
    s8 b198_4 : 1;
    s8 b198_5 : 1;      /* never b198_3 / b19F_2 (MotionManager.c 0x178CC0) */
    s8 b198_6 : 1;      /* its weapon trails are not drawn while D_0039C568 == 0 */
    s8 b198_7 : 1;      /* ... while D_0039C568 == 1 */
    s8 b199_0 : 1;      /* 0x199 */
    s8 b199_1 : 1;
    s8 b199_2 : 1;
    s8 b199_3 : 1;      /* set by tu_00161620's event camera */
    u8 pad19A[2];
    s8 b19C_0 : 1;      /* 0x19C */
    s8 b19C_1 : 1;
    s8 b19C_2 : 1;
    s8 b19C_3 : 1;
    s8 b19C_4 : 1;
    s8 b19C_5 : 1;
    s8 b19C_6 : 1;
    s8 b19C_7 : 1;
    s8 b19D_0 : 1;      /* 0x19D */
    s8 b19D_1 : 1;
    s8 b19D_2 : 1;
    s8 b19D_3 : 1;
    s8 b19D_4 : 1;
    s8 b19D_5 : 1;
    s8 b19D_6 : 1;
    s8 b19D_7 : 1;
    s8 b19E_0 : 1;      /* 0x19E */
    s8 b19E_1 : 1;
    s8 b19E_2 : 1;
    s8 b19E_3 : 1;
    s8 b19E_4 : 1;
    s8 b19E_5 : 1;
    s8 b19E_6 : 1;
    s8 b19E_7 : 1;
    s8 b19F_0 : 1;      /* 0x19F */
    s8 b19F_1 : 1;
    s8 b19F_2 : 1;
    s8 b19F_3 : 1;      /* (MotionManager.c 0x171540) */
    s8 b19F_4 : 1;
    s8 b19F_5 : 1;
    s8 b19F_6 : 1;
    s8 b19F_7 : 1;
    u8 pad1A0[0x1B4 - 0x1A0];
    void *f1B4;         /* 0x1B4 */
    s16 f1B8;           /* 0x1B8 */
    u8 f1BA;            /* 0x1BA (MotionManager.c) */
    u8 pad1BB;
    u8 f1BC;            /* 0x1BC musou gauge fraction in sixteenths (tu_0016B1C0.c func_0016B370) */
    u8 pad1BD[0x1CC - 0x1BD];
    s16 f1CC;           /* 0x1CC -1 = none (func_0024DA20) */
    s16 f1CE;           /* 0x1CE -1 = none */
    QVec f1D0;          /* 0x1D0 */
    Mov m;              /* 0x1E0 */
    u8 pad290[0x630 - 0x290];
} Chara; /* 0x630 */
extern Chara D_00484350[143];  /* SeManager.c, StgTexture.c, tu_00151020.c */

/* Big object at 0x4E5BE0: 0x184 unit slots of 0x88 bytes; slots 2 and 3 (0x4E5CF0, 0x4E5D78) are
   the two players. */
typedef struct {
    u8 pad[5];
    u8 chara;           /* 0x05 character id */
    u8 f06;             /* 0x06..0x09: passed to func_002A8900 / 0x2A8980 / 0x2A8A20 */
    u8 f07;             /* like the same bytes of its UBaseRec */
    u8 pad08;
    u8 f09;
    u8 pad0A[0x20 - 0xA];
    u16 f20;            /* 0x20 index into the sc_ubase table D_004C7850 (sc_ctrl.c 0x1833B0) */
} UnitInfo;
/* a cell (x, z) of the battle map, copied as one halfword (tu_001DB650.c) */
typedef union {
    u16 w;
    struct {
        u8 x;
        u8 z;
    };
} UnitCell;
typedef struct Unit88 {
    struct Unit88 *f00; /* 0x00 the group leader, set when the unit joins a group (tu_001DB650) */
    struct Unit88F04 *f04; /* 0x04 (byte 0xF = level; the layout is tu_001DB650.c's TdbF04) */
    UnitInfo *info;     /* 0x08 */
    u8 pad0C[4];
    u32 f10;            /* 0x10 index into Big4E5BE0.grp (valid if < 0x70; sc_ctrl.c 0x1899E0) */
    u32 f14;            /* 0x14 index into Big4E5BE0.e (tu_001DB650) */
    struct Unit88 *f18; /* 0x18 the unit it fights (tu_001DB650) */
    void *f1C;          /* 0x1C target unit (Unit88 *; sc_ctrl.c 0x18A120, func_001DC370) */
    f32 f20;            /* 0x20 direction, wrapped to -pi..pi (sc_ctrl.c 0x1868B0) */
    f32 f24;            /* 0x24 clamped to 1..20 (sc_ctrl.c 0x189740) */
    f32 f28[2];         /* 0x28 x / z point, copied with ld (sc_ctrl.c 0x189E10) */
    f32 f30[2];         /* 0x30 the same, used when flags & 0x20000 */
    u64 f38;            /* 0x38 copied with ld / sd (tu_001DB650) */
    UnitCell f40;       /* 0x40 map cell (tu_001DB650); of 5000 units (sc_ctrl.c 0x1868B0) */
    u8 f42;             /* 0x42 cleared with f43 when the unit is placed (sc_ctrl.c 0x1868B0) */
    u8 f43;
    u16 f44;            /* 0x44 (tu_001DB650) */
    UnitCell f46;       /* 0x46 the cell of 1000 units (sc_ctrl.c 0x1868B0) */
    u8 pad48[0x4E - 0x48];
    s16 f4E;            /* 0x4E (sc_ctrl.c 0x1871C0) */
    s16 f50;            /* 0x50 */
    s16 f52;            /* 0x52 = max(min(f4E, f50), 0) in sc_ctrl.c 0x1871C0 */
    u8 pad54[0x58 - 0x54];
    f32 f58;            /* 0x58 = 0.01f * arg (sc_ctrl.c 0x189BA0) */
    f32 f5C;            /* 0x5C */
    u8 pad60[0x74 - 0x60];
    u8 f74;             /* 0x74 */
    u8 pad75[0x78 - 0x75];
    u8 f78;             /* 0x78 kind (tu_001F5F00) */
    u8 f79;             /* 0x79 side (tu_001DB650) */
    u8 f7A;             /* 0x7A state, 2 = fighting (tu_001DB650) */
    u8 f7B;             /* 0x7B (tu_001DB650) */
    u8 f7C;             /* 0x7C list mode, < 4 (sc_ctrl.c 0x1884E0) */
    u8 pad7D;
    u8 f7E;             /* 0x7E 3 while in the 0x4FC490 list */
    u8 f7F;             /* 0x7F (tu_001F5F00: func_001F8190 of the kind) */
    u32 flags;          /* 0x80 bit 0: active, bit 10 (0x400): checked by SeManager 0x245560 */
    u32 f84;            /* 0x84 bit 14 (0x4000) tested by sc_ctrl.c 0x18AFB0 */
} Unit88; /* 0x88 */
typedef struct {
    u8 data[0xC0];
} Obj4F5940;
/* 0x6C: a unit group (squad), entries of Big4E5BE0.grp */
typedef struct {
    Unit88 *u[13];      /* 0x00 members, u[0] = the leader */
    Unit88 *f34[5];     /* 0x34 the units it fights */
    int f48;            /* 0x48 value, 1..1000 */
    int f4C;            /* 0x4C */
    int f50;            /* 0x50 countdown */
    u8 pad54[4];
    u32 bits[4];        /* 0x58 one bit per group (0x70) */
    u32 flags;          /* 0x68 bit 0: used */
} Rec6C;
typedef struct {
    Unit88 unit[0x184];             /* 0x0000 */
    Rec6C grp[0x70];                /* 0xCE20 (= 0x4F2A00), indexed by Unit88.f10 (sc_ctrl.c) */
    Obj4F5940 e[1];                 /* 0xFD60 (= 0x4F5940), indexed by Chara.f178 (count unknown) */
    u8 padFE20[0x168B0 - 0xFE20];
    /* unit list (sc_ctrl.c 0x1884E0 walks it from the block's base register and re-reads n
     * after every list store, so both are members of this object) */
    Unit88 *list[6];                /* 0x168B0 (= 0x4FC490) */
    u32 n;                          /* 0x168C8 (= 0x4FC4A8) entries in list */
} Big4E5BE0;
extern Big4E5BE0 D_004E5BE0;
/* the unit setters of tu_001F2180.c / tu_001F5F00.c. func_001F5F00 / 5FA0 / 6240 mask to u8
   themselves, but the callers in tu_001DB650.c pass an int without a mask: `int` here, and
   sc_ctrl.c casts its u16 script words to (u8) at the call. */
void func_001F42B0(Unit88 *u, int a, int b);
void func_001F5C10(Unit88 *u);
void func_001F5DC0(Unit88 *u);
void func_001F5F00(Unit88 *u, int a);
void func_001F5FA0(Unit88 *u, int a);
void func_001F6240(Unit88 *u, int a);
void func_001F6470(Unit88 *u);
void func_001F64D0(Unit88 *u);
void func_001F6560(Unit88 *u, int a);
void func_001F6660(Unit88 *u, int a);
void func_001F6760(Unit88 *u, int a);
void func_001F6A10(Unit88 *u, int a, int b, int c);
/* the script / group globals of sc_ctrl.c and tu_001DB650.c */
void func_002484A0(u16 *m, int a, int b);   /* post a message */
extern int D_004CA8C0[];        /* .bss, = 1 when a group value changed */
extern int D_004E2F94[];        /* game state words */
/* 0x4C794C (.bss): word 0 points to the current id */
typedef struct {
    int *p;
    u8 *f4;                     /* 0x20-byte records, u16 at +0x14 (sc_ctrl.c func_00185E40) */
    int pad[6];
} Sc4C794C;
extern Sc4C794C D_004C794C;

/* Big game-state block at 0x4DEAB0.
   Direct members and cast views are not the same code: `D_004DEAB0.m` is an access to the
   object itself (constant member offsets fold into %lo; a store does not kill other objects'
   values), while a cast view `((T *)&D_004DEAB0)->m` is an access through a pointer (the offset
   stays in the load / store; a store kills the values MWCC holds of other objects, which are
   then reloaded). Both are used: StateShop.c copies a record into `D_004DEAB0.chara[c].r[k]`
   and stores the money through `GS->money`. */

/* an item record of a character (0x13 bytes; GameChara.r[8]; copied by value = MWCC's byte loop):
   id (< 0x7F = used, a bigger one ends the list), then eight (kind, value) pairs - kinds in
   v[0..7], values in v[8..15] */
typedef struct {
    u8 id;              /* 0x00 */
    u8 f1;              /* 0x01 */
    u8 v[16];           /* 0x02 kinds [0..7], values [8..15] */
    u8 n;               /* 0x12 pairs in use */
} GcItem; /* 0x13 */
typedef struct {
    u8 pad0[4];
    u32 f04;            /* +0x04 the status block: */
    u32 f08[7];         /* +0x08  f04[7], exp, lv */
    int f24;            /* +0x24 experience (ScenePreBattle.c PbChara.f24) */
    u8 f28;             /* +0x28 level-like value, (f32) / 165 in sc_ctrl.c 0x1829C0 */
    u8 pad29[3];
    union {
        u8 f2C;         /* +0x2C (StateDemo.c: r[0].id) */
        GcItem r[8];    /* +0x2C the item list */
    };
    u8 fC4;             /* +0xC4 the selected item (StatePreBattle.c SpbChara.fC4) */
    u8 fC5[0xEC - 0xC5];    /* +0xC5 a byte per item kind: count in bits 0..6, bit 7 a flag */
} GameChara; /* 0xEC */
typedef struct {
    int chara;          /* 0x00 */
    s16 f04;            /* 0x04 (lh; sc_ctrl.c 0x189410) */
    u8 pad06[0x08 - 0x06];
    u32 f08;            /* 0x08 = D_0039C598[i] (StateBattle.c 0x1D8F20) */
    u32 f0C;            /* 0x0C maximum of f08 */
    u8 pad10[0x14 - 0x10];
    int f14;            /* 0x14 sc_ubase record index 0x24E + i (sc_ctrl.c 0x184750) */
    int active;         /* 0x18 */
    u8 pad1C[0x40 - 0x1C];
    u16 f40;            /* 0x40 = UBaseRec.f06 (sc_ctrl.c 0x184750) */
    u8 f42;             /* 0x42 pad index (0x4E2E32 / 0x4E2E7A; StateBattle.c 0x1D9DE0) */
    u8 pad43[0x48 - 0x43];
} GsPlayer; /* 0x48 */
/* each player's own item: f0 < 0x36 = set */
typedef struct {
    int f0;             /* 0x0 (D_004E2E80 / D_004E2E88 = [0].f0 / [1].f0) */
    u32 f4;             /* 0x4 */
} GsMine; /* 8 */
/* an item dropped in the battle (StatePostBattle.c SpoDrop) */
typedef struct {
    GcItem it;          /* 0x00 */
    u8 owner;           /* 0x13 player, 2 = nobody */
} GsDrop; /* 0x14 */
/* a (kind, value) pick-up (StatePostBattle.c SpoGet) */
typedef struct {
    int id;             /* 0x0 */
    u8 v;               /* 0x4 */
    u8 f5;              /* 0x5 */
    u8 pad6[2];
} GsGet; /* 8 */
typedef struct {
    GameChara chara[0x24];          /* 0x0000 */
    u8 pad2130[0x2144 - 0x24 * 0xEC];
    u8 flags[4];                    /* 0x2144 bit array (D_004E0BF4 / D_004E0BF5 = flags[0] /
                                       [1]) */
    u32 money;                      /* 0x2148 = D_004E0BF8 (StateShop.c stores it as `GS->money`,
                                       through the cast view) */
    u8 pad214C[0x2548 - 0x214C];
    u8 f2548[0x40][4];              /* 0x2548 4-byte records (StateShop.c: [c][2] = a count) */
    u8 pad2648[0x2E0A - 0x2648];
    u8 l2E0A[8];                    /* 0x2E0A = D_004E18BA item list */
    u8 l2E12[3];                    /* 0x2E12 = D_004E18C2 list; bits 6 / 7 = StateShop's marks */
    u8 f2E15;                       /* 0x2E15 = D_004E18C5 */
    u8 pad2E16[0x4310 - 0x2E16];
    int f4310;                      /* 0x4310 game mode word = D_004E2DC0. ObjAction.c reads it as a
                                       member: a second symbol for the word stg_cur() reads, so MWCC
                                       loads it again */
    u8 pad4314[0x4318 - 0x4314];
    int f4318[5];                  /* 0x4318 file ids (+ 0x750; sc_ctrl.c 0x185AC0) */
    int f432C[5];                   /* 0x432C one id per Field object (Field.c 0x18C9A0) */
    GsPlayer pl[2];                 /* 0x4340 */
    GsMine f43D0[2];                /* 0x43D0 each player's own item */
    GsDrop f43E0[8];                /* 0x43E0 items dropped in the battle */
    GsGet f4480[8];                 /* 0x4480 pick-ups */
    u32 f44C0;                      /* 0x44C0 = D_004E2F70 */
} GameState; /* (at least 0x44C4; the words up to 0x4514 follow D_004E2F70) */
extern GameState D_004DEAB0;

/* Stage info record, 0x64 bytes; the table pointer D_004C7844 is lui-addressed (use [0]); it points
   to LINKDATA file 0x28 + 4 (a count word first, in D_004C7848). Index = stage, or 0x54 / 0x55 in
   game modes 2 / 3. */
typedef struct {
    u8 f0;              /* 0x0 (StateDemo.c) */
    u8 f1;
    u16 f2;             /* 0x2 stage texture set: LINKDATA BNS 0x58D + f2 (StgTexture.c) */
    u8 f04;             /* 0x4 picture: image 0x30 + f04 (SceneStageSel.c 0x2B0670) */
    u8 pad5;
    u8 f06;             /* 0x6 the stage's rank-star count */
    u8 pad7;
    u8 f08;             /* 0x8 image of the stage's list entry (SceneStageSel.c 0x2B4460) */
    u8 pad9[0x64 - 9];
} Info64; /* 0x64 */
extern Info64 *D_004C7844[4];  /* sized: MiniMap.c needs the load ordered against stores; > 8 bytes
                                  keeps lui addressing */

/* Stage object, 0x70 bytes; array at SPR 0x1D0 (`*(Obj70 **)0x700001D0`), count from
   func_00196F70(). */
typedef struct {
    u8 pad00[0x50];  /* 0x00 matrix (0x30: position row; VU0 helpers take the object) */
    f32 f50;        /* 0x50 angle (StgTexture func_001FD330) */
    u16 f54;        /* 0x54 id (func_002081B0 / func_002081F0 key) */
    u16 f56;        /* 0x56 box index (StgTexture func_001FD490), 0xFFFF = none */
    u16 f58;        /* 0x58 0xFFFF = none */
    u8 f5A;         /* 0x5A */
    u8 f5B;         /* 0x5B */
    u32 f5C;        /* 0x5C bit per entry of the func_002081F0 record */
    u8 f60;         /* 0x60 grid id: func_00194CC0's first argument (tu_00300360 func_00309DB0) */
    u8 f61;         /* 0x61 */
    u8 f62;         /* 0x62 */
    u8 f63;         /* 0x63 */
    u8 f64;         /* 0x64 flags (StgTexture func_001FD7C0) */
    u8 f65;         /* 0x65 flags (StgTexture func_001FD5F0) */
    u8 f66;         /* 0x66 state 0..5 */
    u8 f67;         /* 0x67 action type 19's "counted" flag (tu_00300360 func_00308910) */
    u8 f68;         /* 0x68 */
    u8 f69;         /* 0x69 flags 1, 2, 4, 8, 0x40 (ObjAction) */
    u8 f6A;         /* 0x6A ObjAction slot index, 0xFF = none */
    u8 f6B;         /* 0x6B */
    u8 f6C;         /* 0x6C cell of the box min (StgTexture func_001FE330) */
    u8 f6D;
    u8 f6E;         /* 0x6E cell of the box max */
    u8 f6F;
} Obj70; /* 0x70 */

/* Node of a grid-cell object list (func_00194990). id is u32: ObjAction's `id >> 3` is srl. */
typedef struct ObjNode {
    u32 id;                 /* 0x0 index into the SPR 0x1D0 Obj70 array */
    struct ObjNode *next;   /* 0x4 */
} ObjNode;

/* Stage header at *D_0039C4E8 (gp-relative pointer) */
typedef struct {
    u8 pad0[8];
    u8 f8;              /* 0x08 cell x (Field.c 0x18EA70) */
    u8 f9;              /* 0x09 cell z */
    u8 fA;              /* 0x0A flags (0x60) */
    u8 fB;              /* 0x0B 0xFF = unused */
} StageHdrEnt; /* 0x0C */
/* the stage object lists: count and list per stage, and per game-mode-2 stage id */
extern u8 D_0039B550[];             /* .rodata [0x15] */
extern u8 D_0039BE40[];             /* .rodata [0x14] ids searched in game mode 2 */
extern u8 D_0039BE60[];             /* .rodata [0x14] */
extern StageHdrEnt *D_0036FF30[];   /* .data [0x15] */
extern StageHdrEnt *D_00370030[];   /* .data [0x14] */
/* the Field.c object (0x110 bytes, 5 at D_004CA8D0); buffers freed by func_0018D1D0 /
   func_0018D520 */
typedef struct {
    void *f0;           /* 0x000 */
    void *f4;           /* 0x004 32 x 32 cell pointers (Field.c FldCell) */
    void *f8;           /* 0x008 */
    u8 pad00C[0x10 - 0xC];
    u8 f10[0x10][4];    /* 0x010 f55 (record index, byte) pairs, 4 bytes apart (Field.c 0x18D230) */
    void *f50;          /* 0x050 f54 records of 0x80 bytes (Field.c 0x18DD90) */
    u8 f54;             /* 0x054 */
    u8 f55;             /* 0x055 number of f10 pairs */
    u8 f56;             /* 0x056 bits 0/1: pending passes, 0x80: f0F0 scan */
    u8 f57;             /* 0x057 next f50 record of the pending pass (Field.c 0x1905D0) */
    u8 pad058[0x5C - 0x58];
    u8 *f5C;            /* 0x05C 16-byte entries (Field.c 0x18CCD0: FldCell f4) */
    u8 pad060[0xA0 - 0x60];
    u8 fA0[0x50];       /* 0x0A0 bit array scanned with fF0 */
    u32 fF0;            /* 0x0F0 current bit of fA0 */
    void *fF4;          /* 0x0F4 */
    u8 pad0F8;
    u8 fF9;             /* 0x0F9 count of f18[0..3] bytes with bit 0 set over the f50 records */
    u8 pad0FA[0x100 - 0xFA];
    void *f100;         /* 0x100 0x800-byte buffer = 0x40 nodes of 0x20 (Field.c FldNode) */
    void *f104;         /* 0x104 0x57-byte buffer */
    u8 f108;            /* 0x108 first node index (Field.c 0x18D840) */
    u8 f109;            /* 0x109 0x3F at reset */
    u8 f10A;            /* 0x10A number of f10C entries (ObjAction.c) */
    u8 pad10B;
    StageHdrEnt *f10C;  /* 0x10C */
} StageHdr;
extern StageHdr *D_0039C4E8;

/* Flag byte 0x4E18F0, inside a bigger lui-addressed object (f3 = subtitle setting, 0 = off);
   func_001A6E30 sets the defaults of every field through this symbol */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;          /* bit 1 (StateDemo.c) */
    u8 b2 : 1;
    u8 f3 : 2;          /* bits 3-4 (MovieTelop.c) */
    u8 f5 : 2;          /* bits 5-6 (default 1) */
    u8 b7 : 1;
    u8 g0 : 2;          /* 0x4E18F1 bits 0-1 (default 2) */
    u8 grest : 6;
    u8 pad[14];         /* 0x4E18F2 .. (pad[1] = D_004E18F3) */
} Flags4E18F0;
extern Flags4E18F0 D_004E18F0;

/* Pad state at 0x43FA4C */
typedef struct {
    u16 trig;      /* 0x00 (0x43FA4C) pressed buttons, 0x800 = start */
    u16 rep;       /* 0x02 (0x43FA4E) buttons with auto-repeat? 0x1000/0x4000 = up/down */
    u8 pad04[0x14];
    u8 f18;        /* 0x18 (0x43FA64) */
    u8 f19;        /* 0x19 (0x43FA65) */
} Pad43FA4C;
extern Pad43FA4C D_0043FA4C;

/* ---- variables (small objects addressed with lui/%lo: incomplete arrays, use [0]) ---- */

extern u8 D_004E5BCE[];     /* 0xFF = not ready (StateInitialize.c, StateDemo.c) */
extern int D_004E2DC0[];    /* game mode word: 2, 3 special (StateDemo.c, StgTexture.c) */
extern int D_004E2DF0[];    /* (StateDemo.c; SceneChapterTitle.c: + 0x6F = title file) */
extern int D_004E2DC4[];    /* (StateDemo.c; MovieTelop.c: telop language byte) */
extern int D_004E2DC8[];    /* stage words [5] (StateDemo.c, SeManager.c, StgTexture.c) */
extern int D_004E2DDC[];    /* (StateDemo.c, StgTexture.c) */
extern int D_004E2FA8[4];   /* sized: MiniMap.c reloads it in a loop */
extern u32 D_004E2F70[];    /* flag word in the game state block 0x4DEAB0.. */
extern u8 D_004E18F2[];     /* setting byte after D_004E18F0: the BGM volume (five units) */
extern u8 D_004E18F3[];     /* sound setting byte after D_004E18F0 (SeManager.c, StateConfig.c) */
extern u8 D_004E18F4[];
extern volatile s8 D_004E18F5[];  /* volatile: StateConfig.c func_001EA370 reads each twice */
extern volatile s8 D_004E18F6[];
extern int D_004E2F7C[];  /* restore-pass flag word (StateDemo.c, Stage.c; ObjAction tests == 1) */
extern int D_0039C4A8;      /* .sbss (SecretsScene.c, Stage.c) */
extern int D_0039C4C8;      /* .sbss (MotionManager.c, tu_00151020.c; 7 units in all) */
extern u8 D_0058DBA0[];     /* .bss bit arrays at +0x278 / +0x508, one bit per StageHdrEnt */
extern f32 D_0039C648[2];   /* per-buffer value tested >= 1.0f */
extern void *D_0039C4F0;    /* .sbss LINKDATA file 0x152 (+ 0x10 = 0x48-byte records) */
extern f32 D_0039BF7C;      /* .sdata (MotionManager.c, Stage.c, tu_00151020.c) */
extern QVec D_00377170;

/* stage index for the stage info table */
static inline int stg_cur(void) {
    if (D_004E2DC0[0] == 2) {
        return D_004E2DC8[D_004E2FA8[0] % 5];
    }
    return D_004E2DC8[0];
}

/* D_004E5BCE is neither 0 nor 0xFF; keeps the materialised 0/1 in the caller */
/* Pad helpers, inlined. "return a && b;" is turned into branches; the if/return form materialises
   the bool first. */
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

/* second pad (0x43FBEC = D_0043FA4C + 0x1A0), same helpers (StateConfig.c) */
extern Pad43FA4C D_0043FBEC;
inline int pad1_ok(void) {
    if (D_0043FBEC.f18 & 1) {
        return (D_0043FBEC.f19 & 1) == 1;
    }
    return 0;
}

inline u16 pad1_trig(void) {
    if (pad1_ok()) {
        return D_0043FBEC.trig;
    }
    return 0;
}

inline u16 pad1_rep(void) {
    if (pad1_ok()) {
        return D_0043FBEC.rep;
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

/* ---- functions ---- */

/* tu_00106C80: texture upload, returns a handle */
u64 func_001077F0(void *tex, int vram, int cbp);
void func_00118950(void *p, u32 n, int c);         /* fill n bytes at p with the byte c */
void func_00118BC0(void *p, u32 size);              /* tu_00118670: clear memory */
void func_00118920(void *p, u32 qw);                /* tu_00118670: clear */
void func_00118E30(void *dst, void *src, u32 size); /* tu_00118670: memcpy */
/* the TIM2 picture header (Sony's TIM2_PICTUREHEADER, at the file + 0x10) returned by
   func_001072C0 */
typedef struct {
    u32 total;          /* 0x00 TotalSize */
    u32 clutsize;       /* 0x04 ClutSize */
    u32 isize;          /* 0x08 ImageSize (the CLUT follows the image) */
    u16 hdr;            /* 0x0C HeaderSize (the image follows the header) */
    u16 ncol;           /* 0x0E ClutColors */
    u8 fmt;             /* 0x10 PictFormat */
    u8 mip;             /* 0x11 MipMapTextures */
    u8 ctype;           /* 0x12 ClutType */
    u8 type;            /* 0x13 ImageType: 4 = 4 bit, 5 = 8 bit indexed */
    u16 w;              /* 0x14 ImageWidth */
    u16 h;              /* 0x16 ImageHeight (SceneLoading.c) */
    u64 tex0;           /* 0x18 GsTex0 */
    u64 tex1;           /* 0x20 GsTex1 */
    u32 regs;           /* 0x28 GsRegs */
    u32 texclut;        /* 0x2C GsTexClut */
} TexInfo;
TexInfo *func_001072C0(void *tim);                  /* (SceneChapterTitle.c, SceneLoading.c) */
u64 *func_00105980(u64 tex, int a);                 /* GS packet for a texture handle */
void func_00105A20(u64 *p, int a);                  /* (StateInitialize.c, SceneChapterTitle.c) */
u64 func_00104F90(void *tim, int vram, int cbp, int a);    /* (SceneLoading.c, im_manager.c) */
u64 *func_001051D0(void);
u64 *func_00105510(void);                           /* tu_00104290 */
void func_001055B0(u64 *p, int a);
void func_00105310(u64 *p, int a);                  /* (SceneLoading.c, im_manager.c) */
u64 *func_00105C70(u64 h, int a);                   /* GS packet for a texture handle */
void func_00105D10(u64 *p, int a);                  /* (SceneLoading.c, im_manager.c) */
/* 0x124A58 is libgcc's __fixunssfdi: MWCC calls it by that name for a float -> u64 conversion
   (SCE_GS_SET_RGBAQ with a float alpha, func_002254F0). No C file calls it directly. */
u64 __fixunssfdi(f32 x);
f32 func_00137098(f32 x, f32 y);                    /* gcclib: fmodf */
int func_001BF590(int, int, int);                   /* start a fade, returns 1 = was not busy */
int func_0017BD10(int);                             /* tu_0017B170 */
ObjNode *func_00194990(int zone, int x, int y);     /* Stage.c: objects of a grid cell */
u32 func_00196F70(void);                            /* tu_00196E60: number of stage objects */
void func_00191550(int x);                          /* tu_00191540 (RelayCamera.c, Stage.c) */
void func_001FCFA0(Obj70 *o, int a);
/* Byte k of object record id. The callee masks id to u16, but it is declared `int` here:
   StgTexture.c passes an `int id` without a mask. A unit that needs `u16 id` (tu_00332E20.c passes
   a u16 parameter without a mask) defines T_2081B0_U16 before including this file and declares `u8
   func_002081B0(u16 id, int k);` itself. */
#ifndef T_2081B0_U16
u8 func_002081B0(int id, int k);
#endif
f32 func_00137080(f32 x, f32 z);                    /* atan2-like (DistantView.c, tu_00151020.c) */
void *func_00169350(Chara *o, u8 k);                /* matrix of o's part k (u8: it passes k on to
                                                       func_0014FBE0, which masks it) */

/* current camera / view (0x1C0: view matrix), set by RelayCamera.c and others */
extern void *D_0039C4C0;

/* hit-test record (0x30): two point (vector) pointers, the character, flags. SecretsScene.c and
   StgTexture.c run VU0 tests on it (scratchpad work area 0x6E0..0x73F, a copy at SPR 0x720); the
   tests are done by func_00342130 / func_00341980 / func_00341AD0. */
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
int func_00341AD0(SecHit *h);           /* (SecretsScene.c) */

/* object record by id. Views: entry count u16 at 0x4 and entry list at 0x30 (StgTexture.c
   Rec2081F0), two vectors at 0x10 / 0x20 (ObjAction.c), 0x30 / 0x40 (tu_00332E20.c) */
void *func_002081F0(u16 id);
/* the record key of object id (u16: an `int` parameter adds an andi in tu_00332E20.c) */
int func_002081D0(u16 id);
/* the record's entry list view: func_002082B0 = next entry */
typedef struct {
    u8 pad0[2];
    u16 f2;             /* 0x2 number of (position, direction) vector pairs after the entries */
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry (u16 id first) */
} Rec2081F0;
u16 *func_002082B0(u16 *e);

/* the start time of an event / script command (its first b-stream argument, read with
   func_001DE8F0) */
f32 func_001DE990(u8 *cmd);

int func_0015E9D0(int *out, int id);            /* the sound of a record's sound id */
int func_002EACD0(int id, int a, void *pos);    /* sound at a position (returns a handle, 0x107 =
                                                   none) */

/* 0x4E3090 block: 0x128-byte records from +0x2574, indexed by the save slot / player (func_001B5750
   sets f0..f8, func_001B5780 fC/f10). Only offsets are known. */
typedef struct {
    int f0, f4, f8, fC, f10;    /* +0x00 */
    u8 pad14[0x11F - 0x14];
    u8 f11F;                    /* +0x11F */
    u8 f120;                    /* +0x120 */
    u8 pad121[0x126 - 0x121];
    u8 f126;                    /* +0x126 */
    u8 pad127;
} Ent128; /* 0x128 */
typedef struct {
    u8 pad[0x2574];
    Ent128 e[1];
} Big4E3090;
struct T1B5Work;  /* tu_001B5390's window block, complete in src/tu_001B5390.c */
extern struct T1B5Work D_004E3090;
#define E3090(i) (((Big4E3090 *)&D_004E3090)->e[i])
void func_001B5390(int, u8 *, int);         /* (saveload.c, StateConfig.c) */
void func_001B6640(int);                    /* (saveload.c, StateConfig.c) */
int func_00120820(u8 *buf, char *fmt, ...); /* sprintf (saveload.c, StateConfig.c) */
/* GS packet buffer (RelayCamera.c, StateConfig.c) */
u64 *func_00106170(void);
void func_00106210(u64 *, int);
void func_001062E0(u64 *);
void func_00255E90(int a, QVec *pos);       /* copies *pos with lq */
void func_00120C98(void *dst, const void *src);   /* string copy (saveload.c, sc_ctrl.c) */
extern int D_004E2E38[];                    /* .bss, second index of the D_0039C580 resource */
extern u8 D_004E2FC1[];  /* .bss flag bytes (sc_ctrl.c 0x187540; tu_00151020.c) */
extern u8 D_004E2FC2[];
/* flag bytes with bit 2 set together (StateDemo.c, sc_ctrl.c 0x187540) */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1; /* bit 2 */
    u8 rest : 5;
    u8 pad[15];
} Flags16;
extern Flags16 D_0058DE23;
extern Flags16 D_0058E0B3;
void func_00105490(u64 *p);                 /* GS packet (RelayCamera.c, ModelSugo6.c) */
extern QVec D_00484300;  /* .bss colour vector put into GS packets with vu0FTOI4Vector */
/* tu_00106C80: TIM2 upload */
void func_00107790(void *tim2, int vram, int cbp, int *pvram, int *pcbp);
u64 func_00107830(void *tim2, int vram, int cbp);  /* tu_00106C80: texture handle */
void func_0030C0C0(void);
void func_0030C100(void);
void func_0030C130(void);
void func_0030B500(void *buf, int x, int y, int a, int *b);  /* text draw */
extern int D_005EC5D8[];                    /* .bss word before SaveLoad D_005EC5E0 */
extern u32 D_004E0BF8[];                    /* money (sc_ctrl.c, StateShop.c) */
extern u8 D_004E1889[];                     /* .bss BGM unlocked bits */
extern u8 D_004E188E[];                     /* D_004DEAB0 + 0x2DDE: bit array, the items seen */
extern int D_0036DCF0[];                    /* .data BGM id per sound-test index */
extern u8 D_004E18C5[];                     /* (sc_ctrl.c, StateShop.c) */
extern u8 D_0037A34F[];  /* .rodata, one byte (lui-addressed): the rate of item kind 0x26 */
extern u8 D_00378680[];                     /* .rodata big constant table: chara rows of 0x20 at
                                               +0x1550, stage records at +0x1E60 (StateDemo.c casts
                                               it to its StageTbl) */
/* the pads at 0x43FA00, 0x68 bytes each ([0] / [4] are D_0043FA4C / D_0043FBEC seen from 0x43FA00)
   and the helpers by pad index: the test bytes through one pointer, trig / rep folded into %lo.
   T103Pad is in tu_00103060.h; f64 / f65 are its flag bytes seen whole. */
typedef T103Pad Pad68;
static inline int padn_ok(int k) {
    Pad68 *pd = &D_0043FA00[k];
    if (pd->f64 & 1) {
        return (pd->f65 & 1) == 1;
    }
    return 0;
}
static inline u16 padn_trig(int k) {
    if (padn_ok(k)) {
        return D_0043FA00[k].trig;
    }
    return 0;
}
static inline u16 padn_rep(int k) {
    if (padn_ok(k)) {
        return D_0043FA00[k].rep;
    }
    return 0;
}
extern int D_004E2F80[];                    /* game state word next to D_004E2F70 */
extern int D_004E2FAC[];                    /* game counter: StateBattle.c compares it signed,
                                               sc_ctrl.c stores it to a u32 field */
extern int D_0039C650;                      /* .sbss camera index 0 / 1 */
extern int D_0039BF80;                      /* .sdata (MotionManager.c, StateBattle.c) */
extern int D_0039C890[];                    /* .bss word just before the mode block */
struct Obj1E8;                              /* tu_001E2F60.c defines the record */
extern struct Obj1E8 *D_0039C640;  /* .sbss (tu_001E2F60.c; StateBattle.c tests it for NULL) */
void func_0015FFF0(int);
void func_001BF220(void);
/* the two per-player cameras at 0x4C4130, 0x240 each (D_0039C4C0 points at one of them;
   MotionManager.h's D_004C4360 / D_004C45A0 are their flag bytes at +0x230) */
typedef struct {
    QVec m[4];          /* 0x000 matrix */
    u8 pad[0x200];      /* 0x040 (tu_00151020.c: + 0x180 = a second matrix) */
} Rec240;
extern Rec240 D_004C4130[];                 /* (tu_00151020.c, StateBattle.c) */
/* the two per-player 0xF0 records at 0x4C3F50 */
typedef struct {
    int f0;             /* 0x00 */
    int f4;             /* 0x04 */
    u8 pad08[0x34];
    s8 b3C_0 : 1;       /* 0x3C */
    s8 b3C_1 : 1;
    u8 pad3D[0xF0 - 0x3D];
} Rec0F0;
extern Rec0F0 D_004C3F50[];
extern int D_004E2FB0[];                    /* game state word (StateBattle.c, ScenePreBattle.c) */
extern int D_004E2FC4[];                    /* game state word (StateShop.c, ScenePreBattle.c) */
extern u8 D_004E2FC3[16];                   /* flag byte next to D_004E2FC1 / C2; sized, so that the
                                               pointer stores of a loop in ScenePreBattle.c kill it
                                               (an incomplete array would be hoisted) */
void func_001914B0(void *out, void *pos);
void func_00191510(void *xz, void *pos);    /* the world x / z pair (two f32) of a vector; each
                                               caller has its own pair type, aligned 8 or not */
u64 *func_00105730(void);                   /* full-screen GS packet */
void func_001056F0(u64 *p);                 /* untextured strip header */
void func_001057D0(void *h, int k);         /* strip submit */
void func_00105890(void *h);                /* (im_manager.c; ScenePreBattle.c passes a u64 *) */
void func_00105AE0(u64 *p);                 /* packet submit */
u64 func_00104FF0(void *tim, int vram, int cbp);    /* (PartsSugo6.c, ScenePreBattle.c) */
u64 func_00104B00(void *file, int vram, int a);     /* TEX0 of a TIM2 image */
u64 func_00104E20(void *file, int cbp, int a);      /* TEX0 CLUT part */
u64 func_00107000(u64 a, u64 b);                    /* merge */
u64 func_00107040(u64 h, int id);                   /* texture of a pack by id */
extern u64 D_004E3070[];    /* cmnparts.c's work block (CpTex.h[0]): a texture handle */
extern u64 D_004E3078[];    /* cmnparts.c's work block (CpTex.h[1]): a texture handle */
u64 func_001077D0(void *tim, int a, int b, int c, int d, int vram, int cbp);   /* TIM2 upload */
void func_0030F810(int x, int y, int z, int w, int h, int alpha, int a);  /* bar */
void func_001AD6D0(char *s, int a, int b);
void func_0030DBC0(int x, int y, int z, int w, int h, int alpha, int k);  /* window */
void func_0030E9A0(int x, int y, int z, int w, int h, int alpha, int k);
int func_00323850(int a, u8 b);             /* price */
int func_003238C0(int a, u8 b);
void func_0031DC50(int i, int x, int y, int z, int k, u8 alpha);
void func_0030B610(void *buf, int x, int y, int k, int a, int c, f32 sc);  /* text */
void func_00310390(int x, int y, int z, int w, int h, int alpha, int k);
void func_00318B50(int x, int y, int z, int a, int b, int t);   /* the rank-page draws */
void func_0031A050(int x, int y, int c, int z, int t, int a);
void func_0031A8D0(int x, int y, int a, int z, int i, int t);
extern char *D_00397810[];                  /* .rodata string pointer table (tu_002F9D10's range) */
/* the message table (StatePreBattle.c's .rodata): entries 0..0x2D have a second copy 0x2E entries
   later. const: saveload.c func_003205E0 hoists its loads */
extern char *const D_00388EC0[];
extern u8 D_004E5723[];                     /* .bss flag byte (SceneStageSel.c) */
extern u8 D_004E584B[];                     /* .bss flag byte */
extern char *D_0037FAE0[];                  /* .rodata string pointer table */
void func_001A4910(int a);
void func_001A9110(int x, int y, int z, int w, int h, int alpha, int a);  /* frame */
/* the scroll bar */
void func_001A8860(int x, int y, int z, int w, int h, int alpha, int n, int vis, int pos, int k);
void func_0030B380(void *s, int x, int y, int a, int b, f32 sc);   /* text */
/* a byte of eight one-bit flags, and the game-state flag byte 0x4E18C8 (bit 0: StateShop.c's first
   visit; SceneStageSel.c func_002B5D10 tests it) */
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} ShopBits;
extern ShopBits D_004E18C8[];
void func_00311EE0(u8 *l);                  /* item list */
void func_00311F70(u8 *l);
f32 func_00310BC0(int ch, int i);         /* a character stat as float */
int func_0030B810(int k, u8 *pos, u8 *cur, u8 m, u8 n);   /* list cursor */
void func_001B6660(int a, int k);
extern int D_004E2E80[];                    /* D_004DEAB0 + 0x43D0: player 0's item, < 0x36 = set */
extern int D_004E2E88[];                    /* D_004DEAB0 + 0x43D8: player 1's item */
void func_0019E2E0(int a);
int func_001A0580(int p, int n, int f);
/* lhu of UBaseRec 0x1A4 + i (f0 / f2) */
/* the window / cursor / text helpers of 0x30B0B0-0x30F810 */
void func_0030B420(void *buf, int x, int y, int k, int a, int c, f32 sc);  /* tu_0030B0B0 */
int func_0030C1B0(void *o);                 /* tu_0030BFF0: the blink object's step */
void func_0030C330(int x, int y, int w, int h, int z, int a, int b, int c, u8 d);  /* tu_0030BFF0 */
void func_0030CD00(int x, int y, int w, int h, int z, u8 a);   /* tu_0030BFF0 */
void func_0030EE30(int x, int y, int z, int w, int h, int alpha, int k);  /* tu_0030BFF0: window */
/* tu_0030BFF0 */
void func_0030F700(int x, int y, int z, int w, int h, void *col, int a, int b, int c);
extern u8 D_004E5BCC[];                     /* game-state byte (SceneChapterTitle.c) */
void func_0034C130(void);
extern u8 D_004E186E[];                     /* .bss bit array (sc_ctrl.c func_00187290) */
extern int D_004E2F98[];                    /* game-state words (sc_ctrl.c) */
extern int D_004E2FC8[];                    /* counters capped at 9999999 */
extern s16 D_004E0FF0[];                    /* D_004DEAB0 + 0x2540: highest floor */
extern u32 D_00398E00[];                    /* .rodata floor-group prices (0, 500 .. 3000) */
void func_001A6FD0(void);
int func_001A4460(void);                    /* StatePostBattle.c tests the result, StateBattle.c
                                               ignores it */
void func_00105670(u64 *p);                 /* GS packet */
int func_00106D10(int n);                   /* log2 of n rounded up (texture sizes) */
extern const u8 D_0038C9F0[];               /* .rodata square tables, strides 3 and 14 */
/* bar */
void func_001ADFA0(int x, int y, int z, int c0, int c1, int a, int k, f32 v, f32 f1, f32 f2);
void func_001ADF40(int x, int y, int z, int c, int w, int v, int k, f32 s);   /* bar of v / w */
void func_001AE8F0(int x, int y, int z, int a, int b, int c, int w, int pri, u8 ab, u8 ac, f32 va,
                   f32 vb, f32 vc, f32 s);   /* the three-part bar */
extern int D_0039C5C0;                      /* .sbss the event side index 0 / 1 of tu_001DEA00.c */

/* the camera block D_005F3BB0: set up by StatePreBattle.c func_002336A0; tu_0023C8C0.c sets f00 /
   f10 / f34 / f38 */
typedef struct {
    QVec f00;       /* 0x00 */
    QVec f10;       /* 0x10 */
    u8 pad20[0x14];
    int f34;        /* 0x34 */
    int f38;        /* 0x38 */
    u8 pad3C[0x14];
    union {
        u8 f50[0x50];   /* 0x50 (func_0034BE10 / func_0034BB30 / func_0034C150) */
        struct {
            u8 pad50[0x10];
            QVec f60;   /* 0x60 (func_0022FB10) */
            u8 pad70[0x18];
            int f88;    /* 0x88 = D_005F3C38 */
            u8 pad8C[0x14];
        };
    };
    f32 fA0;        /* 0xA0 */
    f32 fA4;        /* 0xA4 */
    f32 fA8;        /* 0xA8 */
    f32 fAC;        /* 0xAC */
    int fB0;        /* 0xB0 */
    int fB4;        /* 0xB4 */
    int fB8;        /* 0xB8 D_005F3C68 */
    u8 padBC[4];
} SpbCam;
extern SpbCam D_005F3BB0;

/* D_005F3C70 (follows D_005F3BB0) */
typedef struct {
    u8 pad0[0x1C0];
    QVec f1C0;      /* 0x1C0 (func_0022FB10) */
    QVec f1D0;      /* 0x1D0 */
    u8 pad1E0[0x20];
    f32 f200;       /* 0x200 (func_0022FB10) */
    f32 f204;       /* 0x204 */
} SpbObj;
extern SpbObj D_005F3C70;
void func_0034CC10(int k);                  /* tu_0034B300 (StatePreBattle.c, tu_0023C8C0.c) */

int func_0016B230(Chara *o);                /* o is a player */
/* the definition returns 1 when the gauge is full */
int func_0016B260(Chara *o);                /* tu_0016B1C0: o's unit record has flag 2 */
int func_0016B370(Chara *o, f32 f);         /* tu_0016B1C0: musou gauge + f, 1 = full */
int func_00222FF0(int k, QVec *pos);        /* returns func_00221C40's result (the callers ignore
                                               it) */
int func_00277F70(Chara *o);

/* the stage tables of the pre-battle camera (.rodata, indexed by the stage word) and the camera
   functions of tu_0034B300.c */
typedef struct { f32 x, y; } SpbF2;                 /* D_00399EA0 (D_00399EA4 = .y) */
typedef struct { f32 f0; f32 f4; f32 f8; } SpbF12;  /* D_00399DA0 (D_00399DA4 / DA8 = .f4 / .f8) */
extern SpbF2 D_00399EA0[];
extern QVec D_00399B00[];
extern QVec D_00399710[];
extern SpbF12 D_00399DA0[];
void func_0034BED0(void);
void func_0034BE10(void *p, void *t, f32 v);
void func_0034BB30(void *p, void *t, int a, f32 v);
/* called from the camera steps of StatePreBattle.c and tu_0023C8C0.c */
int func_0034CB00(void);
int func_0034C1E0(void);
extern u8 D_004E18C2[];                     /* = D_004DEAB0.l2E12 (StateShop.c, tu_0023C8C0.c) */
/* .bss words, set together when a list page opens / closes */
extern u8 D_005EC594[];
extern u8 D_005EC596[];
extern int D_005EC598[];
extern int D_005EC59C[];
/* more stage tables of the pre-battle camera, ScenePreBattle.c's W.f328 as its own label and the
   camera call of tu_0034B300.c */
extern QVec D_00399860[];
extern QVec D_003999B0[];
extern QVec D_00399C50[];
extern f32 D_00399F48[];        /* two floats: D_00399F48 / D_00399F4C */
extern f32 D_00399F4C[];
extern int D_005C5418[];        /* = ScenePreBattle.c W.f328 */
void func_0034C150(void *p, int k);

#endif /* TYPES_H */
