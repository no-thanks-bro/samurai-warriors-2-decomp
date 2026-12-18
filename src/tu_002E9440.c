/* tu_002E9440: written from scratch as a staging file (batch 154), promoted in batch 155. The file map's row
   0x2E9440-0x2EBD50 (41 functions); boundary: docs/notes/batch154.md, "Unit boundary".

   The 3D sound-effect layer above SeManager.c: sounds placed on "objects" that follow a
   position, heard by up to two listeners (the players' cameras), played through the
   sound library's 3D objects (func_00114xxx, asm library code before the game) and
   SeManager.c's play / set / stop calls (func_00244890 / func_002447F0 / func_00244840).
   Also the stage's ambient sounds and the two crossfaded background loops (SeManager's
   queue D_0059AAB8: lists p3C / p40 / p44, loop slots 0x4C.. and 0x5C..).

   Objects (0x107): 0x00..0x8E the battle entries (D_004E5BE0.e[], func_002EBC40), 0x8F..0xF2
   the stage's ambient sources (the queue's list), 0xF3..0x106 dynamic (func_002EA000, a
   position copied into the work block's pos[]). Voices (100): a playing sound of an object.

   Data of this unit:
     .rodata 0x38F0C0-0x38F4D8  the sound lengths per bank (f32 tables, read by
                                func_002E98B0 only) - kept as externs, no range needed
     .bss    0x5C5E20-0x5CEBB0  the work block Se3Work D_005C5E20 (one struct; splat's labels
                                D_005C5EB0 / 5EC0 / 5F50 / 5F60 / 9CB0 / CC870 / CD270 /
                                CE9E0 / CEA60 / CEA64 are members of it) */

#include "common.h"
#include "types.h"          /* QVec, Chara, D_00484350, D_004E2F70, D_004E5BE0, Rec240 D_004C4130, func_00191510 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "vu0.h"            /* vu0Distance / vu0Distance2 / vu0Normalize / vu0OuterProduct / vu0ScaleVector / vu0AddVector */
#include "SeManager.h"      /* func_00244840, func_00244890 */
#include "StgAmbient.h"     /* D_0058E1A0 */
#include "tu_002E9440.h"    /* this unit's functions other units call */
#include "tu_0031DDD0.h"    /* func_0031DDD0 / func_0031DE70 (batch 245) */

/* ---- types ---- */

/* a listener (0xA0): the sound library's listener record (func_001145F0 init,
   func_00114650 update) with the position / direction / up vectors it reads */
typedef struct {
    u8 pad00[0x40];
    f32 px;             /* 0x40 position (copied from *src) */
    f32 py;             /* 0x44 */
    f32 pz;             /* 0x48 */
    u8 pad4C[4];
    f32 dx;             /* 0x50 direction (the camera's, normalised) */
    f32 dy;             /* 0x54 */
    f32 dz;             /* 0x58 */
    u8 pad5C[4];
    f32 ux;             /* 0x60 up = (0, -1, 0) */
    f32 uy;             /* 0x64 */
    f32 uz;             /* 0x68 */
    u8 pad6C[0x84 - 0x6C];
    f32 f84;            /* 0x84 1.0f */
    u8 pad88[8];
    QVec *src;          /* 0x90 the position it follows (NULL = off) */
    u8 pad94[0xC];
} Se3Lis; /* 0xA0 */

/* a sound object (0x70): the library's 3D object (func_001147C0 init, func_00114820 set
   the distances, func_00114840 update against a listener) and the game's own fields */
typedef struct {
    f32 px;             /* 0x00 position (copied from *src) */
    f32 py;             /* 0x04 */
    f32 pz;             /* 0x08 */
    u8 pad0C[0x14];
    f32 f20;            /* 0x20 600.0f */
    f32 f24;            /* 0x24 3000.0f */
    f32 f28;            /* 0x28 volume? (func_002E9E20's last value) */
    u8 pad2C[4];
    f32 f30;            /* 0x30 1.0f */
    f32 f34;            /* 0x34 (<= 0: out of range, func_002EB110) */
    f32 f38;            /* 0x38 */
    u8 pad3C[8];
    f32 f44;            /* 0x44 the distance below which an ambient source plays */
    u8 pad48[8];
    QVec *src;          /* 0x50 the position it follows (NULL = free) */
    int n;              /* 0x54 voices playing */
    int f58;            /* 0x58 pitch offset, random -50..49 */
    int f5C;            /* 0x5C pitch offset of bank 1, random */
    int f60;            /* 0x60 volume percent of bank 1, random 90..109 */
    int se;             /* 0x64 the sound func_002EADC0 started (0xFF = none) */
    u8 pad68[8];
} Se3Obj; /* 0x70 */

/* a voice (0x3C): the library's voice (func_00114C40 init, func_00114C80 update from its
   object) and the sound played */
typedef struct {
    f32 f00;            /* 0x00 1.0f */
    u8 pad04[8];
    int f0C;            /* 0x0C left volume */
    int f10;            /* 0x10 right volume */
    int f14;            /* 0x14 pitch */
    u8 pad18[0x14];
    u32 obj;            /* 0x2C the object (0x107 = free) */
    int se;             /* 0x30 bank << 8 | sound */
    f32 t;              /* 0x34 time left (seconds) */
    int on;             /* 0x38 started */
} Se3Voice; /* 0x3C */

/* a delayed sound (0x20, func_002EADC0's echoes) */
typedef struct {
    QVec pos;           /* 0x00 */
    u32 obj;            /* 0x10 */
    int se;             /* 0x14 */
    int t;              /* 0x18 frames to wait (0 = free) */
    u8 pad1C[4];
} Se3Tm; /* 0x20 */

/* the unit's .bss 0x5C5E20-0x5CEBB0 */
typedef struct {
    Se3Lis lis[2];          /* 0x0000 */
    Se3Obj obj[0x107];      /* 0x0140 */
    Se3Voice voice[100];    /* 0x7450 */
    Se3Tm tm[4];            /* 0x8BC0 */
    int objCur;             /* 0x8C40 next dynamic object to try (0xF3..0x106) */
    int voiceCur;           /* 0x8C44 next voice to try */
    u8 pad8C48[8];
    QVec pos[0x14];         /* 0x8C50 the positions of the dynamic objects 0xF3.. */
} Se3Work; /* 0x8D90 */

extern Se3Work D_005C5E20;
#define SE3W ((Se3Work *)&D_005C5E20)

/* SeManager.c's queue D_0059AAB8 (its SeQueue) */
typedef struct {
    u64 f00[2];         /* 0x00 bank-2 sounds started this frame (bits) */
    u64 f10[2];         /* 0x10 bank-2 sounds not to start */
    u64 f20;            /* 0x20 bank-1 sounds started this frame */
    int f28;            /* 0x28 player sounds started this frame */
    int f2C;            /* 0x2C bank of id bank 4 */
    int f30;            /* 0x30 bank of id bank 5 */
    int f34;            /* 0x34 bank of id bank 6 */
    int f38;            /* 0x38 bank of id bank 7 */
    QVec *p3C;          /* 0x3C ambient sources: positions */
    int *p40;           /* 0x40 their sounds */
    u8 *p44;            /* 0x44 their kinds 0..4 */
    u32 count;          /* 0x48 */
    int f4C;            /* 0x4C loop A: sound (0xFF = none) */
    int f50;            /* 0x50 loop A: the one fading out */
    int f54;            /* 0x54 loop A: volume */
    int f58;            /* 0x58 loop A: volume of the one fading out */
    int f5C;            /* 0x5C loop B: sound */
    int f60;            /* 0x60 */
    int f64;            /* 0x64 */
    int f68;            /* 0x68 */
} Se3Queue;
extern Se3Queue D_0059AAB8;
extern int D_0059AA9C[];        /* SeManager.c's D_0059AA90.bank[2]: the players' voice banks */

/* the ground probe of func_001FA780 (ItemModel.c's ImGnd) */
typedef struct {
    QVec *pos;          /* 0x00 */
    u8 pad04[0x19];
    u8 f1D;             /* 0x1D ground kind (< 10: an ambience slot) */
    u8 pad1E[0x22];
} __attribute__((aligned(16))) Se3Gnd; /* 0x40 */

/* a camera (types.h Rec240) seen from here: its direction at 0x1E0 */
typedef struct {
    u8 pad000[0x1E0];
    QVec dir;           /* 0x1E0 */
    u8 pad1F0[0x50];
} Se3Cam; /* 0x240 */

/* Chara byte 0x19C as bits (func_002E94F0 reads bit 1 of player 2 through a byte pointer) */
typedef struct {
    s8 b0 : 1;
    s8 b1 : 1;
    s8 : 6;
} Se3B19C;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940) */
typedef struct {
    u8 pad00[0x14];
    Chara *f14;         /* 0x14 */
    u8 pad18[0x68 - 0x18];
    u8 *f68;            /* 0x68 its record (byte 5: the voice set) */
    u8 pad6C[0xC0 - 0x6C];
} Se3E; /* 0xC0 */
extern Se3E D_004F5940[];       /* = D_004E5BE0.e */

/* an x / z pair (func_00191510) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) Se3XZ;

/* ---- externs ---- */

extern f32 D_0038F0C0[];        /* .rodata the sound lengths of bank 0 */
extern f32 D_0038F100[];        /* bank 1 */
extern f32 D_0038F1A0[];        /* bank 2 */
extern f32 D_0038F2D0[];        /* bank 3 */
extern f32 D_0038F350[];        /* bank 4 / 0x4E..0x64 */
extern f32 D_0038F390[];        /* bank 5 / 0x65..0x80 */
extern f32 D_0038F3D0[];        /* bank 6 / 0x81..0x98 */
extern f32 D_0038F400[];        /* bank 7 / 0x99..0xB4 */
extern f32 D_0038F4C0[];        /* bank 8 */
extern Se3Cam *D_0058D380[];    /* .bss ev_config's camera pointer (tu_001DEA00.c: TdeCam *) */
extern int D_004E2E50[];        /* .bss game state word: two players */
extern int D_004E2FB4[];        /* .bss game state word: the stage set's mode (StgAmbient.c) */

void func_001145F0(Se3Lis *l);
void func_00114650(Se3Lis *l);
void func_001147C0(Se3Obj *o);
void func_00114820(Se3Obj *o, f32 a, f32 b, f32 c, f32 d);
void func_00114840(Se3Obj *o, Se3Lis *l);
void func_00114C40(Se3Voice *v);
void func_00114C80(Se3Voice *v, Se3Obj *o);
void func_00115040(int);                    /* (SeManager.c) */
void func_002447F0(int id, int a1, int a2, int a3, int a4);    /* SeManager.c: set */
void func_00245100(void);                   /* SeManager.c */
void func_001FA780(void *g);                /* SecretsScene.c: ground probe */
int func_00190910(void *pos, int mask);     /* tu_00190780 (StgAmbient.c) */

/* this unit's functions, as they are called before their definitions (the others are in
   tu_002E9440.h) */
int func_002EA880(int se);
static int func_002EA910(u32 obj, int se, int flag);
static void func_002E9440(Se3Obj *o, Se3Voice *v, int k);

/* ---- helpers ---- */

static inline u32 se3_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* the banks 4..7 stand for the banks SeManager loaded (q->f2C..f38) */
static inline int se3_remap(int se) {
    int k = se & 0xFF;
    int b = se >> 8;
    Se3Queue *q = &D_0059AAB8;
    int r;
    switch (b) {
    case 4:
        r = (q->f2C << 8) + k;
        break;
    case 5:
        r = (q->f30 << 8) + k;
        break;
    case 6:
        r = (q->f34 << 8) + k;
        break;
    case 7:
        r = (q->f38 << 8) + k;
        break;
    default:
        r = (b << 8) + k;
        break;
    }
    return r;
}

/* the same with the bank first (the ambient functions; func_002EA880 has the order above) */
static inline int se3_remap2(int se) {
    int b = se >> 8;
    int k = se & 0xFF;
    Se3Queue *q = &D_0059AAB8;
    int r;
    switch (b) {
    case 4:
        r = (q->f2C << 8) + k;
        break;
    case 5:
        r = (q->f30 << 8) + k;
        break;
    case 6:
        r = (q->f34 << 8) + k;
        break;
    case 7:
        r = (q->f38 << 8) + k;
        break;
    default:
        r = (b << 8) + k;
        break;
    }
    return r;
}

/* an enum local is not constant-propagated: func_002EB560 keeps `li 0x508; sra 8` */
enum Se3Se { SE3_SE_508 = 0x508 };

/* sounds that are played without a position */
static inline int se3_flat(int se) {
    int b = se >> 8;
    switch (b) {
    case 5:
    case 3:
    case 8:
        return 1;
    }
    switch (se) {
    case 0xB:
    case 0x23C:
        return 1;
    }
    return 0;
}

/* ---- functions ---- */

//@ func_002E9440 0x2E9440
static void func_002E9440(Se3Obj *o, Se3Voice *v, int k) {
    Se3Work *w;

    if (v->se == o->se) {
        o->se = 0xFF;
    }
    func_00244840(v->se, k);
    if (v->obj >= 0xF3) {
        func_002E9ED0(v->obj);
    }
    v->obj = 0x107;
    if (o->n > 0) {
        o->n--;
    }
    w = &D_005C5E20;
    if (D_005C5E20.voiceCur > 0) {
        w->voiceCur--;
    }
}

/* the per-frame update of the 100 voices: follow the source (func_00114C80), pitch and pan
   offsets (bank 1 gets a random pitch / volume once), clamp, play or update, count down.
   Matched in batch 155 (48.5% in batch 154): `o` block-local in the loop (o s3 above the
   hoisted c1 s2), c1 a pointer to the bit byte set in the for-init after i / v, the switch
   re-reading v->se through a volatile (the original loads it twice), the cases in the order
   0x125, 0x124, 0x127, 0x126, D_004E2F70[0] read at its two uses, `p += o->f5C` first. */
//@ func_002E94F0 0x2e94f0
static void func_002E94F0(void) {
    Se3B19C *c1;
    u32 i;
    Se3Voice *v;
    Se3Queue *q;
    int b;
    int x;
    int y;
    int p;

    for (i = 0, v = D_005C5E20.voice, c1 = (Se3B19C *)((u8 *)&D_00484350[1] + 0x19C); i < 100; i++, v++) {
        Se3Obj *o;

        if (v->obj == 0x107) {
            continue;
        }
        o = &D_005C5E20.obj[v->obj];
        if (o->src == NULL) {
            v->t = 0.0f;
        } else {
            func_00114C80(v, o);
            q = (Se3Queue *)&D_0059AAB8;
            b = v->se >> 8;
            if (b != q->f34 && b != q->f38) {
                p = v->f14 + o->f58;
                x = v->f0C;
                y = v->f10;
                if (!(D_004E2F70[0] & 8)) {
                    if (D_00484350[0].b19C_1 || ((D_004E2F70[0] & 2) && c1->b1)) {
                        if (b >= 0x3F && b < 0x4A) {
                            p -= 0x400;
                        }
                    }
                }
                if (b == 1) {
                    switch (*(volatile int *)&v->se) {
                    case 0x125:
                    case 0x124:
                    case 0x127:
                    case 0x126:
                        break;
                    default:
                        if (!v->on) {
                            o->f5C = se3_rand() % 0x600 - 0x200;
                            o->f60 = se3_rand() % 20 + 0x5A;
                        }
                        p += o->f5C;
                        x = x * o->f60 / 100;
                        y = y * o->f60 / 100;
                        break;
                    }
                }
                v->f0C = MAX(MIN(0x3FFF, x), -0x3FFF);
                v->f10 = MAX(MIN(0x3FFF, y), -0x3FFF);
                v->f14 = MAX(MIN(0x2000, p), 0x800);
            }
            if (v->on) {
                func_002447F0(v->se, i + 1, v->f0C, v->f10, v->f14);
            } else {
                func_00244890(v->se, i + 1, v->f0C, v->f10, v->f14);
                v->on = 1;
            }
            if (v->t < 100.0f) {
                v->t -= 0.016666668f;
            }
        }
        if (v->t <= 0.0f) {
            func_002E9440(o, v, i + 1);
        }
    }
}

//@ func_002E98B0 0x2E98B0
static int func_002E98B0(u32 obj, int se) {
    u32 i;
    u32 k;
    Se3Voice *v;
    int b;
    int n;
    f32 t;
    Se3Work *w = &D_005C5E20;

    if (D_005C5E20.voiceCur >= 100) {
        return 0;
    }
    k = w->voiceCur;
    for (i = 0; i < 100; i++) {
        v = &w->voice[k];
        if (v->obj == 0x107) {
            v->obj = obj;
            v->se = se;
            b = se >> 8;
            n = se & 0xFF;
            if (b == 0) {
                t = D_0038F0C0[n];
            } else if (b == 1) {
                t = D_0038F100[n];
            } else if (b == 2) {
                t = D_0038F1A0[n];
            } else if (b == 4 || (b >= 0x4E && b < 0x65)) {
                t = D_0038F350[n];
            } else if (b == 5 || (b >= 0x65 && b < 0x81)) {
                t = D_0038F390[n];
            } else if (b == 6 || (b >= 0x81 && b < 0x99)) {
                t = D_0038F3D0[n];
            } else if (b == 7 || (b >= 0x99 && b < 0xB5)) {
                t = D_0038F400[n];
            } else if (b >= 9 && b < 0x4E) {
                t = 5.0f;
            } else if (b == 3) {
                t = D_0038F2D0[n];
            } else if (b == 8) {
                t = D_0038F4C0[n];
            } else {
                t = 0.0f;
            }
            v->t = t;
            v->on = 0;
            break;
        }
        k++;
        if (k >= 100) {
            k = 0;
        }
    }
    if (i >= 100) {
        return 0;
    }
    w->voiceCur++;
    return 1;
}

//@ func_002E9B50 0x2E9B50
static void func_002E9B50(void) {
    u32 i;
    Se3Voice *v;
    Se3Obj *o;

    for (i = 0; i < 100; i++) {
        v = &D_005C5E20.voice[(int)i];
        v->obj = 0x107;
        func_00114C40(v);
        v->f00 = 1.0f;
    }
    D_005C5E20.voiceCur = 0;
    for (i = 0; i < 0x107; i++) {
        o = &D_005C5E20.obj[i];
        o->n = 0;
    }
}

//@ func_002E9C40 0x2E9C40
static void func_002E9C40(void) {
    u32 i;
    Se3Lis *l0;
    Se3Lis *l1;
    Se3Obj *o;
    Se3Lis *l;
    QVec v;
    f32 x, y, z;

    l0 = &D_005C5E20.lis[0];
    l1 = &D_005C5E20.lis[1];
    for (i = 0, o = D_005C5E20.obj; i < 0x107; i++, o++) {
        if (o->src != NULL && o->n > 0) {
            vu0CopyVector(&v, o->src);
            z = v.z;
            y = v.y;
            x = v.x;
            o->px = x;
            o->py = y;
            o->pz = z;
            /* the nearer listener hears it */
            if (l1->src != NULL) {
                if (vu0Distance2(&v, l0->src) < vu0Distance2(&v, l1->src)) {
                    l = l0;
                } else {
                    l = l1;
                }
            } else {
                l = l0;
            }
            func_00114840(o, l);
        }
    }
}

//@ func_002E9DB0 0x2E9DB0
static int func_002E9DB0(u32 obj, int se) {
    Se3Obj *o = &D_005C5E20.obj[obj];
    if (o->src != NULL && func_002E98B0(obj, se)) {
        o->n++;
        return 1;
    }
    return 0;
}

//@ func_002E9E20 0x2E9E20
void func_002E9E20(u32 obj, f32 a, f32 b, f32 c, f32 d, f32 e) {
    Se3Obj *o;
    if (obj < 0x107) {
        o = &D_005C5E20.obj[obj];
        o->f58 = se3_rand() % 100 - 50;
        o->f60 = 0;
        o->f5C = 0;
        o->se = 0xFF;
        func_00114820(o, b, c, a, d);
        o->f28 = e;
    }
}

//@ func_002E9ED0 0x2E9ED0
void func_002E9ED0(u32 obj) {
    Se3Obj *o;
    Se3Work *w;

    if (obj < 0xF3 || obj >= 0x107) {
        return;
    }
    func_002E9E20(obj, 100.0f, 600.0f, 3000.0f, 3600.0f, 1.0f);
    w = &D_005C5E20;
    o = &w->obj[obj];
    if (o->src != NULL) {
        o->src = NULL;
        if (D_005C5E20.objCur > 0) {
            w->objCur--;
        }
    }
}

//@ func_002E9FA0 0x2E9FA0
static void func_002E9FA0(void) {
    u32 i;
    for (i = 0xF3; i < 0x107; i++) {
        if (D_005C5E20.obj[i].src != NULL) {
            func_002E9ED0(i);
        }
    }
}

//@ func_002EA000 0x2EA000
static u32 func_002EA000(QVec *pos) {
    u32 i;
    u32 k;
    Se3Obj *o;
    Se3Work *w = &D_005C5E20;

    if (D_005C5E20.objCur >= 0x107) {
        return 0x107;
    }
    k = w->objCur;
    for (i = 0xF3; i < 0x107; i++) {
        o = &w->obj[k];
        if (o->src == NULL) {
            o->src = pos;
            o->n = 0;
            break;
        }
        k++;
        if (k >= 0x107) {
            k = 0xF3;
        }
    }
    if (i >= 0x107) {
        return 0x107;
    }
    w->objCur++;
    return k;
}

//@ func_002EA0C0 0x2EA0C0
static void func_002EA0C0(void) {
    u32 i;
    Se3Obj *o;

    for (i = 0x8F; i < 0xF3; i++) {
        o = &D_005C5E20.obj[i];
        o->src = NULL;
    }
}

//@ func_002EA130 0x2EA130
void func_002EA130(u32 obj, QVec *pos, int se) {
    Se3Obj *o;

    if (obj < 0x8F || obj >= 0xF3) {
        return;
    }
    o = &D_005C5E20.obj[obj];
    o->src = pos;
    o->n = 0;
    switch (se) {
    case 0x403:
        func_002E9E20(obj, 1.0f, 300.0f, 23000.0f, 25000.0f, 0.5f);
        break;
    case 0x600:
    case 0x601:
    case 0x602:
    case 0x603:
    case 0x604:
    case 0x605:
    case 0x606:
        func_002E9E20(obj, 0.0f, 600.0f, 4000.0f, 7500.0f, 0.5f);
        break;
    default:
        func_002E9E20(obj, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
        break;
    }
}

//@ func_002EA290 0x2EA290
static void func_002EA290(void) {
    u32 i;
    Se3Voice *v;
    Se3Obj *o;

    for (i = 0, v = D_005C5E20.voice; i < 100; i++, v++) {
        if (v->obj < 0x8F) {
            v->t = 0.0f;
            func_002E9440(&D_005C5E20.obj[v->obj], v, i + 1);
        }
    }
    for (i = 0; i < 0x8F; i++) {
        o = &D_005C5E20.obj[i];
        o->src = NULL;
    }
}

//@ func_002EA390 0x2EA390
static void func_002EA390(u32 obj, QVec *pos) {
    Se3Obj *o;
    if (obj < 0x8F) {
        o = &D_005C5E20.obj[obj];
        o->src = pos;
        o->n = 0;
        func_002E9E20(obj, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
    }
}

//@ func_002EA400 0x2EA400
static void func_002EA400(void) {
    u32 i;
    Se3Obj *o;

    for (i = 0; i < 0x107; i++) {
        o = &D_005C5E20.obj[i];
        o->src = NULL;
        o->n = 0;
        func_001147C0(o);
        o->f30 = 1.0f;
        o->f20 = 600.0f;
        o->f24 = 3000.0f;
        o->f28 = 1.0f;
    }
}

//@ func_002EA480 0x2EA480
static void func_002EA480(void) {
    int i;
    Se3Lis *l;
    QVec p;
    QVec d;
    f32 x, y, z;
    Se3Cam *c;

    for (i = 0; i < 2; i++) {
        l = &D_005C5E20.lis[i];
        if (l->src != NULL) {
            vu0CopyVector(&p, l->src);
            z = p.z;
            y = p.y;
            x = p.x;
            l->px = x;
            l->py = y;
            l->pz = z;
            if (D_004E2F70[0] & 0x100000) {
                c = &D_0058D380[0][i];
                vu0Normalize(&d, &c->dir);
            } else {
                vu0Normalize(&d, &((Se3Cam *)D_004C4130)[i].dir);
            }
            if (0.0f == d.x && 0.0f == d.y && 0.0f == d.z) {
                vu0CopyVector(&d, (void *)0x70000020); /* the scratchpad's default direction */
            }
            z = d.z;
            y = d.y;
            x = d.x;
            l->dx = x;
            l->dy = y;
            l->dz = z;
            l->ux = 0.0f;
            l->uy = -1.0f;
            l->uz = 0.0f;
            func_00114650(l);
        }
    }
}

//@ func_002EA650 0x2EA650
static void func_002EA650(void) {
    D_005C5E20.lis[1].src = NULL;
    D_005C5E20.lis[0].src = NULL;
}

//@ func_002EA670 0x2EA670
static void func_002EA670(int k, QVec *p) {
    Se3Lis *l = &D_005C5E20.lis[k];
    l->src = p;
}

//@ func_002EA690 0x2EA690
static void func_002EA690(void) {
    int i;
    Se3Lis *l;

    for (i = 0; i < 2; i++) {
        l = &D_005C5E20.lis[i];
        l->src = NULL;
        func_001145F0(l);
        l->dx = 0.0f;
        l->dy = 0.0f;
        l->dz = 1.0f;
        l->ux = 0.0f;
        l->uy = -1.0f;
        l->uz = 0.0f;
        l->f84 = 1.0f;
    }
}

//@ func_002EA700 0x2EA700
static void func_002EA700(void) {
    int i;
    Se3Tm *t;

    for (i = 0, t = D_005C5E20.tm; i < 4; i++, t++) {
        if (t->t > 0) {
            if (--t->t <= 0) {
                if (t->obj < 0x107) {
                    if (D_005C5E20.obj[t->obj].src == NULL) {
                        t->t = 0;
                    } else {
                        func_002EB0E0(t->obj, t->se);
                    }
                }
            }
        }
    }
}

//@ func_002EA7A0 0x2EA7A0
static void func_002EA7A0(int k, QVec *pos, int se, int t) {
    Se3Tm *m = &D_005C5E20.tm[k];
    vu0CopyVector(&m->pos, pos);
    m->obj = func_002EA000(&m->pos);
    m->se = se;
    m->t = t;
}

//@ func_002EA7F0 0x2EA7F0
static int func_002EA7F0(void) {
    int i;
    Se3Tm *t = D_005C5E20.tm;

    for (i = 0; i < 4; i++, t++) {
        if (t->t <= 0) {
            break;
        }
    }
    return i;
}

//@ func_002EA830 0x2EA830
static void func_002EA830(void) {
    int i;
    Se3Tm *t = D_005C5E20.tm;

    for (i = 0; i < 4; i++, t++) {
        t->obj = 0x107;
        t->se = 0xFF;
        t->t = 0;
    }
}

//@ func_002EA880 0x2EA880
int func_002EA880(int se) {
    return se3_remap(se);
}

/* plays sound se on object obj: positionless sounds at once; bank 1 / 2 sounds once per frame
   (bits in the queue; object 0 may repeat a bank-1 sound), then the bank remap and the voice.
   Matched in batch 155 (85.1% in batch 154): the doubled test gives the original's
   `beqz a0; bnez a0` pair, and case 2 falls into `default:` / `set:` (one shared `ok = 1`,
   which the default's branch copies into its delay slot). */
//@ func_002EA910 0x2ea910
static int func_002EA910(u32 obj, int se, int flag) {
    Se3Queue *q;
    int b;
    int k;
    int first;
    int ok;
    u64 m;

    b = se >> 8;
    if (se3_flat(se)) {
        func_00244890(func_002EA880(se), 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    k = se & 0xFF;
    if (obj == 0 || obj == 0) {
        first = 1;
    } else {
        first = 0;
    }
    q = &D_0059AAB8;
    switch (b) {
    case 1:
        if (!first && (q->f20 & (1L << k))) {
            ok = 0;
            break;
        }
        q->f20 |= 1L << k;
        goto set;
    case 2:
        m = 1L << (k & 0x3F);
        if ((m & q->f00[k >> 6]) || (q->f10[k >> 6] & m)) {
            ok = 0;
            break;
        }
        q->f00[k >> 6] |= m;
    default:
    set:
        ok = 1;
        break;
    }
    if (!ok) {
        return 0;
    }
    if (flag) {
        se = se3_remap(se);
    }
    if ((se >> 8) >= 0xB5) {
        return 0;
    }
    return func_002E9DB0(obj, se);
}

//@ func_002EAB30 0x2EAB30
void func_002EAB30(u32 obj, int se) {
    int id;
    u32 i;
    Se3Voice *v;

    if (obj >= 0x107) {
        return;
    }
    if (se3_flat(se)) {
        func_00244840(se, 0);
        return;
    }
    id = se3_remap(se);
    for (i = 0; i < 100; i++) {
        v = &D_005C5E20.voice[(int)i];
        if (v->obj == obj && v->se == id) {
            v->t = 0.0f;
            func_002E9440(&D_005C5E20.obj[v->obj], v, i + 1);
        }
    }
}

//@ func_002EACD0 0x2EACD0
int func_002EACD0(int se, int a, void *pos) {
    u32 h;
    Se3Obj *o;
    QVec *p;

    h = func_002EA000(pos);
    if (h == 0x107) {
        return 0x107;
    }
    o = &D_005C5E20.obj[h];
    if (!a) {
        p = &D_005C5E20.pos[h - 0xF3];
        vu0CopyVector(p, pos);
        o->src = p;
    }
    if (func_002EA910(h, se, 1)) {
        return h;
    }
    func_002E9ED0(h);
    return 0x107;
}

//@ func_002EAD90 0x2EAD90
void func_002EAD90(u32 obj) {
    Se3Obj *o = &D_005C5E20.obj[obj];
    o->se = 0xFF;
}

//@ func_002EADC0 0x2EADC0
void func_002EADC0(u32 obj, int k) {
    Se3Obj *o;
    Se3Queue *q;
    int side;
    int bank;
    int r;
    u32 n;
    int ok;
    int f;
    int m;
    int slot[2];
    QVec p;
    QVec d;
    QVec *cd;

    if (obj >= 0x7A) {
        return;
    }
    o = &D_005C5E20.obj[obj];
    if (o->se != 0xFF) {
        func_002EAB30(obj, o->se);
        o->se = 0xFF;
    }
    if (obj == 0) {
        side = 0;
    } else if (obj == 1) {
        side = 1;
    } else {
        side = 2;
    }
    if (side != 2) {
        bank = D_0059AA9C[side];
        if ((u32)(k - 5) < 2) {
            for (n = 0; n < 2; n++) {
                r = func_002EA7F0();
                if (r >= 4) {
                    break;
                }
                slot[n] = r;
                D_005C5E20.tm[r].t = 1;
            }
            if (n >= 2) {
                o->se = (bank << 8) + k;
                cd = &((Se3Cam *)D_004C4130)[side].dir;
                vu0OuterProduct(&d, cd, &SPR(QVec, 0x10));
                vu0Normalize(&d, &d);
                vu0ScaleVector(&d, &d, 150.0f);
                for (n = 0; n < 2; n++) {
                    vu0AddVector(&p, o->src, &d);
                    func_002EA7A0(slot[n], &p, o->se, n * 4 + 1);
                    vu0ScaleVector(&d, &d, -1.0f);
                }
                return;
            }
        }
    } else {
        q = (Se3Queue *)&D_0059AAB8;
        ok = 1;
        m = 1 << k;
        f = q->f28;
        if (f & m) {
            ok = 0;
        } else {
            q->f28 = f | m;
        }
        if (!ok) {
            return;
        }
        r = ((Se3E *)&((Big4E5BE0 *)&D_004E5BE0)->e[obj])->f68[5];
        if (r < 0 || r >= 0x2B) {
            bank = 0xB5;
        } else {
            bank = r + 0x23;
        }
        if (bank == 0x46 && se3_rand() % 3 == 0) {
            bank = 0x45;
        }
    }
    o->se = (bank << 8) + k;
    func_002EA910(obj, o->se, 0);
}

//@ func_002EB0E0 0x2EB0E0
void func_002EB0E0(u32 obj, int se) {
    if (obj < 0x107) {
        func_002EA910(obj, se, 1);
    }
}

//@ func_002EB110 0x2EB110
static void func_002EB110(Se3Queue *q, Se3Lis *l) {
    u32 i;
    u32 k;
    u32 n;
    QVec *p;
    int *id;
    u8 *kind;
    Se3Obj *o;
    int play;

    p = q->p3C;
    id = q->p40;
    kind = q->p44;
    if (p == NULL || id == NULL || kind == NULL) {
        return;
    }
    n = q->count;
    for (k = 0x8F, i = 0; i < n; i++, k++, p++, id++, kind++) {
        o = &SE3W->obj[k];
        if (o->n > 0) {
            if (o->f34 <= 0.0f && o->f38 <= 0.0f) {
                func_002EAB30(k, *id);
            }
        } else if (vu0Distance(l->src, p) < o->f44) {
            switch (*kind) {
            case 0:
                play = 1;
                break;
            case 1:
                play = se3_rand() % 360 == 60;
                break;
            case 2:
                play = se3_rand() % 600 == 60;
                break;
            case 3:
                play = se3_rand() % 1200 == 60;
                break;
            case 4:
            default:
                play = 0;
                break;
            }
            if (play) {
                func_002EB0E0(k, *id);
            }
        }
    }
}

//@ func_002EB3B0 0x2EB3B0
static void func_002EB3B0(Se3Queue *q, int se) {
    int prev;
    int vol;
    int v;

    if (q->f5C != se) {
        prev = 0xFF;
        vol = 0;
        if (q->f60 != 0xFF) {
            if (q->f60 != se) {
                func_00244840(q->f60, 0);
            } else {
                vol = q->f68;
                prev = q->f60;
            }
        }
        q->f60 = q->f5C;
        q->f68 = q->f64;
        if (prev != 0xFF) {
            q->f5C = prev;
        } else {
            q->f5C = se;
        }
        q->f64 = vol;
        if (!(D_004E2F70[0] & 2)) {
            if (q->f5C == (q->f30 << 8) + 3) {
                func_00115040(2);
            } else {
                func_00115040(0);
            }
        }
    }
    if (q->f5C != 0xFF && q->f64 < 0x2CDC) {
        if (q->f64 == 0) {
            func_00244890(q->f5C, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        v = MIN(q->f64 + 0x26, 0x2CDC);
        q->f64 = v;
        func_002447F0(q->f5C, 0, v, v, 0x1000);
    }
    if (q->f68 > 0) {
        v = q->f68 - 0x26;
        if (v < 0) {
            v = 0;
        }
        q->f68 = v;
        func_002447F0(q->f60, 0, v, v, 0x1000);
        if (q->f68 == 0) {
            func_00244840(q->f60, 0);
            q->f60 = 0xFF;
        }
    }
}

//@ func_002EB560 0x2EB560
static int func_002EB560(Se3Queue *q, Se3Lis *l, int r) {
    Se3Gnd g;
    int on;
    enum Se3Se se;

    g.pos = l->src;
    func_001FA780(&g);
    on = 0;
    if (g.f1D < 10) {
        on = D_0058E1A0[g.f1D];
    }
    if (!on) {
        return r;
    }
    se = SE3_SE_508;
    func_002EB3B0(q, se3_remap2(se));
    return 1;
}

//@ func_002EB670 0x2EB670
static int func_002EB670(Se3Queue *q, Se3Lis *l, int r) {
    int se;

    switch (D_004E2FB4[0]) {
    case 2:
        se = 0x506;
        break;
    case 3:
        se = 0x507;
        break;
    case 5:
        se = 0x50D;
        break;
    default:
        return r;
    }
    if (func_00190910(l->src, 0x100)) {
        return r;
    }
    func_002EB3B0(q, se3_remap2(se));
    return 1;
}

//@ func_002EB7B0 0x2EB7B0
static void func_002EB7B0(Se3Queue *q, int se) {
    int prev;
    int vol;
    int v;

    if (q->f4C != se) {
        prev = 0xFF;
        vol = 0;
        if (q->f50 != 0xFF) {
            if (q->f50 != se) {
                func_00244840(q->f50, 0);
            } else {
                vol = q->f58;
                prev = q->f50;
            }
        }
        q->f50 = q->f4C;
        q->f58 = q->f54;
        if (prev != 0xFF) {
            q->f4C = prev;
        } else {
            q->f4C = se;
        }
        q->f54 = vol;
    }
    if (q->f4C != 0xFF && q->f54 < 0x2CDC) {
        if (q->f54 == 0) {
            func_00244890(q->f4C, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        v = MIN(q->f54 + 0x26, 0x2CDC);
        q->f54 = v;
        func_002447F0(q->f4C, 0, v, v, 0x1000);
    }
    if (q->f58 > 0) {
        v = q->f58 - 0x26;
        if (v < 0) {
            v = 0;
        }
        q->f58 = v;
        func_002447F0(q->f50, 0, v, v, 0x1000);
        if (q->f58 == 0) {
            func_00244840(q->f50, 0);
            q->f50 = 0xFF;
        }
    }
}

//@ func_002EB920 0x2EB920
void func_002EB920(void) {
    Se3Queue *q;
    Se3Work *w;
    Se3XZ xz;
    u8 cell[2];
    int m;
    int r;

    if (D_004E2F70[0] & 0x8000000) {
        return;
    }
    q = &D_0059AAB8;
    w = &D_005C5E20;
    func_00191510(&xz, D_005C5E20.lis[0].src);
    cell[0] = (int)xz.x / 5000;
    cell[1] = (int)xz.z / 5000;
    m = func_0031DDD0(cell);
    if (m == 0) {
        return;
    }
    func_002EB7B0(q, se3_remap2(func_0031DE70(cell, 0)));
    r = func_002EB670(q, &w->lis[0], 0);
    if (!func_002EB560(q, &w->lis[0], r)) {
        func_002EB3B0(q, m == 2 ? se3_remap2(func_0031DE70(cell, 1)) : 0xFF);
    }
    func_002EB110(q, &w->lis[0]);
}

//@ func_002EBB80 0x2EBB80
void func_002EBB80(void) {
    if (D_005C5E20.lis[0].src != NULL) {
        func_002EA700();
        func_002EA480();
        func_002E9C40();
        func_002E94F0();
        func_00245100();
    }
}

//@ func_002EBBD0 0x2EBBD0
void func_002EBBD0(void) {
    func_002E9B50();
    func_002EA830();
}

//@ func_002EBC00 0x2EBC00
void func_002EBC00(void) {
    func_002E9FA0();
    func_002EA290();
    func_002EA0C0();
    func_002EA650();
}

//@ func_002EBC40 0x2EBC40
void func_002EBC40(void) {
    u32 i;

    func_002EA670(0, &D_004F5940[0].f14->f40);
    if (D_004E2F70[0] & 2) {
        if (D_004E2E50[0]) {
            func_002EA670(1, &D_004F5940[1].f14->f40);
        } else {
            func_002EA670(1, &D_004F5940[0].f14->f40);
        }
    }
    for (i = 0; i < 0x8F; i++) {
        func_002EA390(i, &D_004F5940[i].f14->f40);
    }
    func_002E9FA0();
}

//@ func_002EBD00 0x2EBD00
void func_002EBD00(void) {
    D_005C5E20.objCur = 0xF3;
    D_005C5E20.voiceCur = 0;
    func_002EA830();
    func_002EA690();
    func_002EA400();
    func_002E9B50();
}
