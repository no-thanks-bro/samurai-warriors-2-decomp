/* tu_001DEA00: 0x1DEA00-0x1E2F60 (80 functions). Written from scratch in staging (batch 144),
   promoted in batch 143 (docs/notes/batch144.md, docs/notes/batch143.md).
   The battle's event scripts: two script states (TdeScr, 0x60; tu_001DDC50.c's TdcSide,
   D_00581DA0[2]) run the command list of an event block side by side (side index
   D_0039C5C0 = 0 / 1). A command is a word "next offset" from the block start, a class byte,
   an opcode byte, the argument count n, n argument kinds (stream a), the offset of the
   values, then n more kinds (stream b); func_001DE8F0 (tu_001DE8B0) reads one typed
   argument. func_001E2600 runs every command whose start time (func_001DE990) has come,
   func_001E2020 dispatches a command by class (.data D_00368FD0), each class by opcode
   (D_00368EA0, D_00368FA0, D_00369000, D_00369018, D_00369028, D_00369040; tu_001E2F60's
   func_001EA2D0 / func_001EA320 are two more classes).
   The side's camera (TdeCam, 0x240 = MotionManager.c's MmCam) D_00581E90[side] is moved by
   the event camera keys (func_001DF190) or the script commands; a 16-slot effect list per
   side (TdeFx, 0x30) is allocated from the event heap (func_001DF480).

   Data of this unit (all extern):
     .bss    0x581E60  D_00581E60[2]   a point per side (func_001DF460; StgAmbient.c)
             0x581E80  D_00581E80 .. 8C the saved ambient colour (func_00221300 / 1330)
             0x581E90  D_00581E90[2]   the cameras (TdeCam; ev_config.c's D_0058D380 points at it)
             0x582310  D_00582310[3]   a point, its velocity and acceleration (func_001DF6F0)
             0x582340  D_00582340[2]   the event play records (TdeEv; tu_001DDC50.c TdcEv,
                                       tu_001E2F60.c E2Ev)
     .sbss   0x39C5B0 / B4 / B8[2] / C4 (D_0039C5C0 is in types.h)
     .data   0x368EA0 .. 0x369060      the handler tables, D_00368EC0 (effect ids),
                                       D_00368F60 (effect flags)
     .rodata 0x37AF50 .. 0x37AFA0      jtbl of func_001E1CC0 and func_001E2AB0's three format
                                       strings, all from this file's C */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, D_0039C5C0, D_0039C4C0, D_0039C650, D_004E2DC0, Info64 D_004C7844, func_00118BC0, func_00191550 */
#include "vu0.h"
#include "effect.h"         /* func_001CEB30, func_001CF060, func_001CF1F0, func_001CF320, func_001CF4E0, func_001CFAC0 */
#include "MotionManager.h"  /* MmCam, func_00179EC0, func_0017A020, func_0017A1F0, func_001799A0 */
#include "Stage.h"          /* func_00193B30, func_00193780, func_00196080, func_00196100 */
#include "StgTexture.h"     /* func_001FCB90, func_001FCC90 */
#include "DistantView.h"    /* func_0023B120, func_0023B820 */
#include "SecretsScene.h"   /* func_001FA700 */
#include "ObjAction.h"      /* func_002BB340 */
#include "font.h"           /* D_0047C0C0 / C4, func_001475B0 */
#include "tu_00258A10.h"    /* func_0025CB60 */
#include "tu_001E2F60.h"    /* func_001E9210 */
#include "tu_00342260.h"    /* func_003435A0 / 0x343660 (batch 173) */

/* ---- types ---- */

/* an effect record of effect.c (f38: 8 = end) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 */
} TdeEff;

/* the script state of a side (0x60; tu_001DDC50.c's TdcSide, tu_001E2F60.c's E2Scr) */
typedef struct {
    u32 f00;            /* 0x00 flags: 1 = running, 2 = no pad skip, 4, 0x20 = point fixed */
    u8 *f04;            /* 0x04 the event block */
    u8 *f08;            /* 0x08 the current command */
    u8 *f0C;            /* 0x0C argument values */
    u8 *f10;            /* 0x10 argument kinds, stream a */
    u8 *f14;            /* 0x14 stream b */
    u32 f18;            /* 0x18 the value a condition word is tested against */
    u8 *f1C;            /* 0x1C the running event camera entry */
    u8 *f20;            /* 0x20 text (func_001E2D50) */
    u8 *f24;            /* 0x24 text */
    u8 pad28[4];
    f32 f2C;            /* 0x2C an angle */
    QVec f30;           /* 0x30 a position */
    f32 f40;            /* 0x40 the script time */
    f32 f44;            /* 0x44 the event camera time */
    f32 f48;            /* 0x48 the end time */
    int f4C;            /* 0x4C (tu_001DDC50.c) */
    u8 f50;             /* 0x50 condition mode: 0 = any bit, 1 = equal */
    u8 f51;             /* 0x51 condition result */
    u8 pad52[0xE];
} TdeScr;

/* a camera (MotionManager.c's MmCam, 0x240) */
typedef struct {
    u8 pad000[0x1C0];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x30];
    f32 f210;           /* 0x210 */
    f32 f214;           /* 0x214 */
    u8 pad218[8];
    f32 f220;           /* 0x220 roll */
    f32 f224;           /* 0x224 field of view */
    u8 pad228[0x18];
} TdeCam;

/* an event's play record, D_00582340[side] (0x174) */
typedef struct {
    u32 f00[8];         /* 0x00 the values of the random commands, in order */
    int f20;            /* 0x20 the next one */
    u32 f24[16];        /* 0x24 the script's f4C values recorded at its start (func_001E21E0) */
    int f64;            /* 0x64 their number */
    u8 pad68[0x174 - 0x68];
} TdeEv;

/* an effect slot, D_0039C5B8[side][16] (0x30) */
typedef struct {
    QVec pos;           /* 0x00 */
    u8 *f10;            /* 0x10 an object with its position at 0x30 (kind 2) */
    TdeEff *f14;        /* 0x14 */
    TdeEff *f18;        /* 0x18 */
    TdeEff *f1C;        /* 0x1C */
    f32 f20;            /* 0x20 time left */
    u16 f24;            /* 0x24 id */
    u8 f26;             /* 0x26 used */
    u8 f27;             /* 0x27 kind */
    u8 pad28[8];
} TdeFx;

/* the event camera of tu_00161620.c (T161Ev; tu_00147B30's T147Anm, 0x20): func_00147D80
   interpolates key t of the list */
typedef struct {
    u8 pad0[8];
    int n;              /* 0x8 the number of keys */
} TdeKeys;
typedef struct {
    TdeKeys *keys;      /* 0x00 */
    u8 pad04[0xC];
    QVec f10;           /* 0x10 */
} TdeEvCam;
typedef struct {
    f32 eye[3];         /* 0x00 */
    f32 at[3];          /* 0x0C */
    f32 fov;            /* 0x18 */
    f32 roll;           /* 0x1C */
} TdeKey;

typedef void (*TdeCmd)(TdeScr *s);

/* ---- data (all extern) ---- */

extern QVec D_00581E60[2];          /* .bss a point per side (func_001DF460) */
extern f32 D_00581E80[];            /* .bss the saved ambient colour */
extern f32 D_00581E84[];
extern f32 D_00581E88[];
extern f32 D_00581E8C[];
extern TdeCam D_00581E90[2];        /* .bss the side cameras */
extern QVec D_00582310[3];          /* .bss point, velocity, acceleration */
extern TdeEv D_00582340[2];         /* .bss */
extern void *D_0039C5B0;            /* .sbss the camera before the event */
extern u8 D_0039C5B4;               /* .sbss the effect mode before the event */
extern TdeFx *D_0039C5B8[2];        /* .sbss the effect slots of each side */
extern void *D_0039C5C4;            /* .sbss */
extern int D_0039C564;              /* .sbss effect.c's mode */
extern f32 D_0039C0E4;              /* .sdata (ModelManager.c) */
extern TdeCmd D_00368EA0[];         /* .data class 0 handlers */
extern u16 D_00368EC0[];            /* .data effect ids */
extern u32 D_00368F60[];            /* .data effect flags */
extern TdeCmd D_00368FA0[];         /* .data class 1 handlers */
extern TdeCmd D_00368FD0[];         /* .data the classes */
extern TdeCmd D_00369000[];         /* .data class 3 handlers */
extern TdeCmd D_00369018[];         /* .data */
extern TdeCmd D_00369028[];         /* .data the conditions */
extern TdeCmd D_00369040[];         /* .data */
extern void *D_0057E1C0[];          /* .bss effect.c's resources */
extern QVec D_0058D360[];           /* .bss ev_config.c's D_0058D360: a point per side first */
extern TdeCam *D_0058D380[];        /* .bss ev_config.c's D_0058D360.f020 (= D_00581E90) */
extern int D_0058D678[];            /* .bss ev_config.c's D_0058D360.f318: the second event */
extern u8 D_0058D682[];             /* .bss ev_config.c's D_0058D360.f322 */
extern u8 D_0058D683[];             /* .bss ev_config.c's D_0058D360.f323[side] */
extern u8 D_0058D685[];             /* .bss ev_config.c's D_0058D360.f325: the side index */
extern u8 D_0058D686[];             /* .bss ev_config.c's D_0058D360.f326[side] */
extern u8 D_0058D68C[];             /* .bss */
extern u8 D_0058D68D[];             /* .bss */
extern u16 D_0058D67C[];            /* .bss ev_config.c's D_0058D360.f31C */
extern u16 D_0058D67E[];            /* .bss */
extern u8 D_0058D68A[];             /* .bss */
extern u8 D_004E2FBE[];             /* .bss: the name id of each kind (ScenePreBattle.c) */
extern char *D_0037E520[];          /* .rodata string table (another unit's; ScenePreBattle.c) */
extern char *D_0037FE40[];          /* .rodata string table (another unit's) */
extern char *D_00389744[];          /* .rodata (another unit's) */
extern int D_004E2FB4[];            /* .bss game state word */

/* ---- functions of other units ---- */

u8 *func_001DE8F0(void *dst, u8 *p, u8 a, u8 b);   /* tu_001DE8B0.c: read one argument (u8 kind / size: batch 259) */
void func_00147D80(TdeEvCam *e, TdeKey *k, f32 t);   /* tu_00147B30 */
void func_00221300(f32 *r, f32 *g, f32 *b, f32 *a);  /* StgAmbient.c */
void func_00221330(f32 r, f32 g, f32 b, f32 a);      /* StgAmbient.c */
void func_002213B0(int c, int sel);                  /* StgAmbient.c */
void func_00221860(int c, int sel);                  /* StgAmbient.c */
void func_002207E0(void);                            /* StgAmbient.c */
u64 *func_00105270(void);                           /* tu_00105100: an A+D packet (im_manager.c) */
u8 *func_00217780(u32 size);                         /* ev_config.c: allocate from the event heap */
void *func_00217320(void);                           /* ev_config.c */
void *func_0014FBE0(void *mdl, u8 k);                /* tu_00147B30.c: bone matrix k (Weapon.c: u8 k; tu_001E2F60: int k) */
int func_001DE9D0(int n);                            /* tu_001DE8B0.c */
int func_0019CDF0(int a);                            /* cmnparts.c */
int func_00190910(QVec *pos, int k);                 /* tu_00190780.c */
int func_00190E90(QVec *pos, QVec *p);               /* (tu_00190780.c) */
void func_00190F10(QVec *out, u32 k);                /* tu_00190780.c */
u32 func_00191060(void);                             /* (tu_00190780.c) */
void func_001BEF60(char *s, int *w, int *h);         /* (tu_001B5390.c) */
void func_001BEED0(char *s, int x, int y, int k);    /* (tu_001B5390.c) */
void func_0027B860(TdeScr *s, u16 k);                /* tu_0027B5C0.c */
void func_0027BF20(TdeScr *s);                       /* tu_0027B5C0.c */
void func_0027BFC0(TdeScr *s);                       /* tu_0027B5C0.c */
void func_0027C020(TdeScr *s, f32 dt);               /* tu_0027B5C0.c */
void func_0027C040(TdeScr *s);                       /* tu_0027B5C0.c */
/* tu_001E2F60 */
void *func_001E89A0(u16 k);                          /* tu_001E2F60: model k (E2Mi *) */
void *func_001E8A20(u16 k);
int func_001E8AC0(void);
u16 func_001E8AF0(u16 k);
f32 func_001E8B30(u16 k);
void func_001E8BE0(TdeScr *s);
void func_001E91C0(void);
void func_001E9420(TdeScr *s, f32 dt);
void func_001E9A80(TdeScr *s);
void func_001EA080(TdeScr *s);
void func_001E6390(TdeScr *s, u16 k, void *p);

/* this file */
static void func_001DF190(TdeScr *s, f32 dt);
QVec *func_001DF460(int c);
static void func_001E0FB0(void);
static void func_001E2180(TdeScr *s);
static void func_001E21C0(TdeScr *s);
static void func_001E21E0(TdeScr *s, TdeEv *e);
static void func_001E2590(TdeScr *s, u8 *b);
static void func_001E2600(TdeScr *s);
static void func_001E2D50(TdeScr *s);
static void func_001E2F30(TdeScr *s);
static void func_001E2F50(TdeScr *s);

/* ---- helpers ---- */

#define EV_NUM 0xB0     /* ev_config.c: no event */
#define TDE_CAM (&D_00581E90[D_0039C5C0])

/* read one argument of the current command into dst (im_manager.c's scr_arg) */
static inline void tde_arg(TdeScr *s, void *dst) {
    u8 *a = s->f10++;
    u8 *b = s->f14++;
    s->f0C = func_001DE8F0(dst, s->f0C, *a, *b);
}

/* the word at p passes the script's test (mode f50: 0 = any bit of f18, 1 = equal) */
static inline int tde_test(TdeScr *s, u32 *p) {
    if (s->f50 == 0) {
        return *p & s->f18;
    }
    if (s->f50 == 1) {
        return *p == s->f18;
    }
    return 0;
}

/* set the argument streams of the current command */
static inline void tde_cmd(TdeScr *s) {
    u8 *q = s->f08 + s->f08[6];
    s->f0C = s->f08 + q[7] + 7;
    s->f10 = s->f08 + 7;
    s->f14 = s->f08 + s->f08[6] + 8;
}

/* a command waits for its start time (class 0, opcode 0) */
static inline int tde_wait(u8 *c) {
    return c[4] == 0 && c[5] == 0;
}

/* GS packet writes through the scratchpad pointer SPR 0x158 (as src/im_manager.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* the event's second camera (ev_config.c's D_0058D360.f020[1]); through an inline its 0x240
   stays a separate addiu from the member offset (as `(TdeCam *)((u8 *)p + 0x240)` would) */
static inline TdeCam *tde_cam2(void) {
    return D_0058D380[0] + 1;
}

/* scratchpad LCG (0x7000015C) modulo n (as PartsSugo6.c's ps_rand): the divisor comes in as
   an argument, so it stays in a register across the SPR stores */
static inline u32 tde_randn(u32 n) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return ((SPR(u32, 0x15C) >> 16) & 0xFFFF) % n;
}

/* the side's event play record */
#define TDE_EV (&D_00582340[D_0039C5C0])

/* the record a 16-bit offset at q + 2 points to (0 = none) */
static inline u8 *tde_sub(u8 *q) {
    u16 off = *(u16 *)(q + 2);
    return off ? q + off : NULL;
}

/* the same with an int offset: func_001E26E0's test uses this one (no andi), its call
   argument the u16 one (andi) */
static inline u8 *tde_subi(u8 *q) {
    int off = *(u16 *)(q + 2);
    return off ? q + off : NULL;
}

/* bounds-checked store into effect.c's D_0057E1C0 (its fx_res_set) */
static inline void tde_res_set(int k, void *v) {
    if (k < 0x17E) {
        D_0057E1C0[k] = v;
    }
}

/* the end flag of an effect record, then forget it */
#define TDE_END(p, f) \
    if ((p)->f) { \
        (p)->f->f38 |= 8; \
        (p)->f = NULL; \
    }

/* run handler op of table t (n entries) */
#define TDE_DISPATCH(name, t, n, k) \
    void name(TdeScr *s) { \
        int op = s->f08[k]; \
        if (op < (n)) { \
            TdeCmd f = t[op]; \
            if (f) { \
                f(s); \
            } \
        } \
    }

/* ---- functions ---- */

/* turn the camera's eye and at by the script angle and move them to the script position */
//@ func_001DEA00 0x1DEA00
static void func_001DEA00(TdeScr *s) {
    QVec m[4];
    TdeCam *c;
    vu0UnitMatrix(m);
    vu0Micro70(m, m, s->f2C);
    c = TDE_CAM;
    vu0ApplyMatrix(&c->eye, m, &c->eye);
    vu0ApplyMatrix(&c->at, m, &c->at);
    vu0AddVector(&c->eye, &c->eye, &s->f30);
    vu0AddVector(&c->at, &c->at, &s->f30);
}

/* the first event camera whose test passes: a camera key list (word 0x51) restarts at time 0;
   at the start (f40 < 1) or in event EV_NUM the camera is set at once (and in EV_NUM copied
   to the event's second camera) */
//@ func_001DEB00 0x1DEB00
void func_001DEB00(TdeScr *s) {
    int off;
    u8 i;
    u8 *p;
    for (i = 0; i < s->f08[6]; i++) {
        tde_arg(s, &off);
        p = s->f04 + off;
        if (tde_test(s, (u32 *)p)) {
            break;
        }
    }
    if (i != s->f08[6]) {
        if (*(u32 *)(p + 4) == 0x51) {
            s->f1C = p;
            s->f44 = 0.0f;
        }
        if (s->f40 < 1.0f || D_0058D678[0] == EV_NUM) {
            func_001DF190(s, 0.0f);
            if (D_0058D678[0] == EV_NUM) {
                if (s->f40 < 1.0f) {
                    vu0CopyVector(&tde_cam2()->eye, &TDE_CAM->eye);
                    vu0CopyVector(&tde_cam2()->at, &TDE_CAM->at);
                }
                func_00343660();
                func_002213B0(0, 1);
                func_00221860(0, 1);
            } else if (D_0039C5C0 == 0) {
                func_002213B0(0, 1);
                func_00221860(0, 1);
            } else if (D_0039C5C0 == 1) {
                func_00343660();
                func_002213B0(1, 1);
                func_00221860(1, 1);
            }
        }
    }
}

//@ func_001DED60 0x1DED60
void func_001DED60(TdeScr *s) {
    TdeCam *c = TDE_CAM;
    tde_arg(s, &c->f210);
    tde_arg(s, &c->f214);
}

//@ func_001DEE10 0x1DEE10
void func_001DEE10(TdeScr *s) {
    u16 a;
    u16 b;
    tde_arg(s, &a);
    tde_arg(s, &b);
    func_002BB340((u8)a, (u8)b);
}

//@ func_001DEEA0 0x1DEEA0
void func_001DEEA0(TdeScr *s) {
    QVec m[4];
    u16 on;
    QVec *p = func_001DF460(D_0039C5C0);
    tde_arg(s, &on);
    tde_arg(s, &p->x);
    tde_arg(s, &p->y);
    tde_arg(s, &p->z);
    vu0UnitMatrix(m);
    vu0Micro70(m, m, s->f2C);
    vu0ApplyMatrix(p, m, p);
    vu0AddVector(p, p, &s->f30);
    if (on) {
        s->f00 &= ~0x20;
    } else {
        s->f00 |= 0x20;
    }
}

//@ func_001DF060 0x1DF060
void func_001DF060(TdeScr *s) {
    f32 v;
    tde_arg(s, &v);
    D_0039C0E4 = v;
}

//@ func_001DF0C0 0x1DF0C0
void func_001DF0C0(TdeScr *s) {
    f32 v;
    tde_arg(s, &v);
    v /= 128.0f;
    func_00221330(D_00581E80[0], D_00581E84[0], D_00581E88[0], v);
}

//@ func_001DF140 0x1DF140
TDE_DISPATCH(func_001DF140, D_00368EA0, 6, 5)

/* the event camera of the script: key at time f44 */
/* func_001DF190 (batch 144's form; it matches since batch 179 made func_001DEA00 static: the
   key block after the func_00147D80 call then uses v1, v0 stays free - MWCC knows the
   registers a static function defined earlier in the file leaves alone). The script's event
   camera: s->f44 += dt; while key time f44 is inside the key list of s->f1C + 4, func_00147D80
   fills key k into the side's camera (fov scaled by 224 / 160 unless flag 4), then
   func_001DEA00 turns and moves it; unless flag 0x20 the eye goes to the side's QVec
   (func_001DF460). */
//@ func_001DF190 0x1df190
static void func_001DF190(TdeScr *s, f32 dt) {
    TdeCam *c;
    c = TDE_CAM;
    s->f44 += dt;
    if (s->f1C != NULL) {
        TdeEvCam e;
        TdeKey k;
        e.keys = (TdeKeys *)(s->f1C + 4);
        if (s->f44 < (f32)(e.keys->n - 1)) {
            func_00147D80(&e, &k, s->f44);
            c->eye.x = k.eye[0];
            c->eye.y = k.eye[1];
            c->eye.z = k.eye[2];
            c->eye.w = 1.0f;
            c->at.x = k.at[0];
            c->at.y = k.at[1];
            c->at.z = k.at[2];
            c->at.w = 1.0f;
            if (!(s->f00 & 4)) {
                c->f224 = 224.0f * k.fov / 160.0f;
            } else {
                c->f224 = k.fov;
            }
            c->f220 = k.roll;
            func_001DEA00(s);
        }
    }
    if (!(s->f00 & 0x20)) {
        c = TDE_CAM;
        vu0CopyVector(func_001DF460(D_0039C5C0), &c->eye);
    }
}

//@ func_001DF2F0 0x1DF2F0
static void func_001DF2F0(TdeScr *s) {
    TdeCam *c = TDE_CAM;
    func_0017A1F0((MmCam *)c);
    D_0039C650 = 2;
    if (D_0058D678[0] != EV_NUM) {
        if (D_0039C5C0 == 0) {
            func_00193B30(2, c);
        } else if (D_0039C5C0 == 1) {
            func_00193B30(3, c);
        }
    } else {
        func_00193B30(1, c);
    }
}

//@ func_001DF390 0x1DF390
static void func_001DF390(TdeCam *c) {
    if (D_0058D678[0] != EV_NUM) {
        func_0017A020((MmCam *)c, D_0039C5C0);
    } else {
        func_00179EC0((MmCam *)c);
    }
    D_0039C5B0 = D_0039C4C0;
    D_0039C4C0 = c;
    func_00221300(D_00581E80, D_00581E84, D_00581E88, D_00581E8C);
}

//@ func_001DF410 0x1DF410
static void func_001DF410(TdeCam *c) {
    D_0039C4C0 = D_0039C5B0;
    D_0039C0E4 = 1000.0f;
    func_00221330(D_00581E80[0], D_00581E84[0], D_00581E88[0], D_00581E8C[0]);
}

//@ func_001DF460 0x1DF460
QVec *func_001DF460(int c) {
    return &D_00581E60[c];
}

//@ func_001DF480 0x1DF480
static void func_001DF480(void) {
    D_0039C5B8[D_0039C5C0] = (TdeFx *)func_00217780(0x300);
}

//@ func_001DF4B0 0x1DF4B0
static void func_001DF4B0(TdeFx *p) {
    p->f26 = 0;
    p->f27 = 0;
    p->f14 = NULL;
    p->f18 = NULL;
    p->f1C = NULL;
    p->f20 = 0.0f;
}

//@ func_001DF4D0 0x1DF4D0
static TdeFx *func_001DF4D0(void) {
    int i;
    TdeFx *p = D_0039C5B8[D_0039C5C0];
    TdeFx *r;
    for (i = 0; i < 16; i++, p++) {
        r = p;
        if (!p->f26) {
            break;
        }
        r = NULL;
    }
    return r;
}

//@ func_001DF510 0x1DF510
static TdeFx *func_001DF510(void) {
    int i;
    TdeFx *p;
    TdeFx *r = func_001DF4D0();
    if (r == NULL) {
        p = D_0039C5B8[D_0039C5C0];
        for (i = 0; i < 16; i++, p++) {
            r = p;
            if (p->f26 && p->f27 == 3) {
                func_001DF4B0(p);
                break;
            }
            r = NULL;
        }
    }
    return r;
}

//@ func_001DF590 0x1DF590
static TdeFx *func_001DF590(u16 id) {
    int i;
    TdeFx *p = D_0039C5B8[D_0039C5C0];
    TdeFx *r;
    for (i = 0; i < 16; i++, p++) {
        r = p;
        if (p->f26 && p->f24 == id) {
            break;
        }
        r = NULL;
    }
    return r;
}

//@ func_001DF5F0 0x1DF5F0
static TdeFx *func_001DF5F0(u16 id) {
    TdeFx *p = func_001DF590(id);
    if (p == NULL) {
        p = func_001DF510();
    }
    if (p != NULL) {
        p->f24 = id;
        p->f26 = 1;
        p->f20 = 10000.0f;
    }
    return p;
}

//@ func_001DF640 0x1DF640
static void func_001DF640(void) {
    int i;
    for (i = 0; i < 16; i++) {
        TdeFx *p = &D_0039C5B8[D_0039C5C0][i];
        if (p->f26) {
            if (p->f14 == NULL && p->f18 == NULL && p->f1C == NULL) {
                func_001DF4B0(p);
            } else if (p->f20 <= 0.0f) {
                func_001DF4B0(p);
            }
        }
    }
}

/* move the effects: kind 1 integrates D_00582310's position / velocity / acceleration (the
   second step through a block-local pointer: its addresses come off the hoisted base), kind 2
   follows its model's position */
//@ func_001DF6F0 0x1DF6F0
static void func_001DF6F0(TdeScr *s, f32 dt) {
    QVec v;
    int i;
    for (i = 0; i < 16; i++) {
        TdeFx *p = &D_0039C5B8[D_0039C5C0][i];
        if (p->f26) {
            if (p->f27 == 1) {
                QVec *q = D_00582310;
                vu0ScaleVector(&v, &D_00582310[1], dt);
                vu0AddVector(&D_00582310[0], &D_00582310[0], &v);
                vu0ScaleVector(&v, &q[2], dt);
                vu0AddVector(&q[1], &q[1], &v);
            } else if (p->f27 == 2) {
                vu0CopyVector(&p->pos, p->f10 + 0x30);
                p->pos.y = s->f30.y - 1.0f;
            }
            p->f20 -= dt;
        }
    }
}

//@ func_001DF800 0x1DF800
static void func_001DF800(u16 id, void *m, u8 b, u8 k, int force) {
    u16 key;
    key = id + (k * 10 + 1000);
    SPR(int, 0xD60) = 11;
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    if (((SPR(u32, 0x15C) >> 16) & 0xFFFF) % 100 == 0 || force) {
        if (func_001DF590(key) == NULL) {
            TdeFx *p = func_001DF4D0();
            if (p != NULL) {
                p->f18 = func_0025CB60(m, b, k);
                p->f26 = 1;
                p->f24 = key;
                p->f27 = 3;
                p->f20 = 72.0f;
            }
        }
    }
}

//@ func_001DF8F0 0x1DF8F0
static void func_001DF8F0(void) {
    u16 i;
    for (i = 0; i < func_001E8AC0(); i++) {
        u8 *m = func_001E8A20(i);
        if (m != NULL) {
            QVec v;
            int t;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            v.w = 1.0f;
            vu0ApplyMatrix(&v, m + 0x1A0, &v);
            vu0ScaleVector(&v, &v, 1.0f / v.w);
            t = func_001E8B30(i);
            if ((D_004E2FB4[0] == 2 || D_004E2FB4[0] == 3) && !func_00190910(&v, 0x100)) {
                t = t ? 0 : 1;
                func_001DF800(i, m, func_001E8AF0(i), 0xB, t);
                func_001DF800(i, m, func_001E8AF0(i), 0xD, t);
                func_001DF800(i, m, func_001E8AF0(i), 0xC, t);
            } else if (D_004E2FB4[0] == 4 || D_004E2FB4[0] == 5) {
                SPR(int, 0xD60) = 11;
            }
        }
    }
}

/* an effect at a point: position and rotation (degrees) from the script, the matrix turned
   and moved like the camera (func_001DEA00), then func_001CE5A0 with it (slot f14) */
//@ func_001DFAB0 0x1DFAB0
void func_001DFAB0(TdeScr *s) {
    u16 fx;
    u16 k;
    u16 id;
    QVec pos;
    QVec rot;
    QVec m[4];
    TdeFx *p;
    u32 fl;
    tde_arg(s, &fx);
    tde_arg(s, &k);
    tde_arg(s, &pos.x);
    tde_arg(s, &pos.y);
    tde_arg(s, &pos.z);
    pos.w = 1.0f;
    tde_arg(s, &rot.x);
    rot.x = 3.1415927f * rot.x / 180.0f;
    tde_arg(s, &rot.y);
    rot.y = 3.1415927f * rot.y / 180.0f;
    tde_arg(s, &rot.z);
    rot.z = 3.1415927f * rot.z / 180.0f;
    rot.w = 0.0f;
    tde_arg(s, &id);
    p = func_001DF5F0(id);
    vu0UnitMatrix(m);
    vu0Micro40(m, &rot);
    vu0TransMatrix(m, m, &pos);
    vu0Micro70(m, m, s->f2C);
    vu0TransMatrix(m, m, &s->f30);
    SPR(int, 0xD60) = 11;
    if (p != NULL) {
        fl = D_00368F60[k];
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f14 = (TdeEff *)func_001CE5A0(D_00368EC0[fx], (void *)m, fl);
    }
}

/* the side's two effect textures (effect.c's D_0057E1B0 slots: side 0 = 0 / 2, side 1 = 1 / 3);
   the second one is the stage kind's (D_004E2DC0 3 / 2 / else = third / second / first
   argument), then effect 0xF2 (on) or 0xF3 at the camera's eye */
//@ func_001DFE60 0x1DFE60
void func_001DFE60(TdeScr *s) {
    u16 on;
    int off;
    tde_arg(s, &on);
    tde_arg(s, &off);
    if (D_0039C5C0 == 0) {
        D_0057E1B0[0] = s->f04 + off + 4;
    } else if (D_0039C5C0 == 1) {
        D_0057E1B0[1] = s->f04 + off + 4;
    }
    if (D_004E2DC0[0] == 3) {
        tde_arg(s, &off);
        tde_arg(s, &off);
        tde_arg(s, &off);
    } else if (D_004E2DC0[0] == 2) {
        tde_arg(s, &off);
        tde_arg(s, &off);
    } else {
        tde_arg(s, &off);
    }
    if (D_0039C5C0 == 0) {
        D_0057E1B0[2] = s->f04 + off + 4;
    } else if (D_0039C5C0 == 1) {
        D_0057E1B0[3] = s->f04 + off + 4;
    }
    SPR(int, 0xD60) = 12;
    if (on) {
        TdeCam *c = TDE_CAM;
        u32 fl = 0x80024;
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        func_001CEB30(0xF2, &c->eye, NULL, fl);
    } else {
        TdeCam *c = TDE_CAM;
        u32 fl = 0x80024;
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        func_001CEB30(0xF3, &c->eye, NULL, fl);
    }
    SPR(int, 0xD60) = 11;
}

/* an effect on bone `bone` of model mi (tu_001E2F60's list): kind 0 = func_001CE5A0 at the bone
   matrix (slot f14), else func_001CF000 on the model (slot f18) */
//@ func_001E0190 0x1E0190
void func_001E0190(TdeScr *s) {
    u16 mi;
    u16 fx;
    u16 k;
    u16 bone;
    u16 id;
    u16 kind;
    TdeFx *p;
    void *m;
    void *r;
    u32 fl;
    tde_arg(s, &mi);
    tde_arg(s, &fx);
    tde_arg(s, &k);
    tde_arg(s, &bone);
    tde_arg(s, &id);
    tde_arg(s, &kind);
    p = func_001DF5F0(id);
    m = func_001E89A0(mi);
    if (m == NULL || p == NULL) {
        return;
    }
    r = func_0014FBE0(m, bone);
    SPR(int, 0xD60) = 11;
    if (kind) {
        fl = D_00368F60[k];
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f18 = (TdeEff *)func_001CF000(D_00368EC0[fx], (int)m, bone, fl);
    } else {
        fl = D_00368F60[k];
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f14 = (TdeEff *)func_001CE5A0(D_00368EC0[fx], r, fl);
    }
}

//@ func_001E03F0 0x1E03F0
void func_001E03F0(TdeScr *s) {
    u16 id;
    TdeFx *p;
    tde_arg(s, &id);
    p = func_001DF590(id);
    if (p != NULL) {
        TDE_END(p, f14)
        TDE_END(p, f18)
        TDE_END(p, f1C)
    }
}

//@ func_001E04B0 0x1E04B0
void func_001E04B0(TdeScr *s) {
    u16 id;
    int off;
    if (D_0058D678[0] == EV_NUM) {
        tde_arg(s, &id);
        tde_arg(s, &off);
        id = D_00368EC0[id];
        if (D_0057E1C0[id] == NULL) {
            tde_res_set(id, s->f04 + off + 4);
            func_001CF4E0(id);
        }
    }
}

/* a moving effect: D_00582310's position (w 1), velocity and acceleration from the script,
   the position turned and moved like the camera (func_001DEA00), then func_001CECA0 (slot
   f1C, kind 1 = integrated by func_001DF6F0) */
//@ func_001E05B0 0x1E05B0
void func_001E05B0(TdeScr *s) {
    u16 id;
    u16 fx;
    u16 k;
    QVec m[4];
    TdeFx *p;
    u32 fl;
    tde_arg(s, &fx);
    tde_arg(s, &k);
    tde_arg(s, &id);
    p = func_001DF5F0(id);
    if (p != NULL) {
        QVec *q = D_00582310;
        tde_arg(s, &q[0].x);
        tde_arg(s, &q[0].y);
        tde_arg(s, &q[0].z);
        q[0].w = 1.0f;
        tde_arg(s, &q[1].x);
        tde_arg(s, &q[1].y);
        tde_arg(s, &q[1].z);
        q[1].w = 0.0f;
        tde_arg(s, &q[2].x);
        tde_arg(s, &q[2].y);
        tde_arg(s, &q[2].z);
        q[2].w = 0.0f;
        vu0UnitMatrix(m);
        vu0Micro70(m, m, s->f2C);
        vu0ApplyMatrix(q, m, q);
        vu0AddVector(q, q, &s->f30);
        SPR(int, 0xD60) = 11;
        fl = D_00368F60[k];
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f1C = (TdeEff *)func_001CECA0(D_00368EC0[fx], q, &q[1], fl);
        p->f27 = 1;
    }
}

//@ func_001E0960 0x1E0960
void func_001E0960(TdeScr *s) {
    u16 n;
    u16 i;
    tde_arg(s, &n);
    for (i = 0; i < n; i++) {
        func_001CF1F0();
    }
}

/* an effect that follows bone `bone` of model mi: the slot keeps the bone matrix (f10) and
   its position (1 below the script's height); kind 0 = func_001CE720 (slot f14), else
   func_001CEB30 (slot f1C, follow kind 2) */
//@ func_001E09E0 0x1E09E0
void func_001E09E0(TdeScr *s) {
    u16 mi;
    u16 fx;
    u16 k;
    u16 bone;
    u16 id;
    u16 kind;
    TdeFx *p;
    void *m;
    u32 fl;
    tde_arg(s, &mi);
    tde_arg(s, &fx);
    tde_arg(s, &k);
    tde_arg(s, &bone);
    tde_arg(s, &id);
    tde_arg(s, &kind);
    p = func_001DF5F0(id);
    m = func_001E89A0(mi);
    if (m == NULL || p == NULL) {
        return;
    }
    p->f10 = func_0014FBE0(m, bone);
    vu0CopyVector(&p->pos, p->f10 + 0x30);
    p->pos.y = s->f30.y - 1.0f;
    SPR(int, 0xD60) = 11;
    if (kind) {
        fl = D_00368F60[k];
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f1C = (TdeEff *)func_001CEB30(D_00368EC0[fx], p, NULL, fl);
        p->f27 = 2;
    } else {
        fl = D_00368F60[k];
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f14 = (TdeEff *)func_001CE720(D_00368EC0[fx], &p->pos, NULL, fl);
    }
}

//@ func_001E0C70 0x1E0C70
void func_001E0C70(TdeScr *s) {
    u16 fx;
    u16 k;
    u16 id;
    TdeFx *p;
    u32 fl;
    tde_arg(s, &fx);
    tde_arg(s, &k);
    tde_arg(s, &id);
    p = func_001DF5F0(id);
    fl = D_00368F60[k] | 0x80024;
    SPR(int, 0xD60) = 12;
    if (p != NULL) {
        TdeCam *c = TDE_CAM;
        if (D_0039C5C0 == 0) {
            fl |= 0x40;
        } else if (D_0039C5C0 == 1) {
            fl |= 0x80;
        }
        p->f1C = (TdeEff *)func_001CEB30(D_00368EC0[fx], &c->eye, NULL, fl);
    }
    SPR(int, 0xD60) = 11;
}

//@ func_001E0DD0 0x1E0DD0
void func_001E0DD0(TdeScr *s) {
    func_002207E0();
}

//@ func_001E0DF0 0x1E0DF0
void func_001E0DF0(TdeScr *s) {
    u16 v;
    tde_arg(s, &v);
    D_0058D68C[0] = v;
}

//@ func_001E0E50 0x1E0E50
void func_001E0E50(TdeScr *s) {
    func_00343660();
}

//@ func_001E0E70 0x1E0E70
static void func_001E0E70(TdeScr *s) {
    func_001DF480();
    if (D_0039C564 != 4) {
        D_0039C5B4 = D_0039C564;
        D_0039C564 = 4;
    }
}

//@ func_001E0EB0 0x1E0EB0
static void func_001E0EB0(TdeScr *s) {
    func_001DF8F0();
    func_001DF640();
    func_001CF320();
}

//@ func_001E0EE0 0x1E0EE0
static void func_001E0EE0(TdeScr *s, f32 dt) {
    func_001DF6F0(s, dt);
    func_001CF1F0();
}

//@ func_001E0F10 0x1E0F10
static void func_001E0F10(TdeScr *s, int k) {
    func_001CFAC0(k);
}

//@ func_001E0F30 0x1E0F30
static void func_001E0F30(TdeScr *s) {
    func_001CF060(11);
    func_001CF060(12);
    D_0039C564 = D_0039C5B4;
}

//@ func_001E0F60 0x1E0F60
TDE_DISPATCH(func_001E0F60, D_00368FA0, 12, 5)

/* black the screen's two letterbox bars: an A+D packet (alpha blend with FIX 0x80, TEST,
   ...) then two sprites (y 0x7900..0x7A80 and 0x8480..0x8700, x 0x7000..0x9000) */
//@ func_001E0FB0 0x1E0FB0
static void func_001E0FB0(void) {
    u64 *p;
    PKTDMA(0x10000000, 0);
    PKT32(0x13000000);
    PKT32(0);
    p = func_00105270();
    p[2] = (u64)0x80 << 32 | 0x44;
    p[3] = 0x43;
    p[4] = 0x3000D;
    p[5] = 0x48;
    p[6] = 0;
    p[7] = 9;
    p[8] = (u64)0x80 << 32 | 0x8001;
    p[9] = 0x3B;
    PKTDMA(0x30000005, (u32)p);
    PKT32(0x13000000);
    PKT32(0x51000005);
    p = func_00105510();
    p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x80, 0x3F800000);
    p[4] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0xFFFE);
    p[5] = SCE_GS_SET_XYZ(0x9000, 0x7A80, 0xFFFE);
    PKTDMA(0x30000003, (u32)p);
    PKT32(0x13000000);
    PKT32(0x51000003);
    p = func_00105510();
    p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x80, 0x3F800000);
    p[4] = SCE_GS_SET_XYZ(0x7000, 0x8480, 0xFFFE);
    p[5] = SCE_GS_SET_XYZ(0x9000, 0x8700, 0xFFFE);
    PKTDMA(0x30000003, (u32)p);
    PKT32(0x13000000);
    PKT32(0x51000003);
}

//@ func_001E11C0 0x1E11C0
void func_001E11C0(TdeScr *s, TdeEv *e) {
    func_001E2180(s);
    func_001E2590(s, func_00217320());
    func_001E21E0(s, e);
}

//@ func_001E1210 0x1E1210
void func_001E1210(TdeScr *s) {
    if (s->f00 & 1) {
        func_001E91C0();
        func_001E8BE0(s);
        func_001DF390(TDE_CAM);
        func_001E0E70(s);
        func_001E2F30(s);
        func_0027C040(s);
    }
}

//@ func_001E1290 0x1E1290
void func_001E1290(TdeScr *s) {
    func_001E11C0(s, &D_00582340[D_0039C5C0]);
    func_001E1210(s);
}

//@ func_001E12E0 0x1E12E0
void func_001E12E0(TdeScr *s) {
    func_001E2F50(s);
    func_0027BFC0(s);
    func_001E0F30(s);
    func_001E21C0(s);
    func_001DF410(TDE_CAM);
    func_001EA080(s);
    D_0058D68C[0] = 0;
}

//@ func_001E1350 0x1E1350
void func_001E1350(TdeScr *s) {
    D_0039C4C0 = TDE_CAM;
    func_001DF2F0(s);
    func_001E9210(s);
    func_001E0EB0(s);
    func_0027BF20(s);
}

//@ func_001E13B0 0x1E13B0
int func_001E13B0(TdeScr *s, f32 *dt) {
    if (!(s->f00 & 1)) {
        return 0;
    }
    D_0039C4C0 = TDE_CAM;
    func_001DF190(s, *dt);
    func_001E9420(s, *dt);
    func_001E0EE0(s, *dt);
    func_0027C020(s, *dt);
    {
        f32 d = *dt;
        if (s->f40 < 0.0f) {
            s->f40 = 0.0f;
        } else {
            s->f40 += d;
        }
    }
    func_001E2600(s);
    return !(s->f48 < s->f40);
}

//@ func_001E1490 0x1E1490
void func_001E1490(TdeScr *s, int k) {
    int c;
    int m;
    D_0039C4C0 = TDE_CAM;
    if (k == 1) {
        c = 0;
        m = 2;
    } else if (k == 2) {
        c = 1;
        m = 3;
    }
    if (k == 0) {
        func_0023B120();
        func_00191550(1);
        func_00196080();
        func_00196100();
        func_001FCB90();
        func_001FCC90();
        func_001E9A80(s);
        func_003435A0(0, 0);
        func_001E0F10(s, 0);
        func_001E2D50(s);
    } else {
        func_001799A0(c);
        func_0023B820(c);
        func_001799A0(c);
        D_0039C650 = c;
        func_00191550(m);
        func_00196080();
        func_00196100();
        func_001FCB90();
        func_001FCC90();
        func_001E9A80(s);
        func_003435A0(c, 0);
        func_001E0F10(s, c);
    }
    if (D_0058D678[0] == EV_NUM && !(s->f00 & 4)) {
        func_001E0FB0();
    }
}

//@ func_001E1600 0x1E1600
void func_001E1600(TdeScr *s) {
    u8 *c = s->f08;
    u8 *q = c + c[6];
    func_001DE8F0(&s->f48, c + q[7] + 7, c[7], q[7]);
}

//@ func_001E1640 0x1E1640
void func_001E1640(TdeScr *s) {
    u32 k;
    tde_arg(s, &s->f30.x);
    tde_arg(s, &s->f30.z);
    tde_arg(s, &s->f2C);
    tde_arg(s, &k);
    k = MIN(k, func_00191060());
    s->f30.y = func_00193780(k);
    s->f30.y = func_001FA700(&s->f30);
    s->f30.w = 0.0f;
}

//@ func_001E1770 0x1E1770
void func_001E1770(TdeScr *s) {
    if (!func_00190E90(&s->f30, &D_0058D360[D_0058D685[0]])) {
        func_00190F10(&s->f30, 0);
    }
    s->f2C = 0.0f;
    s->f30.y = func_001FA700(&s->f30);
    s->f30.w = 0.0f;
}

//@ func_001E17E0 0x1E17E0
void func_001E17E0(TdeScr *s) {
    tde_arg(s, &s->f30.x);
    tde_arg(s, &s->f30.y);
    tde_arg(s, &s->f30.z);
    tde_arg(s, &s->f2C);
    s->f2C = 3.1415927f * s->f2C / 180.0f;
    s->f30.w = 0.0f;
}

/* one condition: kind 0 = the stage, 1 = the stage info's first byte, 2 = the test value,
   0x3E8 / 0x3E9 = the side's bytes; neg = 0 inverts */
//@ func_001E18F0 0x1E18F0
static u8 func_001E18F0(TdeScr *s, u16 kind, int v, u16 neg) {
    u8 r = 0;
    int st = D_0058D682[0];
    int i = st;
    Info64 *info;
    if (D_004E2DC0[0] == 2) {
        i = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        i = 0x55;
    }
    info = &D_004C7844[0][i];
    switch (kind) {
    case 0:
        if (v == st) {
            r = 1;
        }
        break;
    case 1:
        if (v == info->f0) {
            r = 1;
        }
        break;
    case 2:
        if (v == s->f18) {
            r = 1;
        }
        break;
    case 0x3E8:
        if (v == D_0058D686[D_0058D685[0]]) {
            r = 1;
        }
        break;
    case 0x3E9:
        if (v == D_0058D683[D_0058D685[0]]) {
            r = 1;
        }
        break;
    }
    if (!neg) {
        r = r != 1;
    }
    return r;
}

/* all conditions */
//@ func_001E1A30 0x1E1A30
void func_001E1A30(TdeScr *s) {
    u8 i = 0;
    u8 ok = 1;
    u8 n = s->f08[6] / 3;
    for (; i < n; i++) {
        u16 kind;
        int v;
        u16 neg;
        tde_arg(s, &kind);
        tde_arg(s, &v);
        tde_arg(s, &neg);
        if (func_001E18F0(s, kind, v, neg) != 1) {
            ok = 0;
            break;
        }
    }
    s->f51 = ok;
}

/* any condition */
//@ func_001E1B70 0x1E1B70
void func_001E1B70(TdeScr *s) {
    u8 i = 0;
    u8 ok = 0;
    u8 n = s->f08[6] / 3;
    for (; i < n; i++) {
        u16 kind;
        int v;
        u16 neg;
        tde_arg(s, &kind);
        tde_arg(s, &v);
        tde_arg(s, &neg);
        if (func_001E18F0(s, kind, v, neg) == 1) {
            ok = 1;
            break;
        }
    }
    s->f51 = ok;
}

//@ func_001E1CB0 0x1E1CB0
void func_001E1CB0(TdeScr *s) {
    s->f51 = 1;
}

/* the test value of the script (f50 = the test mode): kind 0 / 1 = the bit of the side's
   byte, 2 = all, 3 = the stage, 4 = a random bit below func_001DE9D0(v), 5 = a random value
   up to v, 6 = v; with flag 0x10 kinds 4 / 5 replay the event's recorded values (TdeEv) */
//@ func_001E1CC0 0x1E1CC0
void func_001E1CC0(TdeScr *s) {
    u16 mode;
    u16 kind;
    int v;
    tde_arg(s, &mode);
    tde_arg(s, &kind);
    tde_arg(s, &v);
    s->f50 = mode;
    switch (kind) {
    case 0:
        s->f18 = 1 << D_0058D686[D_0058D685[0]];
        break;
    case 1:
        s->f18 = 1 << D_0058D683[D_0058D685[0]];
        break;
    case 2:
        s->f18 = -1;
        break;
    case 3:
        s->f18 = D_0058D682[0];
        break;
    case 4:
        if (s->f00 & 0x10) {
            {
                TdeEv *e = TDE_EV;
                s->f18 = e->f00[e->f20++];
            }
        } else {
            v = func_001DE9D0(v);
            v = v ? tde_randn(v) : 0;
            s->f18 = 1 << v;
            {
                TdeEv *e = TDE_EV;
                e->f00[e->f20++] = s->f18;
            }
        }
        break;
    case 5:
        if (s->f00 & 0x10) {
            {
                TdeEv *e = TDE_EV;
                s->f18 = e->f00[e->f20++];
            }
        } else {
            s->f18 = (v + 1) ? tde_randn(v + 1) : 0;
            {
                TdeEv *e = TDE_EV;
                e->f00[e->f20++] = s->f18;
            }
        }
        break;
    case 6:
        s->f18 = v;
        break;
    }
}

//@ func_001E2000 0x1E2000
void func_001E2000(TdeScr *s) {
    s->f00 |= 2;
}

//@ func_001E2010 0x1E2010
void func_001E2010(TdeScr *s) {
    s->f00 |= 4;
}

/* run the current command: its class handler (a class-8 command runs whatever the last
   condition said) */
//@ func_001E2020 0x1E2020
static void func_001E2020(TdeScr *s) {
    if (s->f51 || s->f08[4] == 8) {
        int op = s->f08[4];
        if (op < 9) {
            TdeCmd f = D_00368FD0[op];
            if (f) {
                f(s);
            }
        }
    }
}

//@ func_001E2090 0x1E2090
TDE_DISPATCH(func_001E2090, D_00369000, 5, 5)

//@ func_001E20E0 0x1E20E0
TDE_DISPATCH(func_001E20E0, D_00369018, 3, 5)

//@ func_001E2130 0x1E2130
TDE_DISPATCH(func_001E2130, D_00369028, 3, 5)

//@ func_001E2180 0x1E2180
static void func_001E2180(TdeScr *s) {
    func_00118BC0(s, 0x60);
    s->f18 = -1;
    s->f51 = 1;
    s->f40 = -1.0f;
}

//@ func_001E21C0 0x1E21C0
static void func_001E21C0(TdeScr *s) {
    s->f00 &= ~1;
}

/* the command c is of class k and opcode op (tde_wait's form) */
static inline int tde_is(u8 *c, int k, int op) {
    return c[4] == k && c[5] == op;
}
/* the commands a script runs once at its start (func_001E21E0): every command of classes 0, 5
   and 8, class 3 opcode 0, class 4 opcodes 5 and 1. The nesting of the three inlines is what
   gives the original's three 0 / 1 values (a1, a2, a3) */
static inline int tde_setup0(int k) {
    return k == 0 || k == 5 || k == 8;
}
static inline int tde_setup1(u8 *c, int k) {
    return tde_setup0(k) || tde_is(c, 3, 0);
}
static inline int tde_setup2(u8 *c) {
    return tde_is(c, 4, 5) || tde_is(c, 4, 1);
}
static inline int tde_setup(u8 *c, int k) {
    return tde_setup1(c, k) || tde_setup2(c);
}

/* start the script of block s->f04 (e = the side's play record): clear e, fill the record's 16
   slots with 0x5AA (the count through `int *n`: its own pointer register, and MWCC's unrolled
   loop reuses the stored values after the second step as the original does), then with flag 1
   run the set-up commands once, recording each change of s->f4C, and restart the script
   (func_001E2180, func_001E2590 with the old block) with flag 0x10 */
//@ func_001E21E0 0x1E21E0
static void func_001E21E0(TdeScr *s, TdeEv *e) {
    u8 *b = s->f04;
    int i;
    func_00118BC0(e, 0x174);
    {
        TdeEv *r = TDE_EV;
        int *n = &r->f64;
        for (i = 0; i < 16; i++) {
            r->f24[(*n)++] = 0x5AA;
        }
    }
    {
        TdeEv *r = TDE_EV;
        r->f20 = 0;
        r->f64 = 0;
    }
    s->f4C = 0x5AA;
    if (s->f00 & 1) {
        s->f08 = s->f04;
        tde_cmd(s);
        while (s->f08[4] != 0xFF) {
            u8 *c = s->f08;
            int k = c[4];
            if (tde_setup(c, k)) {
                func_001E2020(s);
            }
            if (tde_wait(s->f08) && s->f4C != 0x5AA) {
                TdeEv *r = TDE_EV;
                r->f24[r->f64++] = s->f4C;
                s->f4C = 0x5AA;
            }
            s->f08 = s->f04 + *(u32 *)s->f08;
            tde_cmd(s);
        }
        if (s->f4C != 0x5AA) {
            TdeEv *r = TDE_EV;
            r->f24[r->f64++] = s->f4C;
        }
        func_001E2180(s);
        func_001E2590(s, b);
        s->f00 |= 0x10;
        {
            TdeEv *r = TDE_EV;
            r->f20 = 0;
            r->f64 = 0;
        }
    }
}

//@ func_001E2590 0x1E2590
static void func_001E2590(TdeScr *s, u8 *b) {
    if (b != NULL) {
        s->f04 = b;
        s->f08 = b;
        s->f48 = 0.5f;
        s->f00 |= 1;
        tde_cmd(s);
    }
}

/* run the commands whose time has come */
//@ func_001E2600 0x1E2600
static void func_001E2600(TdeScr *s) {
    while (s->f08[4] != 0xFF) {
        if (tde_wait(s->f08) && s->f40 < func_001DE990(s->f08)) {
            return;
        }
        func_001E2020(s);
        s->f08 = s->f04 + *(u32 *)s->f08;
        tde_cmd(s);
    }
}

//@ func_001E26E0 0x1E26E0
void func_001E26E0(TdeScr *s) {
    u16 id;
    int off;
    u8 i;
    u8 *p;
    tde_arg(s, &id);
    for (i = 1; i < s->f08[6]; i++) {
        tde_arg(s, &off);
        p = s->f04 + off;
        if (tde_test(s, (u32 *)p)) {
            break;
        }
    }
    if (i != s->f08[6]) {
        u8 *q = p + 4;
        func_0027B860(s, *(u16 *)q);
        if (tde_subi(q) != NULL && D_0058D678[0] == EV_NUM) {
            func_001E6390(s, id, tde_sub(q));
        }
        s->f20 = q + 4;
    }
}

//@ func_001E2880 0x1E2880
void func_001E2880(TdeScr *s) {
    int off;
    u8 i;
    u8 *p;
    for (i = 0; i < s->f08[6]; i++) {
        tde_arg(s, &off);
        p = s->f04 + off;
        if (tde_test(s, (u32 *)p)) {
            break;
        }
    }
    if (i != s->f08[6]) {
        s->f20 = p + 4;
    }
}

//@ func_001E2980 0x1E2980
void func_001E2980(TdeScr *s) {
    s->f20 = NULL;
}

//@ func_001E2990 0x1E2990
void func_001E2990(TdeScr *s) {
    if (s->f20 == NULL) {
        func_001E26E0(s);
    }
}

//@ func_001E29C0 0x1E29C0
void func_001E29C0(TdeScr *s) {
    u16 x;
    int off;
    u8 *p;
    tde_arg(s, &x);
    tde_arg(s, &off);
    p = s->f04 + off;
    if (tde_test(s, (u32 *)p)) {
        s->f24 = p + 4;
    }
}

//@ func_001E2AA0 0x1E2AA0
void func_001E2AA0(TdeScr *s) {
    s->f24 = NULL;
}

/* the title line f24: the name of the side's kind, then (flag 0x8D) D_00389744's word, then the
   old entry D_0058D67E's name when it differs, then the entry D_0058D67C's name */
#define TDE_NAME D_0037FE40[D_004E2FBE[D_0058D68A[D_0058D685[0]]]]
//@ func_001E2AB0 0x1E2AB0
void func_001E2AB0(TdeScr *s) {
    if (s->f00 & 0x10) {
        D_0058D67C[0] = func_0019CDF0(D_0058D67C[0]);
        if (D_0058D68D[0]) {
            if (D_0058D67C[0] != D_0058D67E[0]) {
                func_00120820(D_0039C5C4, "%s %s %s %s", TDE_NAME, D_00389744[0],
                              D_0037E520[D_0058D67E[0]], D_0037E520[D_0058D67C[0]]);
            } else {
                func_00120820(D_0039C5C4, "%s %s %s", TDE_NAME, D_00389744[0],
                              D_0037E520[D_0058D67C[0]]);
            }
        } else if (D_0058D67C[0] != D_0058D67E[0]) {
            func_00120820(D_0039C5C4, "%s %s %s", TDE_NAME, D_0037E520[D_0058D67E[0]],
                          D_0037E520[D_0058D67C[0]]);
        } else {
            func_00120820(D_0039C5C4, "%s %s", TDE_NAME, D_0037E520[D_0058D67C[0]]);
        }
        s->f24 = D_0039C5C4;
    }
}

//@ func_001E2D00 0x1E2D00
TDE_DISPATCH(func_001E2D00, D_00369040, 7, 5)

/* the two text lines f24 / f20 */
//@ func_001E2D50 0x1E2D50
static void func_001E2D50(TdeScr *s) {
    char buf[0x108];
    int w;
    int h;
    int top = 0;
    int y;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = 20.0f;
    if (s->f24 != NULL) {
        func_001475B0(s->f24, buf, 0x200, NULL, NULL);
        func_001BEF60(buf, &w, &h);
        func_001BEED0(buf, (0x200 - w) >> 1,
                      (((0x330 - (0x1C0 - ((0x330 - h) >> 1)) - h) >> 1) << 9) / 640 * 480 / 448, 0);
        top = 1;
    }
    if (s->f20 != NULL) {
        func_001475B0(s->f20, buf, 0x200, NULL, NULL);
        func_001BEF60(buf, &w, &h);
        y = (((0x330 - h) >> 1) << 9) / 640 * 480 / 448;
        {
            int a = top ? 4 : 0;
            func_001BEED0(buf, (0x200 - w) >> 1, a + y, 0);
        }
    }
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
}

//@ func_001E2F30 0x1E2F30
static void func_001E2F30(TdeScr *s) {
    D_0039C5C4 = func_00217780(0x100);
}

//@ func_001E2F50 0x1E2F50
static void func_001E2F50(TdeScr *s) {
    D_0058D68D[0] = 0;
}
