/* tu_001BF8E0: written from scratch (staging file of batch 198). The file map's row
   0x1BF8E0-0x1C40D0 (24 functions; the old row tu_001C3350 0x1C3350-0x1C40D0 joined in
   batch 211, its four functions written in staging by batch 210); .rodata
   0x377DD0-0x377DF0 (the jump table of func_001C0930, C since batch 201: the units.csv
   rodata column); boundary: docs/notes/batch198.md, "Unit boundary", and
   docs/notes/batch210.md, "Unit boundary: tu_001C3350".

   The battle's unit / entry pool: the 0x184 unit slots D_004E5BE0.unit (types.h Unit88, here
   T1BFU), the 0x70 groups D_004E5BE0.grp (Rec6C) and the battle entries D_004E5BE0.e (types.h
   Obj4F5940, 0xC0, here T1BFE; the last 15 at D_004FB4C0 are the officers' pool). A unit is
   given its battle entries (func_001C1470: up to ten soldiers, func_001C0930 sets each up,
   func_001C0380 its stats), an entry is made from a unit template (func_001BFC90), a unit
   is created next to another one (func_001C0060, func_001BFAD0) and joined to a group
   (func_001C1E70). All data is extern. */

#include "common.h"
#include "types.h"          /* Unit88, Rec6C, Big4E5BE0 D_004E5BE0, Chara, QVec, D_004E2F70,
                               D_004CA8C0 */
#include "macros.h"         /* SPR */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "tu_001652F0.h"     /* func_001659B0 */
#include "vu0.h"            /* wrap_h (func_001C3350) */
#include "tu_003524F0.h"    /* func_003525B0 (batch 229) */

/* ---- types ---- */

/* the unit's enum, a boolean (tu_001DB650.c's TdbBool) */
typedef enum { T1BF_FALSE, T1BF_TRUE } T1BFBool;

/* a world x / z pair, copied with ld / sd (tu_001F5F00.c's T1F5XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T1BFXZ;

/* a unit-base record (sc_ubase.h UBaseRec, 0x2C) as this unit reads it */
typedef struct {
    u8 pad00[6];
    u8 f06;             /* 0x06 (func_001C0930: func_00165450's kind) */
    u8 f07;             /* 0x07 (func_001C0930: func_00165450's character) */
    u8 f08;             /* 0x08 kind (the entry records are 0x23C + kind) */
    u8 f09;             /* 0x09 (0x7D / 0x7E: func_001C2770's u->f7D 2 / 3) */
    u8 pad0A[2];
    s16 f0C;            /* 0x0C life */
    s16 f0E;            /* 0x0E */
    s16 f10;            /* 0x10 attack */
    s16 f12;            /* 0x12 defence */
    s16 f14;            /* 0x14 (1..300) */
    s16 f16;            /* 0x16 x 0.1 (1..24) */
    s16 f18;            /* 0x18 x 0.1 (1..24) */
    u8 pad1A[2];
    u8 f1C;             /* 0x1C kind of soldier (func_001C0930's switches) */
    u8 f1D;             /* 0x1D level (func_001C0930) */
    u8 f1E;             /* 0x1E number of soldiers */
    u8 pad1F;
    u16 f20;            /* 0x20 the original record's index (sc_ubase.h D_004C7850) */
    u8 pad22[0x28 - 0x22];
    u32 f28;            /* 0x28 flags */
} T1BFRec; /* 0x2C */

/* the object at a unit's +4 (0x20 bytes; tu_001F5F00.c's T1F5W, tu_001DB650.c's TdbF04) */
typedef struct {
    u8 pad00[2];
    s16 f02;            /* 0x02 */
    s16 f04;            /* 0x04 */
    u16 f06;            /* 0x06 group value (1..1000) */
    u16 f08;            /* 0x08 the unit's kind */
    u8 pad0A[2];
    u8 f0C;             /* 0x0C (0..4, else: func_001C2770's flag bits) */
    u8 pad0D;
    u8 f0E;             /* 0x0E direction (0..3; sc_ubase.c's UbObj.f0E) */
    u8 pad0F;
    u8 f10;             /* 0x10 (func_001C1F90: a byte of the D_004CA8AC table) */
    u8 f11;             /* 0x11 move kind (u->f7B) */
    u8 pad12[2];
    u16 f14;            /* 0x14 the unit's slot (index into D_004E5BE0.unit) */
    u8 f16;             /* 0x16 the unit's side */
    u8 f17;             /* 0x17 */
    u8 f18;             /* 0x18 */
    u8 pad19[0x20 - 0x19];
} T1BFW; /* 0x20 */

/* a unit slot, D_004E5BE0.unit[k] (types.h Unit88, 0x88; tu_001F5F00.c's T1F5U) */
typedef struct T1BFU {
    struct T1BFU *f00;  /* 0x00 group leader */
    T1BFW *f04;         /* 0x04 */
    T1BFRec *f08;       /* 0x08 unit-base record */
    T1BFRec *f0C;       /* 0x0C its original record */
    u32 f10;            /* 0x10 group (index into D_004E5BE0.grp, < 0x70) */
    u32 f14;            /* 0x14 index into D_004E5BE0.e (flag 0x20000) */
    struct T1BFU *f18;  /* 0x18 the unit it fights */
    struct T1BFU *f1C;  /* 0x1C target unit */
    f32 f20;            /* 0x20 direction */
    f32 f24;            /* 0x24 speed */
    T1BFXZ f28;         /* 0x28 x / z point */
    T1BFXZ f30;         /* 0x30 the same, used when flags & 0x20000 */
    T1BFXZ f38;         /* 0x38 goal point */
    UnitCell f40;       /* 0x40 map cell */
    UnitCell f42;       /* 0x42 next cell */
    UnitCell f44;       /* 0x44 goal cell */
    UnitCell f46;       /* 0x46 the map cell in 1000s */
    UnitCell f48;       /* 0x48 the goal cell in 1000s */
    u16 f4A;            /* 0x4A */
    s16 f4C;            /* 0x4C troops (maximum) */
    s16 f4E;            /* 0x4E troops */
    s16 f50;            /* 0x50 */
    s16 f52;            /* 0x52 */
    s16 f54;            /* 0x54 attack */
    s16 f56;            /* 0x56 defence */
    f32 f58;            /* 0x58 attack factor */
    f32 f5C;            /* 0x5C damage factor */
    int f60;            /* 0x60 */
    int f64;            /* 0x64 attack timer */
    int f68;            /* 0x68 */
    int f6C;            /* 0x6C frame of the last update (D_004E2FAC) */
    int f70;            /* 0x70 */
    u8 f74;             /* 0x74 (0..9) */
    u8 pad75[0x78 - 0x75];
    u8 f78;             /* 0x78 kind */
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state */
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C */
    u8 f7D;             /* 0x7D */
    u8 f7E;             /* 0x7E */
    u8 f7F;             /* 0x7F */
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T1BFU; /* 0x88 */

/* the life block of a battle entry (+0x80; tu_001D5740.c's T57Life) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 current */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 */
    s16 f8;             /* 0x88 */
    s16 fA;             /* 0x8A attack (1..1000) */
    s16 fC;             /* 0x8C defence (1..1000) */
    s16 fE;             /* 0x8E (1..300) */
    f32 f10;            /* 0x90 (1..24) */
    f32 f14;            /* 0x94 (1..24) */
} T1BFLife;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
/* the block at an entry's +0x38 (func_001C0930 sets f20 through a pointer to it) */
typedef struct {
    u8 pad00[0xA];
    u8 f0A;             /* 0x42 */
    u8 pad0B[0x20 - 0xB];
    f32 f20;            /* 0x58 rate: 1 / the value, 0 for 0 */
    u8 pad24[0x30 - 0x24];
} T1BFMv;

typedef struct T1BFE {
    struct T1BFE *f00;  /* 0x00 previous soldier of the unit */
    struct T1BFE *f04;  /* 0x04 next */
    struct T1BFE *f08;  /* 0x08 the entry it targets */
    struct T1BFE *f0C;  /* 0x0C grab partner */
    T1BFU *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T1BFXZ f18;         /* 0x18 x / z of its position */
    u8 pad20[0x30 - 0x20];
    T1BFXZ f30;         /* 0x30 */
    T1BFMv f38;         /* 0x38 */
    T1BFRec *f68;       /* 0x68 its record */
    int f6C;            /* 0x6C */
    u8 pad70[4];
    int f74;            /* 0x74 */
    u16 f78;            /* 0x78 */
    u8 f7A;             /* 0x7A kind (func_001C0930: 0..10 by the record's f1C) */
    u8 f7B;             /* 0x7B level (0..19) */
    u8 f7C;             /* 0x7C */
    u8 f7D;             /* 0x7D state */
    u8 f7E;             /* 0x7E */
    u8 f7F;             /* 0x7F */
    T1BFLife f80;       /* 0x80 */
    f32 f98;            /* 0x98 */
    f32 f9C;            /* 0x9C */
    int fA0;            /* 0xA0 */
    s16 fA4;            /* 0xA4 timer */
    u8 fA6;             /* 0xA6 */
    u8 fA7;             /* 0xA7 */
    u8 fA8;             /* 0xA8 */
    u8 fA9;             /* 0xA9 */
    u8 fAA;             /* 0xAA */
    u8 fAB;             /* 0xAB */
    u8 fAC;             /* 0xAC */
    u8 fAD;             /* 0xAD */
    u8 fAE;             /* 0xAE */
    u8 fAF;             /* 0xAF */
    u8 fB0;             /* 0xB0 */
    u8 fB1;             /* 0xB1 */
    u8 fB2;             /* 0xB2 */
    u8 fB3;             /* 0xB3 */
    u8 fB4;             /* 0xB4 */
    u8 fB5;             /* 0xB5 */
    u8 padB6[2];
    u32 fB8;            /* 0xB8 flags (bit 0: used) */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field) */
} T1BFE; /* 0xC0 */

#define T1BF_E(k)   ((T1BFE *)&D_004E5BE0.e[k])
#define T1BF_U(k)   ((T1BFU *)&D_004E5BE0.unit[k])
#define T1BF_EPOOL  ((T1BFE *)D_004FB4C0)   /* the last 15 entries */
#define T1BF_POS(u) (((u)->flags & 0x20000) ? &(u)->f30 : &(u)->f28)

/* the per-side words past the end of types.h's Big4E5BE0 (func_001C1F90 reaches them from
   the block's base register: a cast view; func_001C3350 / func_001C39D0 the flag entries) */
typedef struct {
    u8 pad00000[0x168CC];
    T1BFE *flag[2];     /* 0x168CC (= D_004FC4AC) the two players' flag entries */
    int t[3];           /* 0x168D4 (= 0x4FC4B4) frames to the next new unit, per side */
    int mx[3];          /* 0x168E0 (= D_004FC4C0) the most units a side had */
    int n[3];           /* 0x168EC (= D_004FC4CC) units per side */
} T1BFSide;
#define T1BF_SIDE   ((T1BFSide *)&D_004E5BE0)

/* the game-state words of the three sides (sc_ctrl.c's GsX view of D_004DEAB0) */
typedef struct {
    u8 pad0000[0x44D8];
    int f44D8[3];       /* 0x44D8 a value per side, D_004E2F84 of them set */
    u8 pad44E4[0x4508 - 0x44E4];
    u8 f4508[3];        /* 0x4508 set = the side is left out */
} T1BFGs;
#define T1BF_GS     ((T1BFGs *)&D_004DEAB0)

/* D_0038C9F0 (another unit's .rodata, ModelSugo6.c) seen from 0x780: 3-byte rows; through the
   cast view the 0x780 stays in the load's displacement */
typedef struct {
    u8 pad[0x780];
    u8 r[1][3];
} T1BFSq;
#define T1BF_SQ     ((T1BFSq *)D_0038C9F0)

/* ---- data (all extern) ---- */

extern u8 D_004FB4C0[];         /* .bss: D_004E5BE0.e[0x7A] (15 entries; sc_ctrl.c) */
extern u32 D_004FC480[];        /* .bss: D_004E5BE0 + 0x168A0, the first unit slot to search */
extern u32 D_004FC484[];        /* .bss: the next three words (func_001C3350 / func_001C39D0) */
extern u32 D_004FC488[];
extern u32 D_004FC48C[];
extern int D_004FC4B4[];        /* .bss: = T1BF_SIDE->t, frames to the next new unit, per side */
extern f32 D_004FC4EC[];        /* .bss: the unit size factor (func_001C3DB0) */
extern int D_004FC4F0[];        /* .bss */
extern T1BFE D_004F5940[];      /* = D_004E5BE0.e (a second symbol; ItemModel.c, tu_0020A1F0.c) */
extern Rec6C D_004F2A00[];      /* = D_004E5BE0.grp (a second symbol) */
extern int D_004FC4C0[];        /* .bss: the most units a side had (tu_001F5F00.c) */
extern int D_004FC4CC[];        /* .bss: units per side (tu_001F2180.c) */
extern int D_004FC4D8[];        /* .bss: a timer per player (tu_001D5740.c) */
extern int D_004FC4E0[];        /* .bss: a unit index per player, 0x184 = none (tu_001D5740.c) */
extern s16 D_004E2FCC[];        /* = GS->f451C .. f4522 (tu_001A1EB0.c) */
extern s16 D_004E2FCE[];
extern s16 D_004E2FD0[];
extern s16 D_004E2FD2[];
extern u32 D_004E2F84[];        /* the number of set T1BF_GS->f44D8 values (sc_ctrl.c) */
extern u8 *D_004CA8AC[];        /* sc_ctrl.c: pointer to a byte table */
extern u8 *D_004C7950[];        /* .bss: base of the 32-byte W records (ScenePreBattle.c) */
extern u8 D_004E5C68[];         /* = D_004E5BE0.unit[1] (a second symbol; StateDemo.c) */
extern f32 D_003772B0[];        /* angle table (another unit's .rodata; sc_ubase.c) */
extern u8 D_004E2FBB[];         /* game-state bytes, one per side */
extern u8 D_004E2FBE[];         /* the name id of each side's kind (ScenePreBattle.c) */
extern s16 D_004E2FD6[];        /* = GS->f4526 */
extern T1BFE *D_004FC4AC[];     /* .bss: the flag entries of the two sides (ScenePreBattle.c's
                                   PbFlag *[]) */

/* ---- functions of other units ---- */

void func_00118E30(void *dst, void *src, u32 size);     /* tu_00118670: memcpy */
void func_001659F0(Chara *o, QVec *p);                 /* tu_001652F0 */
void func_0016AF70(Chara *o, Chara *p, int k);          /* tu_00167600.c */
void func_0017FD00(void);
void func_0017FE10(T1BFU *u);
void func_0017FF80(T1BFU *u);
void func_0017FFB0(T1BFU *u, int k);
void func_001808D0(void);
void func_001818A0(void);
T1BFE *func_00181970(void);
void func_00181A00(T1BFE *e);
int func_001905A0(void);                                /* Field.c */
void func_001905B0(void);
int func_00190910(QVec *pos, int k);
void func_001914B0(void *out, void *pos);
void func_00191510(void *xz, void *pos);
void func_00190F10(QVec *out, u32 k);                   /* tu_00190780.c */
u32 func_00190F40(void);                                /* tu_00190780.c */
int func_00164F30(Chara *c, int k);                    /* tu_00164810 (returns 0 / 1; its T165Ch view) */
void func_00165450(Chara *c, u32 kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h); /* tu_001652F0 */
int func_001F80E0(int a);                               /* tu_001F6F20.c */
u8 func_001F97F0(T1BFE *e);                             /* tu_001F6F20.c (T1F6E *) */
u8 func_001F9850(T1BFE *e);                             /* tu_001F6F20.c (T1F6E *) */
void func_0020FE90(T1BFE *e, QVec *p, int k, f32 dir);  /* tu_0020A1F0.c (T20AE *) */
void func_0025C870(Chara *c, u8 k);
void func_0019E2E0(int a);
int func_00182B70(void);                                /* sc_ctrl.c */
int func_0019A780(T1BFW *w, int dir, int x, int z);     /* sc_ubase.c (UbObj *) */
void func_0019B6D0(T1BFW *w, int *id, int a, int b);
Rec6C *func_001DC960(UnitCell *out, int side);          /* tu_001DB650.c (TdbGrp *) */
Rec6C *func_001DCBA0(int first);                        /* tu_001DB650.c */
Rec6C *func_001DCC30(UnitCell *io, int side);           /* tu_001DB650.c */
void func_001DBA80(Rec6C *g, int d, int notify);        /* tu_001DB650.c */
int func_001F8CE0(int id);                              /* tu_001F6F20.c */
void func_001F9970(u8 *c, UnitCell *out);               /* tu_001F6F20.c */
int func_001F9CC0(u8 *c, u8 k);                         /* tu_001F6F20.c */
void func_001F4010(T1BFU *u);                           /* tu_001F2180.c */
int func_001F46B0(T1BFU *u, int a);                     /* tu_001F2180.c */
void func_001F63F0(T1BFU *u);                           /* tu_001F5F00.c */
int func_001F8190(int kind);
void func_001DD720(void);                               /* tu_001DB650.c */
void func_001DD930(Rec6C *g);                           /* tu_001DB650.c */
void func_001F4140(void);                               /* tu_001F2180.c */
f32 func_001F45D0(T1BFU *u, int k);                    /* tu_001F2180.c (T1F2U *) */
void func_001F89F0(T1BFE *e, UnitCell *out);            /* tu_001F6F20.c */
void func_001F9230(u8 k, f32 *out);                    /* tu_001F6F20.c */
int func_001F8FD0(T1BFE *e);                            /* tu_001F6F20.c */
void func_001F9FC0(T1BFU *u);                           /* tu_001F6F20.c */
void func_0020D600(void);                               /* tu_0020A1F0.c */
void func_0020FB30(T1BFE *e, QVec *p);                  /* tu_0020A1F0.c */
u8 *func_0021E060(u8 *c);                               /* tu_0021DBE0 */
u8 *func_001DD9B0(u8 *src);                             /* the load chain (tu_001DB650) */
u8 *func_00180FF0(u8 *src);
u8 *func_00181A80(u8 *src);
u8 *func_001DDAD0(u8 *dst);                             /* the save chain (tu_001DB650) */
u8 *func_001811C0(u8 *dst);
u8 *func_00181BE0(u8 *dst);
void func_00181CC0(void);
void func_001DDC10(void);
void func_00181410(void);
void func_00181420(void);
void func_001DDC20(void);
void func_00181CD0(void);
void func_0031F930(T1BFE *e, QVec *pos, f32 dir);       /* tu_0031EF00.c */
void func_0020FB70(T1BFE *e, T1BFXZ *p);                /* tu_0020A1F0.c (T20AE *, T20AXZ *) */
void func_00165A90(Chara *c);                           /* tu_001652F0 */
void func_001DBC10(Unit88 *u);                          /* tu_001DB650.h (asm) */

/* ---- this unit ---- */

static void func_001C0380(T1BFE *e, T1BFU *u, T1BFRec *r, s16 a, s16 b);
T1BFE *func_001BFC90(T1BFU *t, T1BFE *src);
static void func_001C0880(T1BFE *e);
void func_001C1E70(T1BFW *w, T1BFU *u, Rec6C *g);
static void func_001C0930(T1BFU *u, T1BFE *e, T1BFRec *r, s16 a, s16 b, int k);
void func_001C1470(T1BFU *u);
static void func_001C1F90(void);
void func_001C2770(T1BFW *w, T1BFU *u, int id, u32 f);

/* ---- helpers ---- */

/* the game's LCG on the scratchpad seed (sc_ctrl.c's sc_rand) */
static inline u32 t1bf_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t1bf_unit_ok(T1BFU *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

#define T1BF_MIN(a, b) ((a) > (b) ? (b) : (a))
#define T1BF_MAX(a, b) ((a) > (b) ? (a) : (b))

static inline float t1bf_fmin(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float t1bf_fmax(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* ---- code ---- */

//@ func_001BF8E0 0x1bf8e0
static int func_001BF8E0(void) {
    u32 i;
    int n = 0;
    T1BFE *e = T1BF_EPOOL;
    for (i = 0; i < 15; i++, e++) {
        if (!(e->fB8 & 1)) {
            n++;
        }
    }
    return n;
}

//@ func_001BF920 0x1BF920
static T1BFE *func_001BF920(void) {
    T1BFE *e = T1BF_EPOOL;
    u32 i;
    for (i = 0; i < 15; i++, e++) {
        if (!(e->fB8 & 1)) {
            return e;
        }
    }
    return NULL;
}

//@ func_001BF960 0x1BF960
static T1BFU *func_001BF960(void) {
    u32 i = D_004FC480[0];
    T1BFU *u = T1BF_U(i);
    for (; i < 0x184; i++, u++) {
        if (!(u->flags & 1)) {
            return u;
        }
    }
    return NULL;
}

//@ func_001BF9C0 0x1bf9c0
T1BFU *func_001BF9C0(int side) {
    u32 i;
    u32 n = D_004E5BE0.n;
    u32 r;
    if (n) {
        r = t1bf_rand() % n;
    } else {
        r = 0;
    }
    for (i = 0; i < n; i++) {
        T1BFU *u = (T1BFU *)D_004E5BE0.list[(r + i) % n];
        if (t1bf_unit_ok(u) && !(u->flags & 4) && side == u->f79) {
            return u;
        }
    }
    return NULL;
}

//@ func_001BFAD0 0x1bfad0
void func_001BFAD0(T1BFU **p, T1BFU *src) {
        T1BFU *n;
        T1BFU *u;
        u8 side;
        T1BFW *w;
    u8 *c;
    Rec6C *g;
    int v;
    u = *p;
    if (u == NULL) {
        return;
    }
    c = func_0021E060((u8 *)&u->f40);
    if (c == NULL) {
        return;
    }
    c[1] = 0xFF;
    if (u->f84 & 0x400) {
        u->f84 |= 0x8000;
        return;
    }
    side = src->f79;
    u->f79 = side;
    w = u->f04;
    if (w == NULL) {
        return;
    }
    w->f16 = side;
    w->f08 = src->f78;
    n = func_001BF960();
    if (n == NULL) {
        return;
    }
    func_001C2770(w, n, 0x1E2, 0x42000);
    {
        int k = ++D_004FC4C0[side + 3];
        if (D_004FC4C0[side] < k) {
            D_004FC4C0[side] = k;
        }
    }
    g = &D_004E5BE0.grp[u->f10];
    func_001C1E70(w, n, g);
    g->f34[0] = NULL;
    g->f34[1] = NULL;
    g->f34[2] = NULL;
    g->f34[3] = NULL;
    g->f34[4] = NULL;
    g->flags |= 8;
    g->f50 = 0x708;
    v = w->f06;
    g->f48 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    D_004CA8C0[0] = 1;
}

/* func_001BFC90 (tu_001BF8E0, 0x3C4) - MATCH, batch 288 (study): the parked file's version g with the declarations of pos and g swapped (`u32 f; u32 g; int k; QVec *pos;`): tools/regwhatif.py said swap r37 (pos) / r39 (g), both multi-definition locals that keep declaration order; g's later version (after batch 198's 720-order sweep, which had no g) was never put before pos. Orders 0321 / 3021 / 3201 / 3210 of (f, pos, k, g) match. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001BF8E0.c --variants staging/fixes/tu_001BF8E0__func_001BFC90.c */
//@ func_001BFC90 0x1bfc90
T1BFE *func_001BFC90(T1BFU *t, T1BFE *src) {
    QVec xz;
    T1BFE *e;
    int cell;
    u32 f;
    u32 g;
    int k;
    QVec *pos;
    T1BFRec *r;
    T1BFLife *l;
    Chara *c;
    s16 v;
    f32 d;
    if (src != NULL) {
        pos = &src->f14->f40;
        f = src->fB8 & 0xC;
    } else {
        func_001914B0(&xz, (t->flags & 0x20000) ? &t->f30 : &t->f28);
        pos = &xz;
        f = 0;
    }
    cell = func_00190910(pos, 8);
    if (cell && !f) {
        return NULL;
    }
    e = func_001BF920();
    if (e == NULL) {
        return NULL;
    }
    e->fBC = 0;
    e->fB8 = 0;
    g = 0x401;
    if (src != NULL) {
        k = src->f68->f08;
    } else if (t->f08 != NULL) {
        k = t->f08->f08;
    } else {
        k = 0;
    }
    r = &((T1BFRec *)D_004C7850[0])[k + 0x23C];
    l = &e->f80;
    e->f68 = r;
    v = r->f0C;
    e->f80.f0 = v;
    e->f80.f4 = v;
    e->f80.f2 = v;
    v = r->f0E;
    e->f80.f6 = v;
    l->f8 = T1BF_MAX((s16)MIN(v, 0), 0);
    l->fA = T1BF_MAX(T1BF_MIN(r->f10, 1000), 1);
    l->fC = T1BF_MAX(T1BF_MIN(r->f12, 1000), 1);
    l->fE = T1BF_MAX(T1BF_MIN(r->f14, 300), 1);
    l->f10 = t1bf_fmax(t1bf_fmin(0.1f * r->f16, 24.0f), 1.0f);
    l->f14 = t1bf_fmax(t1bf_fmin(0.1f * r->f18, 24.0f), 1.0f);
    func_001C0880(e);
    e->fBC &= 0xFFF8003F;
    e->f7D = 0;
    c = e->f14;
    func_001659B0(c, t->f79, k);
    d = t->f20;
    c->m.f58 = d;
    c->m.b9C_0 = 0;
    c->f50.y = d;
    func_001659F0(c, pos);
    func_0020FB30(e, pos);
    e->f30 = e->f18;
    if (src != NULL) {
        if (src->fB8 & 0x800) {
            g |= 0x800;
        }
        e->fB8 |= g;
        if (!cell) {
            func_0016AF70(src->f14, c, 1);
        }
    } else {
        if (e->f08 != NULL) {
            e->fBC &= ~2;
        }
        e->f08 = NULL;
        e->fB8 |= 0x401;
    }
    return e;
}

//@ func_001C0060 0x1c0060
int func_001C0060(int side, T1BFE *e) {
    int id;
    T1BFU *u;
    UnitCell c;
    T1BFW w;
    f32 x;
    f32 z;
    s16 v;
    u = func_001BF960();
    if (u == NULL) {
        return 0;
    }
    id = func_001F8FD0(e);
    if ((u32)id >= 0x252) {
        return 0;
    }
    func_001F89F0(e, &c);
    if (!c.x || !c.z) {
        return 0;
    }
    func_00118E30(&w, e->f10->f04, 0x20);
    w.f17 = 1;
    w.f06 = 500;
    z = (int)c.z * 1000.0f + 500.0f;
    x = (int)c.x * 1000.0f + 500.0f;
    v = x / 100.0f;
    w.f11 = 0;
    w.f02 = T1BF_MAX(T1BF_MIN(v, 0x63F), 0);
    v = z / 100.0f;
    w.f04 = T1BF_MAX(T1BF_MIN(v, 0x63F), 0);
    func_001C2770(&w, u, id, 0x200000);
    func_001F9FC0(u);
        D_004FC4D8[side + 2] = u - T1BF_U(0);
        D_004FC4D8[side] = 0x708;
    func_001C1470(u);
    return 1;
}

//@ func_001C02B0 0x1c02b0
void func_001C02B0(T1BFU *u) {
    T1BFE *e = T1BF_E(u->f14);
    T1BFXZ xz;
    func_0017FE10(u);
    func_00191510(&xz, &e->f14->f90);
    u->f30 = xz;
    for (; e != NULL; e = e->f04) {
        T1BFBool has = e->f0C != NULL;
        T1BFE *p = has ? e->f0C : NULL;
        func_00181A00(e);
        if (p != NULL) {
            func_00181A00(p);
        }
    }
    func_0017FF80(u);
}

/* the current life: at least 1, at most the maximum */
#define T1BF_LIFE_CUR(a, b) ((s16)T1BF_MAX((s16)MIN(a, b), 1))

/* sets a battle entry's life block (life, attack, defence, speeds) from its unit and its
   unit-base record */
//@ func_001C0380 0x1c0380
static void func_001C0380(T1BFE *e, T1BFU *u, T1BFRec *r, s16 a, s16 b) {
    T1BFLife *l = &e->f80;
    int max;
    f32 sc;
    f32 m;
    int atk;
    int def;
    s16 hp;
    f32 x;
    f32 y;
    s16 v;
    if (e->fB8 & 0x6C) {
        sc = 1.0f;
    } else {
        sc = func_001F45D0(u, 2);
    }
    if (e->fB8 & 0x80) {
        func_001F9230(u->f7E, &m);
    } else {
        m = 1.0f;
    }
    if (e->fB8 & 0x8000) {
        atk = u->f54;
        def = u->f56;
    } else {
        atk = m * (sc * r->f10);
        def = m * (sc * r->f12);
    }
    hp = r->f14;
    x = 0.1f * r->f16;
    y = 0.1f * r->f18;
    l->f0 = max = a;
    l->f2 = T1BF_MAX((s16)((s16)max < T1BF_LIFE_CUR(a, b) ? max : T1BF_LIFE_CUR(a, b)), 0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
    v = l->f2;
    l->f4 = T1BF_MAX((s16)MIN(l->f0, v), 0);
    v = r->f0E;
    l->f6 = v;
    l->f8 = T1BF_MAX((s16)MIN(v, 0), 0);
    l->fA = T1BF_MAX(T1BF_MIN((s16)atk, 1000), 1);
    l->fC = T1BF_MAX(T1BF_MIN((s16)def, 1000), 1);
    l->fE = T1BF_MAX(T1BF_MIN(hp, 300), 1);
    l->f10 = t1bf_fmax(t1bf_fmin(x, 24.0f), 1.0f);
    l->f14 = t1bf_fmax(t1bf_fmin(y, 24.0f), 1.0f);
}

//@ func_001C0880 0x1C0880
static void func_001C0880(T1BFE *e) {
    e->f98 = 1.0f;
    e->f9C = 1.0f;
    e->fA9 = 0;
    e->fB5 = 0;
    e->fA0 = 0;
    e->fA7 = 0;
    e->fA6 = 0;
    e->fA8 = 0;
    e->fAA = 0;
    e->fAB = 0;
    e->fAC = 0;
    e->fAD = 0;
    e->fAE = 0;
    e->fAF = 0;
    e->fB0 = 0;
    e->fB1 = 0;
    e->fB2 = 0x1A;
    e->fB3 = 1;
    e->fB4 = 0;
    e->fA4 = 0;
    if (e->fB8 & 4) {
        func_0019E2E0(0);
    } else if (e->fB8 & 8) {
        func_0019E2E0(1);
    }
}

/* func_001C0930: matched in batch 201. Sets entry e up as a soldier of unit u from record r:
   its kind (f7A, a jump table for the 0x60 kinds), its level (f7B, 0..19), its character
   (func_00165450) and its place; a flag entry (0x80) is made too. The rate at +0x58 is set
   through a block pointer (`p = &e->f38`: the original stores through `0x20(p)` in both arms);
   q is enum-typed (an int 0 / 1 is if-converted to sltu / xori); the call result of
   func_00190F40 is held in a named local (else the add's operands swap). */
//@ func_001C0930 0x1c0930
static void func_001C0930(T1BFU *u, T1BFE *e, T1BFRec *r, s16 a, s16 b, int k) {
    T1BFXZ xz;
    QVec pos;
    int side = u->f79;
    u32 idx = r - (T1BFRec *)D_004C7850[0];
    int v;
    u8 lv;
    int t;
    int c;
    Chara *o;
    int nm;
    int it;
    int on;
    f32 dir;
    e->f04 = NULL;
    e->f00 = NULL;
    e->f10 = u;
    e->f68 = r;
    if (e->f08 != NULL) {
        e->fBC &= ~2;
    }
    e->f08 = NULL;
    e->f7C = 3;
    v = (D_004E2F70[0] & 8) ? 0 : (e->fB8 & 0x8000) ? 0 : (e->fB8 & 0x260) ? 2 : t1bf_rand() & 1;
    {
        T1BFMv *p = &e->f38;
        f32 f = v;
        e->f38.f0A = 0;
        if (0.0f == f) {
            p->f20 = 0.0f;
        } else {
            p->f20 = 1.0f / f;
        }
    }
    e->f6C = 0;
    e->f74 = -1;
    e->fBC &= 0xFFF8003F;
    e->f7D = 0;
    e->f78 = 0;
    e->f7E = 0;
    e->f7F = k;
    func_001C0880(e);
    func_001C0380(e, u, r, a, b);
    if (e->fB8 & 0x60) {
        switch (e->f68->f1C) {
        case 0xC:
            e->f7A = 5;
            break;
        case 0xD:
            e->f7A = 6;
            break;
        case 0xE:
            e->f7A = 7;
            e->fB8 |= 0x1000;
            break;
        case 0xF:
            e->f7A = 8;
            break;
        case 0x10:
            e->f7A = 9;
            break;
        case 0x11:
            e->f7A = 0xA;
            break;
        default:
            e->f7A = 5;
            break;
        }
    } else {
        switch (e->f68->f1C) {
        case 9:
            e->f7A = 1;
            break;
        case 0xA:
            e->f7A = 2;
            break;
        case 0xB:
            e->f7A = 3;
            break;
        case 1:
            e->fB8 |= 0x1000;
        default:
            e->f7A = 0;
            break;
        }
    }
    if (e->fB8 & 0xC) {
        if ((e->fB8 & 0x10) && (D_004E2F70[0] & 8) && D_004E2DC8[0] < 6) {
            if (e->fB8 & 4) {
                t = T1BF_SQ->r[D_004E2DF0[0]][0];
                c = ((GameState *)&D_004DEAB0)->chara[D_004E2E38[0]].f28;
            } else {
                t = T1BF_SQ->r[D_004E2E38[0]][0];
                c = ((GameState *)&D_004DEAB0)->chara[D_004E2DF0[0]].f28;
            }
            lv = 16 - t + c / 13;
            e->f7B = T1BF_MAX(T1BF_MIN(lv, 19), 0);
        } else {
            e->f7B = 19;
        }
    } else if (e->fB8 & 0x60) {
        lv = (u8)func_001F97F0(e) + 14;
        e->f7B = T1BF_MAX(T1BF_MIN(lv, 19), 0);
    } else if (D_004E2F70[0] & 8) {
        int n = r->f1D;
        u32 w;
        if (u->f04 != NULL) {
            w = ((u8 *)u->f04 - D_004C7950[0]) / 32;
        } else {
            w = -1;
        }
        if ((D_004E2F70[0] & 2) && w < 27) {
            n += T1BF_MIN(D_004E2FD6[0] / 400, 3);
        }
        lv = n;
        e->f7B = T1BF_MAX(T1BF_MIN(lv, 19), 0);
    } else {
        int n = r->f1D;
        int m;
        int d;
        int x;
        if (u->f10 < 0x70) {
            Rec6C *g = &D_004E5BE0.grp[u->f10];
            m = (D_004E2F70[0] & 0xC) ? (((T1BFU *)g->u[0])->f79 == 0 ? 0x15E : 0x28A) : g->f4C;
        } else {
            m = 1;
        }
        x = T1BF_MAX(m - 1, 0);
        if (D_004E18C5[0] == 3) {
            d = x / 250;
        } else {
            d = x / 200 - 2;
        }
        d += D_004E2F98[0] / 3 - 2;
        d = T1BF_MAX(T1BF_MIN(d, 4), -4);
        x = n + d;
        e->f7B = T1BF_MAX(T1BF_MIN((u8)T1BF_MAX(x, 0), 19), 0);
    }
    o = e->f14;
    nm = (r->f28 & 1) ? func_001F80E0(D_004E2FBE[side]) : 0xF;
    if (e->fB8 & 0x60) {
        it = func_001F9850(e);
    } else if ((idx >= 0x28 && idx < 0x1A4) || (idx >= 0x1E1 && idx < 0x239)) {
        it = u->f7F;
    } else {
        it = 0;
    }
    if ((r->f28 & 0x10) || (r->f28 & 0x20)) {
        on = 0;
    } else {
        on = 1;
    }
    func_00165450(o, r->f06, r->f07, r->f09, nm, side, it, on);
    if (e->fB8 & 0xC) {
        func_00164F30(o, 1);
    }
    dir = u->f20;
    o->m.f58 = dir;
    o->m.b9C_0 = 0;
    o->f50.y = dir;
    if (D_004E2F70[0] & 8) {
        xz = *T1BF_POS(u);
    } else if (e->fB8 & 0x60) {
        xz = *T1BF_POS(u);
    } else {
        xz.x = 1000.0f * (int)u->f46.x + 500.0f;
        xz.z = 1000.0f * (int)u->f46.z + 500.0f;
    }
    func_001914B0(&pos, &xz);
    func_0020FE90(e, &pos, 0, dir);
    func_001659F0(o, &pos);
    func_0020FB30(e, &pos);
    e->f30 = e->f18;
    if (e->fB8 & 0x80) {
        func_0025C870(o, u->f7E);
    }
    if (e->fB8 & 0x800) {
        if (func_001BFC90(u, e) == NULL) {
            e->fB8 &= ~0x2800;
        }
    } else if ((e->fB8 & 0x80) && (u->flags & 0x80000) && !(D_004E2F70[0] & 0x10)) {
        if (e->fB8 & 0xC) {
            if (D_004E2F7C[0] != 1) {
                T1BFE *p = func_001BFC90(u, e);
                if (p != NULL) {
                    T1BFBool q;
                    T1BFE **slot;
                    q = (e->fB8 & 4) ? T1BF_FALSE : T1BF_TRUE;
                    {
                        T1BFBool has = e->f0C != NULL;
                        if (!has) {
                            u32 n = func_00190F40();
                            func_00190F10(&pos, n + (q - 2));
                            func_001659F0(p->f14, &pos);
                        }
                    }
                    slot = &D_004FC4AC[q];
                    {
                        T1BFBool has = *slot != NULL;
                        if (has) {
                            (*slot)->fB8 &= 0xFFF9FFFF;
                            (*slot)->fBC &= 0xFEFFFFFF;
                            *slot = NULL;
                        }
                    }
                    p->fB8 |= q == 0 ? 0x20000 : 0x40000;
                    *slot = p;
                }
            }
        } else {
            func_001BFC90(u, e);
        }
    }
}

//@ func_001C1470 0x1c1470
void func_001C1470(T1BFU *u) {
    T1BFE *list[10];
    T1BFRec *rec;
    int n;
    u32 cnt;
    u32 i;
    u32 j;
    s16 life;
    int big;
    T1BFRec *orig;
    int cur;
    s16 max;
    s16 f50;
    int sol;
    int k;
    T1BFE *e;
    if (u->flags & 0x4000) {
        list[0] = func_001BFC90(u, NULL);
        if (list[0] == NULL) {
            return;
        }
    } else {
        if ((u->flags & 0x80000) && func_001BF920() == NULL) {
            return;
        }
        rec = u->f08;
        n = u->f74;
        if ((rec->f28 & 4) && (u32)func_001BF8E0() < n + 1) {
            return;
        }
        cnt = n + 1;
        life = u->f52;
        orig = u->f0C;
        cur = u->f4E;
        max = u->f4C;
        f50 = u->f50;
        sol = u->f08->f1E;
        k = 0;
        if (cur == 0) {
            n = cnt;
        }
        if (cnt > 10) {
            cnt = 10;
        }
        for (i = 0; i < cnt; i++) {
            e = func_00181970();
            if (e == NULL) {
                for (j = 0; j < i; j++) {
                    e = list[j];
                    e->fBC = 0;
                    e->fB8 = 0;
                }
                return;
            }
            list[i] = e;
        }
        for (; i < 10; i++) {
            list[i] = NULL;
        }
        big = 0;
        for (i = 0; i < cnt; i++, k++) {
            u32 f;
            T1BFRec *r;
            s16 a;
            s16 b;
            e = list[i];
            if (e == NULL) {
                break;
            }
            f = 0;
            if (i == 0) {
                if ((s32)cur > 0) {
                    u32 fl;
                    r = rec;
                    b = cur;
                    a = max;
                    fl = u->flags;
                    f |= 0x80;
                    if (fl & 0x400) {
                        f |= 0x200;
                    }
                    if (fl & 0x800) {
                        f |= 0x100000;
                    }
                    if (u->f79 && ((fl & 0x200) || ((fl & 0x400) && (u32)(rec - (T1BFRec *)D_004C7850[0]) < 40))) {
                        f |= 0x80000;
                    }
                    if ((rec->f28 & 0xFC) && cnt >= sol * 4 / 5) {
                        big = 1;
                    }
                } else {
                    r = orig;
                    b = life / n;
                    if (sol > 0) {
                        a = (f50 - max) / sol;
                    } else {
                        a = b;
                    }
                    f |= 0x100;
                }
            } else {
                r = orig;
                b = (life - cur) / n;
                if (sol > 0) {
                    a = (f50 - max) / sol;
                } else {
                    a = b;
                }
            }
            if (u->flags & 0x8000) {
                f |= 0x8000;
            }
            if (u->flags & 0x200000) {
                f |= 0x10000;
            }
            if (r->f28 & 0xFC) {
                if (big) {
                    f |= 0x2000;
                }
                if (r->f28 & 4) {
                    f |= 0x800;
                }
            }
            e->fB8 |= f;
            func_001C0930(u, e, r, a, b, k);
            if (i == 0) {
                e->f04 = list[i + 1];
            } else if (i == cnt - 1) {
                e->f00 = list[i - 1];
            } else {
                e->f00 = list[i - 1];
                e->f04 = list[i + 1];
            }
        }
    }
    func_0017FFB0(u, list[0] - D_004F5940);
}

//@ func_001C19E0 0x1c19e0
void func_001C19E0(T1BFU *u, T1BFE *e) {
    T1BFLife *l;
    int h;
    u32 f = 0x280;
    f |= (u->flags & 0x80) ? 0x20 : 0x40;
    e->fB8 |= f | 0x100000;
    func_001C0930(u, e, u->f08, u->f4C, u->f4E, 0);
    e->fB8 |= 1;
    func_0017FFB0(u, e - D_004F5940);
    if ((D_004E2F70[0] & 4) && D_004E2FD0[0] > 0) {
        l = &e->f80;
        l->f2 = T1BF_MAX((s16)MIN(l->f0, D_004E2FD0[0]), 0);
        if (l->f4 < l->f2) {
            l->f4 = l->f2;
        }
        l->f4 = T1BF_MAX((s16)MIN(l->f0, D_004E2FD0[0]), 0);
        h = D_004E2FD2[0];
        l->f8 = T1BF_MAX((s16)MIN(l->f6, h), 0);
        D_004E2FD0[0] = 0;
        D_004E2FD2[0] = 0;
    }
}

//@ func_001C1C00 0x1c1c00
void func_001C1C00(T1BFU *u, T1BFE *e) {
    T1BFLife *l;
    u32 f = 0x280;
    f |= (u->flags & 0x10) ? 4 : 8;
    if (u->flags & 0x40) {
        f |= 0x10;
    }
    e->fB8 |= f | 0x100000;
    func_001C0930(u, e, u->f08, u->f4C, u->f4E, 0);
    e->fB8 |= 1;
    func_0017FFB0(u, e - D_004F5940);
    if ((D_004E2F70[0] & 4) && D_004E2FCC[0] > 0) {
        s16 a;
        s16 b;
        s16 x;
        l = &e->f80;
        a = MIN(l->f0, D_004E2FCC[0]);
        x = l->f6;
        b = MIN(x, D_004E2FCE[0]);
        l->f2 = T1BF_MAX((s16)MIN(l->f0, a), 0);
        if (l->f4 < l->f2) {
            l->f4 = l->f2;
        }
        l->f4 = T1BF_MAX((s16)MIN(l->f0, a), 0);
        l->f8 = T1BF_MAX((s16)MIN(l->f6, b), 0);
        D_004E2FCC[0] = 0;
        D_004E2FCE[0] = 0;
    }
}

//@ func_001C1E70 0x1C1E70
void func_001C1E70(T1BFW *w, T1BFU *u, Rec6C *g) {
    u32 i;
    if (u->flags & 0x1800) {
        int v;
        func_001DD930(g);
        if (w == NULL) {
            v = 500;
        } else {
            v = w->f06;
        }
        g->f48 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
        g->flags |= 1;
    }
    for (i = 0; i < 13; i++) {
        if (g->u[i] == NULL) {
            g->u[i] = (Unit88 *)u;
            break;
        }
    }
    u->f10 = g - D_004F2A00;
}

/* func_001C1F90 (0x7D4, batch 201; template, 2 runs): each frame of the battle start, a new
   unit for each side whose timer T1BF_SIDE->t ran out, while the side has fewer units than
   its limit (its share of the sides' values T1BF_GS->f44D8 times the most units it had): it
   joins a group found near the side's cell (func_001DCC30) or a new one (func_001DCBA0), is
   made from the group leader's W record (or a fresh one) at a free cell, and the side's
   count and most-units grow. Matching forms: the timer test as a materialised T1BFBool, the
   timer value as product and sum in two statements (`r = 6.0f * (r * r);` then `+ base`: one
   expression fuses to adda / madd), the limit computed in each arm of `i == 0`, and the
   spill slots by declaration order (flag 0xF0, kind 0xE0, n 0xD0: the first declared highest;
   g declared before u for s4 / s3). */
//@ func_001C1F90 0x1c1f90
static void func_001C1F90(void) {
    int id;
    UnitCell c;
    UnitCell d;
    UnitCell b;
    T1BFXZ xz;
    T1BFW tmp;
    int flag;
    u8 kind;
    int n;
    u32 i;
    int total;
    f32 base;
    int cnt;
    int v;
    f32 r;
    int lim;
    Rec6C *g;
    T1BFU *u;
    Rec6C *h;
    T1BFU *lead;
    int join;
    T1BFW *w;
    u8 *p;
    f32 x;
    f32 z;
    s16 s;
    if (D_004E2F70[0] & 0x14000008) {
        return;
    }
    n = D_004E2F84[0];
    total = func_00182B70();
    base = 60.0f * (0.167f * (20 - D_004E2F98[0]));
    for (i = 0; i < n; i++) {
        if (T1BF_GS->f4508[i] != 0) {
            continue;
        }
        {
            T1BFBool due = --T1BF_SIDE->t[i] <= 0;
            if (!due) {
                continue;
            }
        }
        cnt = T1BF_SIDE->n[i];
        v = i >= D_004E2F84[0] ? 0 : T1BF_GS->f44D8[i];
        if (D_004E2F70[0] & 4) {
            T1BF_SIDE->t[i] = 1;
            lim = T1BF_SIDE->mx[i];
        } else {
            v *= n;
            r = 10.0f - (f32)(v * 5) / total;
            r = 6.0f * (r * r);
            T1BF_SIDE->t[i] = r + base;
            r = (f32)v / total;
            if (i == 0) {
                r = t1bf_fmax(t1bf_fmin(r, 1.4f), 0.4f) / 1.4f;
                lim = r * T1BF_SIDE->mx[i];
            } else {
                r = t1bf_fmax(t1bf_fmin(r, 1.0f), 0.4f);
                lim = r * T1BF_SIDE->mx[i];
            }
        }
        if (cnt >= lim) {
            continue;
        }
        u = func_001BF960();
        if (u == NULL) {
            continue;
        }
        g = func_001DCC30(&c, i);
        if (g == NULL) {
            if (D_004E2F70[0] & 4) {
                continue;
            }
            if (cnt > lim * 4 / 5) {
                continue;
            }
            g = func_001DCBA0(0);
            if (g == NULL) {
                continue;
            }
            h = func_001DC960(&c, i);
            if (h == NULL) {
                continue;
            }
            func_001DD930(g);
            lead = (T1BFU *)h->u[0];
            flag = 0x1000;
            join = 0;
            w = NULL;
        } else {
            lead = (T1BFU *)g->u[0];
            flag = 0;
            join = 1;
            w = lead->f04;
        }
        if (!func_001F9CC0((u8 *)&c, i)) {
            continue;
        }
        if (!(D_004E2F70[0] & 4)) {
            p = func_0021E060((u8 *)&c);
            if (p != NULL) {
                z = (int)p[3] * 1000.0f + 500.0f;
                x = (int)p[2] * 1000.0f + 500.0f;
                d.x = (int)x / 5000;
                d.z = (int)z / 5000;
                if (!func_001F9CC0((u8 *)&d, i)) {
                    continue;
                }
            }
        }
        if (w == NULL) {
            w = &tmp;
            tmp.f08 = lead->f78;
            tmp.f16 = i;
            tmp.f0E = t1bf_rand() & 3;
            tmp.f10 = D_004CA8AC[0][i + 0x5F];
            tmp.f17 = 1;
        } else {
            func_00118E30(&tmp, w, 0x20);
            w->f17 = 0;
            join = 0;
            kind = lead->f7B;
        }
        func_001F9970((u8 *)&c, &b);
        z = (int)b.z * 1000.0f + 500.0f;
        x = (int)b.x * 1000.0f + 500.0f;
        s = x / 100.0f;
        w->f02 = T1BF_MAX(T1BF_MIN(s, 0x63F), 0);
        s = z / 100.0f;
        w->f04 = T1BF_MAX(T1BF_MIN(s, 0x63F), 0);
        w->f11 = 0;
        w->f06 = 500;
        func_0019B6D0(w, &id, 1, 1);
        if (!func_001F8CE0(id)) {
            continue;
        }
        func_001C2770(w, u, id, flag);
        if (w != &tmp) {
            func_00118E30(w, &tmp, 0x20);
            if (kind == 3 || kind == 4) {
                xz = lead->f38;
                func_0019A780(&tmp, t1bf_rand() % 12, (s16)(xz.x / 100.0f), (s16)(xz.z / 100.0f));
                xz.x = 100.0f * tmp.f02;
                xz.z = 100.0f * tmp.f04;
                u->f38 = xz;
                u->f84 |= 0x10;
            }
        }
        if (join) {
            u->f00 = lead;
        }
        {
            int k = ++T1BF_SIDE->n[i];
            if (T1BF_SIDE->mx[i] < k) {
                T1BF_SIDE->mx[i] = k;
            }
        }
        func_001C1E70(w, u, g);
        func_001DBA80(g, 4, 0);
        func_001F9FC0(u);
    }
}

/* sets up a unit from its W record and its unit-base record (links, flags, direction, troops,
   move kind, cells) */
//@ func_001C2770 0x1c2770
void func_001C2770(T1BFW *w, T1BFU *u, int id, u32 f) {
    UnitCell cell;
    UnitCell cell2;
    T1BFXZ pos;
    int kind = w->f08;
    u8 side = w->f16;
    T1BFRec *r;
    u8 c;
    u8 st;
    int n;
    s16 hp;
    f32 sc;
    f32 a;
    s16 v;
    u8 *p;
    f32 x;
    f32 z;
    u32 k;
    f |= 1;
    if (f & 8) {
        u->f00 = NULL;
        w->f14 = u - T1BF_U(0);
        c = w->f0C;
        switch (w->f0C) {
        case 0:
            f |= 0x200;
        case 1:
        case 2:
        case 3:
            f |= 0x400;
        case 4:
            f |= 0x800;
            break;
        default:
            f |= 0x1000;
            break;
        }
        if (w->f0C == 0 && side != 0) {
            st = 3;
        } else {
            st = 0;
        }
    } else {
        T1BFBool tmp = w->f17 != 0;
        if (tmp) {
            u->f00 = NULL;
        } else {
            u->f00 = T1BF_U(w->f14);
        }
        c = 6;
        st = 0;
    }
    r = (T1BFRec *)&(*(UBaseRec *(*)[1])D_004C7850)[0][id];
    u->f84 = 0;
    u->flags = 0;
    u->flags |= f;
    u->f7C = c;
    u->f7E = st;
    u->f08 = r;
    u->f0C = (T1BFRec *)&(*(UBaseRec *(*)[1])D_004C7850)[0][r->f20];
    {
        T1BFBool tmp = w->f17 != 0;
        if (tmp) {
            u->f04 = NULL;
        } else {
            u->f04 = w;
        }
    }
    u->f18 = NULL;
    u->f84 |= 0x10;
    u->f1C = NULL;
    u->f84 |= 0x10;
    if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
        k = ((u8 *)w - D_004C7950[0]) / 32;
        if (k < 27) {
            u->f18 = T1BF_U(0);
            u->f84 |= 0x10;
            u->f1C = T1BF_U(0);
            u->f84 |= 0x10;
        } else if (k >= 27 && k < 54) {
            u->f18 = (T1BFU *)D_004E5C68;
            u->f84 |= 0x10;
            u->f1C = (T1BFU *)D_004E5C68;
            u->f84 |= 0x10;
        }
    }
    a = D_003772B0[w->f0E];
    u->f20 = wrap_h(a);
    u->f24 = t1bf_fmax(t1bf_fmin(10.0f, 20.0f), 1.0f);
    u->f10 = 0x70;
    u->f14 = 0x8F;
    n = ((*(u32 (*)[1])D_004E2F70)[0] & 8) ? (D_004E2DC8[0] == 0 ? r->f1E : 0) : r->f1E;
    u->f4A = 0x184;
    if (u->flags & 0x1B0) {
        u->f74 = 0;
    } else {
        u->f74 = T1BF_MIN((u8)n, 9);
    }
    if (u->flags & 0x1B0) {
        sc = 1.0f;
    } else {
        sc = func_001F45D0(u, 1);
    }
    hp = func_001F46B0(u, 1);
    u->f4C = T1BF_MAX(T1BF_MIN(hp, 1000), 0);
    u->f4E = T1BF_MAX((s16)T1BF_MIN(hp, u->f4C), 0);
    {
        s16 t = func_001F46B0(u, 0);
        v = hp + t * n;
    }
    u->f50 = T1BF_MAX(T1BF_MIN(v, 10000), 0);
    u->f52 = T1BF_MAX((s16)T1BF_MIN(v, u->f50), 0);
    v = sc * r->f10;
    u->f54 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    v = sc * r->f12;
    u->f56 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    u->f5C = 1.0f;
    u->f58 = 1.0f;
    u->f60 = 0;
    u->f64 = 0;
    u->f68 = 0;
    u->f6C = D_004E2FAC[0];
    u->f78 = kind;
    u->f79 = side;
    u->f7A = 0;
    if (id == 0x1E4 || id == 0x1E6) {
        u->f7B = 5;
    } else if (id == 0x1E2) {
        u->f7B = 4;
        u->f38 = *T1BF_POS(u);
        u->f84 |= 0x10;
    } else {
        c = w->f11;
        u->f7B = c;
        switch (c) {
        case 3:
        case 4:
            u->f38 = *T1BF_POS(u);
            u->f84 |= 0x10;
            break;
        }
    }
    switch (r->f09) {
    case 0x7D:
        c = 2;
        break;
    case 0x7E:
        c = 3;
        break;
    default:
        c = (u->flags & 0x81800) ? 4 : 1;
        break;
    }
    u->f7D = c;
    if ((*(u32 (*)[1])D_004E2F70)[0] & 4) {
        c = D_004E2FBB[side];
    } else if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
        c = t1bf_rand() % 10;
    } else {
        c = func_001F8190(kind);
    }
    u->f7F = c;
    x = 100.0f * w->f02;
    z = 100.0f * w->f04;
    pos.x = x;
    pos.z = z;
    cell.x = (int)x / 5000;
    cell.z = (int)z / 5000;
    cell2.x = (int)x / 1000;
    cell2.z = (int)z / 1000;
    if (u->flags & 0x2000) {
        p = func_0021E060((u8 *)&cell);
        if (p != NULL) {
            x = (int)p[2] * 1000.0f + 500.0f;
            z = (int)p[3] * 1000.0f + 500.0f;
            pos.x = x;
            pos.z = z;
            cell.x = (int)x / 5000;
            cell.z = (int)z / 5000;
            cell2.x = (int)x / 1000;
            cell2.z = (int)z / 1000;
        }
    }
    u->f28 = pos;
    u->f30 = pos;
    u->f40.w = cell.w;
    u->f42.x = 0;
    u->f42.z = 0;
    u->f46.w = cell2.w;
    switch (u->f7B) {
    case 3:
    case 4:
        u->f38 = pos;
        u->f84 |= 0x10;
        u->f44.w = cell.w;
        u->f48.w = cell2.w;
        u->f84 |= 0x100000;
        break;
    default:
        u->f38.x = 0;
        u->f38.z = 0;
        u->f84 |= 0x10;
        u->f44.x = 0;
        u->f44.z = 0;
        u->f48.x = 0;
        u->f48.z = 0;
        break;
    }
    switch (r - (T1BFRec *)(*(UBaseRec *(*)[1])D_004C7850)[0]) {
    case 0xD:
    case 0x1A:
    case 0x1B:
        u->f70 = 1;
        break;
    default:
        u->f70 = 0;
        break;
    }
    if (u->flags & 0x400000) {
        func_001F63F0(u);
    }
    func_001F4010(u);
}

//@ func_001C3260 0x1c3260
void func_001C3260(int on, f32 x) {
    if (on) {
        f32 c = SPR(f32, 0x16C);
        if (c > x) {
            x = t1bf_fmax(x, c - 50.0f);
        } else if (c < x) {
            x = t1bf_fmin(x, c + 50.0f);
        }
    }
    SPR(f32, 0x16C) = x;
    SPR(f32, 0x170) = x * x;
}

//@ func_001C32D0 0x1C32D0
int func_001C32D0(int a, int b, int c, int *d) {
    *d = 1;
    return 0;
}

//@ func_001C32E0 0x1C32E0
void func_001C32E0(void) {
    func_001808D0();
    func_0020D600();
    func_001F4140();
    func_001818A0();
    func_0017FD00();
    func_001DD720();
    func_001C1F90();
    if (func_001905A0()) {
        func_001905B0();
    }
}

/* the load of the pool (the reverse of func_001C39D0): the slot pointers, the list, its
   count, then per player the flag entry - a = 0 makes it again from a template on the stack
   (func_001BFC90) at the saved place and turn, with the record D_004C7850[0][0x24E + i] of
   kind k - 0x23C, grabbed (func_0016AF70) or set as the side's flag entry; the per-side
   counters; with a = 0 the escort entry is put back at its place, the units 2 and 3 of a
   finished duel are taken away and every unit is updated (func_001F9FC0).
   The source pointer is set in four statements (one statement of nested calls keeps a in
   s1 and src in s0: 83.7%); the kind byte through the u8 local v set before the flag test
   (98.1% without: the subtraction after the test); y = rot.y after func_001659F0 (the
   store of 0x54 below the call); (int) i in the indexes (no strength-reduced pointers)
   (batch 210, staging/tu_001C3350.c) */
//@ func_001C3350 0x1C3350
void func_001C3350(int a)
{
    u8 *src;
    u32 i;
    T1BFE *e;
    int k;
    int h;
    int g;
    T1BFXZ xz;
    T1BFU tmp;
    QVec pos;
    QVec rot;

    src = func_003525B0(2);
    src = func_001DD9B0(src);
    src = func_00180FF0(src);
    src = func_00181A80(src);
    func_00118E30(D_004FC480, src, 4);
    func_00118E30(D_004FC484, src + 4, 4);
    func_00118E30(D_004FC488, src + 8, 4);
    func_00118E30(D_004FC48C, src + 0xC, 4);
    src += 0x10;
    for (i = 0; i < D_004E5BE0.n; i++) {
        func_00118E30(&k, src, 4);
        D_004E5BE0.list[i] = &D_004E5BE0.unit[k];
        src += 4;
    }
    for (; i < 6; i++) {
        src += 4;
    }
    func_00118E30(&D_004E5BE0.n, src, 4);
    src += 4;
    for (i = 0; i < 2; i++) {
        func_00118E30(&k, src, 4);
        if (k != -1) {
            func_00118E30(&g, src + 4, 4);
            func_00118E30(&h, src + 8, 4);
            func_00118E30(&pos, src + 0xC, 0x10);
            func_00118E30(&rot, src + 0x1C, 0x10);
            src += 0x2C;
            if (a == 0) {
                func_00191510(&xz, &pos);
                tmp.f28.x = xz.x;
                tmp.f28.z = xz.z;
                tmp.f30.x = xz.x;
                tmp.f30.z = xz.z;
                tmp.f20 = wrap_h(rot.y);
                tmp.f79 = 0;
                tmp.f84 = 0;
                tmp.flags = 0;
                {
                    T1BFRec *r = (T1BFRec *)&D_004C7850[0][(int)i + 0x24E];
                    u8 v;

                    r->f28 |= 0x80000000;
                    v = k - 0x23C;
                    if (r->f28 & 0x80000000) {
                        r->f08 = v;
                    }
                    r->f28 &= ~0x80000000;
                    tmp.f08 = r;
                }
                e = func_001BFC90(&tmp, NULL);
                e->f30 = *T1BF_POS(&tmp);
                if (g) {
                    func_0016AF70(&D_00484350[(int)i], e->f14, 1);
                } else {
                    T1BFE **p = &T1BF_SIDE->flag[(int)i];

                    if ((T1BFBool)(*p != NULL)) {
                        (*p)->fB8 &= ~0x60000;
                        (*p)->fBC &= ~0x1000000;
                        *p = NULL;
                    }
                    e->fB8 |= (i == 0) ? 0x20000 : 0x40000;
                    *p = e;
                }
                if (h) {
                    T1BFE *q = T1BF_E(i);

                    e->fBC |= 0x1000000;
                    if (e->f08 != q) {
                        e->fBC &= ~2;
                    }
                    e->f08 = q;
                }
            }
        } else {
            src += 0x2C;
        }
    }
    func_00118E30(D_004FC4B4, src, 0xC);
    func_00118E30(D_004FC4C0, src + 0xC, 0xC);
    func_00118E30(D_004FC4CC, src + 0x18, 0xC);
    func_00118E30(D_004FC4D8, src + 0x24, 8);
    func_00118E30(D_004FC4E0, src + 0x2C, 8);
    if (a != 0) {
        return;
    }
    func_00118E30(&k, src + 0x34, 4);
    if (k != -1) {
        T1BFU *u = T1BF_U(k);

        func_001C1470(u);
        e = T1BF_E(u->f14);
        func_00118E30(&pos, src + 0x38, 0x10);
        func_00118E30(&rot, src + 0x48, 0x10);
        if (u->f84 & 0x40000) {
            func_0031F930(e, &pos, rot.y);
            func_0020FB30(e, &pos);
        } else {
            Chara *c = e->f14;
            f32 y;

            func_001659F0(c, &pos);
            y = rot.y;
            c->m.f58 = y;
            c->m.b9C_0 = 0;
            c->f50.y = y;
            func_0020FB70(e, &u->f38);
        }
        func_00191510(&xz, &pos);
        e->f30 = xz;
        u->f28 = xz;
        u->f30 = xz;
        e->fBC &= ~0x10000A;
        e->fBC |= 4;
    }
    for (i = 0; i < 2; i++) {
        Unit88 *v = &D_004E5BE0.unit[(int)i + 2];

        if ((v->flags & 1) && (v->flags & 6)) {
            e = T1BF_E((int)i + 2);
            func_00165A90(e->f14);
            func_001DBC10(v);
            func_001F5C10(v);
            e->fBC = 0;
            e->fB8 = 0;
        }
    }
    {
        Unit88 *v = D_004E5BE0.unit;

        for (i = 0; i < 0x184; i++, v++) {
            func_001F9FC0((T1BFU *)v);
        }
    }
}

/* the save of the pool: the slot pointers, the list (6 slots), its count, the two players'
   flag entries (record, grabbed, flag 0x1000000, position, rotation; -1 for none), the
   per-side counters, then the first entry of the second pool part that is used, not gone
   and has flag 0x8000 (its unit, position and rotation; -1 for none); an entry of the
   save-function table D_0039A270 */
//@ func_001C39D0 0x1C39D0
u8 *func_001C39D0(u8 *dst)
{
    u32 i;
    T1BFE *e;
    int k;
    int f;

    dst = func_00181BE0(func_001811C0(func_001DDAD0(dst)));
    func_00118E30(dst, D_004FC480, 4);
    func_00118E30(dst + 4, D_004FC484, 4);
    func_00118E30(dst + 8, D_004FC488, 4);
    func_00118E30(dst + 0xC, D_004FC48C, 4);
    dst += 0x10;
    for (i = 0; i < D_004E5BE0.n; i++) {
        k = D_004E5BE0.list[i] - D_004E5BE0.unit;
        func_00118E30(dst, &k, 4);
        dst += 4;
    }
    for (; i < 6; i++) {
        dst += 4;
    }
    func_00118E30(dst, &D_004E5BE0.n, 4);
    dst += 4;
    /* `(int)i` keeps the index out of strength reduction (the base is computed in each pass);
       the test through the enum materialises `sltu; beqz` (plain `e != NULL`: one `beqz`) */
    for (i = 0; i < 2; i++) {
        e = T1BF_SIDE->flag[(int)i];
        if ((T1BFBool)(e != NULL)) {
            k = (UBaseRec *)e->f68 - D_004C7850[0];
            func_00118E30(dst, &k, 4);
            f = e->f0C != NULL;
            func_00118E30(dst + 4, &f, 4);
            f = e->fBC & 0x1000000;
            func_00118E30(dst + 8, &f, 4);
            func_00118E30(dst + 0xC, &e->f14->f90, 0x10);
            func_00118E30(dst + 0x1C, &e->f14->f50, 0x10);
            dst += 0x2C;
        } else {
            k = -1;
            func_00118E30(dst, &k, 4);
            dst += 0x2C;
        }
    }
    func_00118E30(dst, D_004FC4B4, 0xC);
    func_00118E30(dst + 0xC, D_004FC4C0, 0xC);
    func_00118E30(dst + 0x18, D_004FC4CC, 0xC);
    func_00118E30(dst + 0x24, D_004FC4D8, 8);
    func_00118E30(dst + 0x2C, D_004FC4E0, 8);
    for (i = 0, e = T1BF_E(4); i < 0x8F; i++, e++) {
        if ((e->fB8 & 1) && !(e->fB8 & 2) && (e->fB8 & 0x8000)) {
            break;
        }
    }
    if (i < 0x8F) {
        k = (Unit88 *)e->f10 - D_004E5BE0.unit;
        func_00118E30(dst + 0x34, &k, 4);
        func_00118E30(dst + 0x38, &e->f14->f40, 0x10);
        func_00118E30(dst + 0x48, &e->f14->f50, 0x10);
        dst += 0x58;
    } else {
        k = -1;
        func_00118E30(dst + 0x34, &k, 4);
        dst += 0x58;
    }
    return dst;
}

/* the pool's end */
//@ func_001C3D80 0x1C3D80
void func_001C3D80(void)
{
    func_00181CC0();
    func_001DDC10();
    func_00181410();
}

/* the stage list of chapter s (D_00378680 + 0x1400, 14-byte rows: up to six stages below
   0x54, the last stage at 6; SceneStageSel.c reads the same rows): the place of stage k in
   it, -1 when it is not there. The returns of the inline give the original's `bne; nop;
   b` (a `goto` out of the loop: one `beq`) */
static inline int t1bf_find(int k, int s) {
    u8 *tb = D_00378680 + s * 14 + 0x1400;
    int i;

    for (i = 0; i < 6; i++) {
        if (tb[i] >= 0x54) {
            break;
        }
        if (tb[i] == k) {
            return i;
        }
    }
    if (tb[6] == k) {
        return i;
    }
    return -1;
}

/* the pool's start: clear it, the view distance 7500, the entry limit SPR 0x164 (0x8F, less
   by the difficulty D_004E18C5) and the unit size factor D_004FC4EC */
/* opt_rebuildconditionals off (batch 210's pragma sweep; without it 95.0%: the stage
   search's k / i in a1 / a2 instead of a3 / a1, whatever the declarations and inline forms) */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001C3DB0 0x1C3DB0
void func_001C3DB0(void)
{
    f32 f;

    func_00181420();
    func_001DDC20();
    func_00181CD0();
    func_001C3260(0, 7500.0f);
    D_004E5BE0.n = 0;
    D_004FC4AC[0] = NULL;
    D_004FC4D8[0] = 0;
    D_004FC4E0[0] = 0x184;
    D_004FC4AC[1] = NULL;
    D_004FC4D8[1] = 0;
    D_004FC4E0[1] = 0x184;
    D_004FC4E0[2] = 0x184;
    D_004FC4B4[0] = 0;
    D_004FC4C0[0] = 0;
    D_004FC4B4[1] = 0;
    D_004FC4C0[1] = 0;
    D_004FC4B4[2] = 0;
    D_004FC4C0[2] = 0;
    if (D_004E2F70[0] & 4) {
        SPR(int, 0x164) = 0x8F;
        f = t1bf_fmin(5.0f, 1.0f + 0.01f * t1bf_fmax(0.0f, (f32)(D_004E2FA8[0] - 60)));
    } else if (D_004E2F70[0] & 8) {
        SPR(int, 0x164) = 0x8F;
        f = 1.0f;
    } else {
        switch (D_004E18C5[0]) {
        case 0:
            SPR(int, 0x164) = 0x23;
            f = 0.5f;
            break;
        case 1:
            SPR(int, 0x164) = 0x2F;
            f = 1.0f;
            break;
        case 2:
            SPR(int, 0x164) = 0x47;
            f = 1.0f;
            break;
        case 3: {
            f32 x;
            int k;
            int s;

            SPR(int, 0x164) = 0x8F;
            if (D_004E2DC0[0] == 0) {
                s = D_004E2DC4[0];
                k = stg_cur();
                x = 1.0f + (f32)t1bf_find(k, s);
            } else {
                x = (f32)D_004E2F94[0];
            }
            /* its own statement: no madd */
            x = x * 0.5f;
            f = t1bf_fmax(1.0f, 1.0f + x);
            break;
        }
        default:
            SPR(int, 0x164) = 0x8F;
            f = 1.0f;
            break;
        }
    }
    D_004FC4EC[0] = f;
    D_004FC4F0[0] = 1;
}
#pragma pop
