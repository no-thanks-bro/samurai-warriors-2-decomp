#include "common.h"
#include "types.h"
#include "vu0.h"
#include "linkdata.h"

typedef QVec Vec;  /* include/types.h */
typedef struct { Vec r[4]; } Mat;
extern int func_001CE5A0(void *, Mat *, int);

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
/* Sony libvifpk form; the constant terms are not merged with an OR already in `vuaddr`
 * (func_001D2F10: `ori 0x8000` then `or` with `lui 0x6C12`) */
#define SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq) \
    ((u32)(vuaddr) | ((u32)(num) << 16) | ((u32)(0x60 | (cmd)) << 24) | ((u32)(irq) << 31))

/* Effect record pools: alloc func_001D1A70 / 1D1B40 / 1D1C10 / 1D1CE0 / 1D1DB0 / 1D1E90
 * (take the first free slot from a rotating index, count down a free counter), free
 * func_001D1B20 / 1D1BF0 / 1D1CC0 / 1D1D90 / 1D1E70 / 1D1F40 (clear the used word, count up).
 * Only the used / index words are pinned; record sizes from the allocators' index scaling. */
typedef struct { u8 pad0[0xF8]; int used; u32 idx; u8 pad100[0x10]; } Fx579BA0;  /* 0x110 x 64 */
/* func_001D1F60 inits one: clear, idx, two packet words {0, 0, 0x11000000, 0x6C040013} */
typedef struct {
    u8 pad0[0x50]; u32 f50[4]; u8 pad60[0x40]; u32 fA0[4]; u8 padB0[0x4C];
    int used; u32 idx; u8 pad104[0x1C];
} Fx5765A0;   /* 0x120 x 48 */
typedef struct { u8 pad0[0x18]; int used; u32 idx; u8 pad20[0x360]; } Fx55F3A0;   /* 0x380 x 96 */
typedef struct { u8 pad0[0x1C]; int used; u32 idx; u8 pad24[0x36C]; } Fx526730;   /* 0x390 x 255 */
/* 0x30 x 128; doubly linked in list FxLists.c/ctail (func_001CB4A0 unlinks and frees);
 * func_001C7180 tests f0 > 1.0f */
typedef struct Fx524F30 {
    f32 f0; u8 pad4[0x14]; struct Fx524F30 *prev; struct Fx524F30 *next;
    int used; u32 idx; u8 pad28[8];
} Fx524F30;

/* effect body embedded in list nodes: at +0x20 in FxNodeA (func_001C9ED0 passes it to the
 * unlink func_001CB6E0), at +0x30 in FxNodeB (func_001C7210 tests/sets bit 0 of 0x2AC);
 * one type for both is an inference */
typedef struct FxSub {
    u8 pad0[0x260]; struct FxSub *prev; struct FxSub *next; u8 pad268[0x44];
    s8 f2AC_0 : 1;
} FxSub;
/* list nodes walked by func_001C9F90 / 1CAFF0 (next at 0x14 / 0x18) */
typedef struct FxNodeA { u8 pad0[0x14]; struct FxNodeA *next; } FxNodeA;
typedef struct FxNodeB {
    f32 f0; u8 pad4[0x14]; struct FxNodeB *next; u8 pad1C[0x14]; FxSub sub;
} FxNodeB;
/* the Fx5743A0 pool record (0x110 x 32; func_001C7A60 frees one through func_001D1CC0):
 * list head/tail pairs at 0x0-0x1C (tails seen for c and d), flags 0x34, owner 0xF0,
 * links 0x108/0x10C of the group list FxGrp.h3/t3 */
typedef struct FxLists {
    FxNodeA *a; u8 pad4[4]; FxNodeB *b; u8 padC[4]; Fx524F30 *c; Fx524F30 *ctail;
    FxSub *d; FxSub *dtail;
    u8 pad20[0x14]; u32 f34;
    u8 pad38[0xB8]; Chara *fF0; u8 padF4[8]; int fFC;
    u32 idx; u8 used; u8 pad105[3]; struct FxLists *prev; struct FxLists *next;
} FxLists;
typedef FxLists Fx5743A0;
/* nodes of the group lists FxGrp.h1 / h2 (func_001CF140, func_001D04A0) */
typedef struct FxN1 { u8 pad0[0x34]; u32 f34; u8 pad38[0xBC]; struct FxN1 *next; } FxN1;
typedef struct FxN2 { u8 pad0[0x34]; u32 f34; u8 pad38[0xE4]; struct FxN2 *next; } FxN2;
/* D_0057EA50[SPR 0xD60]: one record per draw group (0x350) */
typedef struct {
    u8 pad0[0xF4]; FxN1 *h1; u8 padF8[0x134]; FxN2 *h2; u8 pad230[0x10C];
    FxLists *h3; u8 pad340[8]; FxLists *t3; u8 pad34C[4];
} FxGrp;
extern FxGrp D_0057EA50[];
extern Fx579BA0 D_00579BA0[64];  /* the pools (.bss) */
extern Fx5765A0 D_005765A0[48];
extern Fx5743A0 D_005743A0[32];
extern Fx55F3A0 D_0055F3A0[96];
extern Fx526730 D_00526730[255];
extern Fx524F30 D_00524F30[128];
extern u32 D_0039C560;  /* free counts (.sbss) */
extern u32 D_0039C534;
extern u32 D_0039C554;
extern u32 D_0039C54C;
extern u32 D_0039C544;
extern u32 D_0039C53C;
extern u32 D_0039C55C;  /* rotating start index of each pool (.sbss) */
extern u32 D_0039C558;
extern u32 D_0039C550;
extern u32 D_0039C548;
extern u32 D_0039C540;
extern u32 D_0039C538;

/* effect object: f298 advanced by func_001C8C70 */
typedef struct { u8 pad0[0x298]; f32 f298; } FxBig;
/* its parameter block (func_001C8C70) */
typedef struct { u8 pad0[4]; int f4; int f8; u8 padC[0x18]; f32 f24; } FxAnim;
/* object stepped by func_001C75D0 until its state word f40 reaches 2 (func_001CF670) */
typedef struct { u8 pad0[0x40]; u32 f40; } FxObj;

void func_001C6870(void);
void func_0034B080(void);
void func_00223080(void);
void func_00235C00(void);
void func_001C75D0(void *o);
void func_001C9ED0(FxLists *l, FxNodeA *n);
void func_001CAF30(FxLists *l, FxNodeB *n);
void func_001CB4A0(FxLists *l, Fx524F30 *n);
int func_001CD5A0(int id, Chara *o, int a2, int b, int c, int f);
void func_0034A9B0(void);  /* called in a row by func_001C6AB0 */
void func_00210E40(void);
void func_00222F60(void);
void func_002359A0(void);
void func_00257940(void);
void func_002ECBE0(void);
void func_00249C70(void);
void func_002F4DD0(void);
void func_00352B50(void);
void func_0034AB30(void);  /* called in a row by func_001CFA50 */
void func_002118E0(void);
void func_002181C0(void);
void func_002230E0(void);
void func_00235C60(void);
void func_001CF860(void);
void func_001C7760(void);  /* draws the group selected by SPR 0xD60 */
void func_00258760(void);
void func_001CB250(FxLists *l, Fx524F30 *n);
void func_001D1F40(Fx524F30 *p);
void func_001CAC20(FxLists *l, FxNodeB *n);
void func_00249E00(int side, FxLists *o);
void func_001C9F90(FxLists *l);
void func_001CAFF0(FxLists *l);
void func_001CB530(FxLists *l);
void func_001D1CC0(Fx5743A0 *p);
void *func_001D00C0(void *pk, void *node);
extern void *D_0039C57C;  /* .sbss buffers released by func_001CDC70 */
extern void *D_0039C588;
extern void *D_0057E7C0[4];  /* .bss */
u32 func_00100FB0(void);
extern int D_0039C570;  /* .sbss */
extern u32 D_00581C00[];  /* .bss, lui-addressed words + packet buffer (func_001D2C50) */
extern u32 D_00581C04[];
extern u32 D_00581C08[];
extern u32 D_00581C0C[];
extern u8 D_00581C10[];
extern u8 D_00581C50[];
extern u8 D_00581C60[];
void func_001D0230(void);
void func_001D0280(void);
void func_001D0E10(void);
void func_00106C80(void *p, int a, int b, int c, int d, int e, int f, int g);
extern int D_0057EA20[];  /* .bss */
extern int D_0039C564;  /* .sbss */
extern int D_0039C568;
void *func_001D01A0(void *p);
void *func_001D2970(void *p, int a);
void *func_001D2CD0(void *p, void *a, void *b, void *c);
void *func_001D3350(void *p);
extern int D_0039C0C8;  /* .sdata: last value written by func_001D2B00 / func_001D2BA0 */
extern int D_0039C0CC;  /* (reset by func_001D3420) */
extern u32 D_0039C0D0;
extern int D_0039C0D4;
extern u8 D_00378450[];  /* .rodata (func_001D3420) */
extern u8 D_00378480[10][0x20];  /* .rodata 0x140, packet blocks (only func_001D2B00) */
extern u8 D_003785C0[];  /* .rodata 0x20 each, right after D_00378480 (only func_001D2BA0) */
extern u8 D_003785E0[];
extern u8 D_00364B40[];  /* .data, passed to func_001D2CD0 */
extern u8 D_00364B60[];
extern u8 D_00364B80[];

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6780);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6870);

//@ func_001C6AB0 0x1c6ab0
void func_001C6AB0(void) {
    func_0034A9B0();
    func_00210E40();
    func_00222F60();
    func_002359A0();
    func_00257940();
    func_002ECBE0();
    func_00249C70();
    func_002F4DD0();
    func_00352B50();
}

//@ func_001C6B10 0x1c6b10
void func_001C6B10(void) {
    func_0034B080();
    func_00223080();
    func_00235C00();
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6B40);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6C10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6CD0);

//@ func_001C6DE0 0x1c6de0
void func_001C6DE0(void) {
    D_0039C570 = 0;
    SPR(int, 0xD60) = 9;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 6;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 14;
    func_001C7760();
    SPR(int, 0xD60) = 7;
    func_001C7760();
    SPR(int, 0xD60) = 8;
    func_001C7760();
    func_00258760();
}

//@ func_001C6E70 0x1c6e70
void func_001C6E70(void) {
    D_0039C570 = 0;
    SPR(int, 0xD60) = 2;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 11;
    func_001C7760();
    SPR(int, 0xD60) = 12;
    func_001C7760();
    SPR(int, 0xD60) = 3;
    func_001C7760();
    func_001C6B10();
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6EF0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C70B0);

//@ func_001C7180 0x1c7180
void func_001C7180(FxLists *l) {
    Fx524F30 *n = l->c;
    while (n != NULL) {
        if (n->f0 > 1.0f) {
            func_001CB4A0(l, n);
        } else {
            func_001CB250(l, n);
        }
        n = n->next;
    }
}

//@ func_001C7210 0x1c7210
void func_001C7210(FxLists *l) {
    FxNodeB *n = l->b;
    while (n != NULL) {
        FxSub *s = &n->sub;
        if (n->f0 > 1.0f) {
            if (s->f2AC_0) {
                func_001CAF30(l, n);
            } else {
                s->f2AC_0 = 1;
            }
        } else {
            func_001CAC20(l, n);
        }
        n = n->next;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C72C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7400);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C75D0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7760);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7890);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7970);

//@ func_001C7A60 0x1c7a60
void func_001C7A60(FxLists *o) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    if (o->fFC != 0) {
        func_00249E00(o->fF0->f14E, o);
    }
    o->prev->next = o->next;
    if (g->t3 == o) {
        g->t3 = o->prev;
    }
    if (o->next != NULL) {
        o->next->prev = o->prev;
    }
    func_001C9F90(o);
    func_001CAFF0(o);
    func_001CB530(o);
    func_001D1CC0(o);
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7B10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7D40);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7E30);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8660);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C87A0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8A70);

//@ func_001C8C70 0x1c8c70
void func_001C8C70(FxBig *o, FxAnim *s) {
    if (SPR(int, 0xD68) != 0) {
        o->f298 += s->f24 * SPR(f32, 0xD6C);
    } else {
        o->f298 += s->f24;
    }
    if (o->f298 > (f32)(s->f8 * s->f4 - 1)) {
        o->f298 = 0.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8CF0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8E10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9020);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9260);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9780);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C99C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9D30);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9DC0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9ED0);

//@ func_001C9F90 0x1c9f90
void func_001C9F90(FxLists *l) {
    FxNodeA *n = l->a;
    while (n != NULL) {
        func_001C9ED0(l, n);
        n = n->next;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C9FE0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CA580);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CA730);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CA8D0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CAB10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CAC20);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CAF30);

//@ func_001CAFF0 0x1caff0
void func_001CAFF0(FxLists *l) {
    FxNodeB *n = l->b;
    while (n != NULL) {
        func_001CAF30(l, n);
        n = n->next;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB040);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB250);

//@ func_001CB4A0 0x1cb4a0
void func_001CB4A0(FxLists *l, Fx524F30 *n) {
    if (l->c == n) {
        l->c = n->next;
        if (n->next != NULL) {
            n->next->prev = NULL;
        }
        if (l->ctail == n) {
            l->ctail = NULL;
        }
    } else if (l->ctail == n) {
        l->ctail = n->prev;
        l->ctail->next = NULL;
    } else {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    }
    func_001D1F40(n);
}

//@ func_001CB530 0x1cb530
void func_001CB530(FxLists *l) {
    Fx524F30 *n = l->c;
    while (n != NULL) {
        func_001CB4A0(l, n);
        n = n->next;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB580);

//@ func_001CB6E0 0x1cb6e0
void func_001CB6E0(FxLists *l, FxSub *n) {
    int h = n == l->d;
    int t = n == l->dtail;
    if (!h && !t) {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    } else if (h && t) {
        l->d = NULL;
        l->dtail = NULL;
    } else if (h) {
        l->d = n->next;
        l->d->prev = NULL;
    } else if (t) {
        l->dtail = n->prev;
        l->dtail->next = NULL;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB770);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB930);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CBB90);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CBF50);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CC1C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CC290);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CC370);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CC4A0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CC550);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CC770);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CCA20);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CCC00);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CCD70);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CCEA0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD000);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD1C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD380);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD4E0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD5A0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD830);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CD8E0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CDAA0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CDB60);

//@ func_001CDC70 0x1cdc70
void func_001CDC70(void) {
    u32 i;
    func_00102FD0(0);
    if (D_0039C57C != NULL) {
        func_00102E90(D_0039C57C);
        D_0039C57C = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (D_0057E7C0[i] != NULL) {
            func_00102E90(D_0057E7C0[i]);
            D_0057E7C0[i] = NULL;
        }
    }
    func_00102FD0(1);
    if (D_0039C588 != NULL) {
        func_00102E90(D_0039C588);
        D_0039C588 = NULL;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CDD10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CE200);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CE350);

//@ func_001CE460 0x1ce460
void func_001CE460(void) {
    func_001C6870();
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CE480);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CE5A0);

//@ func_001CE720 0x1ce720
int func_001CE720(void *p, Vec *pos, Vec *dir, int x) {
    Mat m;
    int r = 0;
    if (pos != NULL) {
        if (dir == NULL) {
            vu0TransMatrix(&m, (Mat *)0x70000000, pos);
        } else {
            vu0Micro50(&m, dir, pos);
        }
        r = func_001CE5A0(p, &m, x);
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CE7B0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CE920);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CEB30);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CECA0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CEE10);

//@ func_001CEF70 0x1cef70
void func_001CEF70(int id, Chara *o, int b, int c) {
    if (o != NULL) {
        func_001CD5A0(id, o, 0, b, c, 1);
    }
}

//@ func_001CEFA0 0x1cefa0
int func_001CEFA0(int id, Chara *o, int b, int c) {
    int r;
    if (o != NULL) {
        r = func_001CD5A0(id, o, 0, b, c, 0);
    } else {
        r = 0;
    }
    if (!(c & 1)) {
        r = 0;
    }
    return r;
}

//@ func_001CF000 0x1cf000
int func_001CF000(int id, int x, int b, int c) {
    int r;
    if (x != 0) {
        r = func_001CD5A0(id, NULL, x, b, c, 0);
    } else {
        r = 0;
    }
    if (!(c & 1)) {
        r = 0;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF060);

//@ func_001CF140 0x1cf140
void func_001CF140(int k) {
    int old = SPR(int, 0xD60);
    FxGrp *g;
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    SPR(int, 0xD60) = k;
    g = &D_0057EA50[k];
    for (a = g->h1; a != NULL; a = a->next) {
        a->f34 |= 0x800;
    }
    for (b = g->h2; b != NULL; b = b->next) {
        b->f34 |= 0x800;
    }
    for (c = g->h3; c != NULL; c = c->next) {
        c->f34 |= 0x800;
    }
    SPR(int, 0xD60) = old;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF1F0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF320);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF3D0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF4E0);

//@ func_001CF670 0x1cf670
void func_001CF670(FxObj *o) {
    while (o->f40 < 2) {
        func_001C75D0(o);
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF6C0);

//@ func_001CF850 0x1cf850
int func_001CF850(void *a, void *b, void *c, int *done) {
    *done = 1;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF860);

//@ func_001CFA50 0x1cfa50
void func_001CFA50(void) {
    int s = D_0039C564;
    if (s != 4 && ((s != 1) & (s != 3))) {
        func_0034AB30();
        func_002118E0();
        func_002181C0();
        func_002230E0();
        func_00235C60();
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFAC0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFB80);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFCC0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFDB0);

//@ func_001D0060 0x1d0060
void func_001D0060(int a) {
    if (D_0057EA20[0] != 0) {
        D_0039C568 = a;
        func_001CF860();
        func_001D0230();
        SPR(int, 0xD60) = 4;
        func_001D0E10();
        func_001D0280();
    }
    SPR(int, 0xD60) = 0;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D00C0);

/* packet pointer advanced through inline returns: the original's return value is
 * `addiu v0,s0,0x10; addiu v0,v0,0x10` (a plain `q += 2` folds into one add) */
static inline u64 *pk_ad(u64 *q, u64 d, u64 a) {
    q[0] = d;
    q[1] = a;
    return q + 2;
}
static inline u64 *pk_adv(u64 *q) { return q + 2; }

//@ func_001D01A0 0x1d01a0
void *func_001D01A0(void *pp) {
    u32 *p = pp;
    u64 *q;
    u64 z;
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000002;
    q = (u64 *)(p + 4);
    q[0] = 0x1000000000008001;  /* GIF tag: nloop 1, eop, nreg 1, A+D */
    q[1] = 0xE;
    z = (u64)func_00100FB0() | 0x3A000000;  /* ZBUF_1 */
    q = pk_adv(q);
    return pk_ad(q, z, 0x4E);
}

//@ func_001D0230 0x1d0230
void func_001D0230(void) {
    void *p = func_001D3350(SPR(void *, 0x158));
    SPR(void *, 0x158) = func_001D2CD0(p, D_00364B60, D_00364B40, D_00364B80);
}

//@ func_001D0280 0x1d0280
void func_001D0280(void) {
    SPR(void *, 0x158) = func_001D01A0(SPR(void *, 0x158));
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D02B0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D03A0);

//@ func_001D04A0 0x1d04a0
void func_001D04A0(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    void *pk = SPR(void *, 0x158);
    FxN1 *a;
    FxN2 *b;
    for (a = g->h1; a != NULL; a = a->next) {
        pk = func_001D00C0(pk, a);
    }
    for (b = g->h2; b != NULL; b = b->next) {
        pk = func_001D00C0(pk, b);
    }
    SPR(void *, 0x158) = pk;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0540);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0610);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0790);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0940);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0AE0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0C00);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0D10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0E10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0F10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1480);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1740);

//@ func_001D1A70 0x1d1a70
Fx579BA0 *func_001D1A70(void) {
    Fx579BA0 *p;
    if (D_0039C560 > 5) {
        p = &D_00579BA0[D_0039C55C];
        while (p->used) {
            if (p->idx >= 63) p = D_00579BA0;
            else p++;
        }
        p->used = 1;
        D_0039C55C = (p->idx >= 63) ? 0 : p->idx + 1;
        D_0039C560--;
        return p;
    }
    return NULL;
}

//@ func_001D1B20 0x1d1b20
void func_001D1B20(Fx579BA0 *p) {
    p->used = 0;
    D_0039C560++;
}

//@ func_001D1B40 0x1d1b40
Fx5765A0 *func_001D1B40(void) {
    Fx5765A0 *p;
    if (D_0039C534 > 0) {
        p = &D_005765A0[D_0039C558];
        while (p->used) {
            if (p->idx >= 47) p = D_005765A0;
            else p++;
        }
        p->used = 1;
        D_0039C558 = (p->idx >= 47) ? 0 : p->idx + 1;
        D_0039C534--;
        return p;
    }
    return NULL;
}

//@ func_001D1BF0 0x1d1bf0
void func_001D1BF0(Fx5765A0 *p) {
    p->used = 0;
    D_0039C534++;
}

//@ func_001D1C10 0x1d1c10
Fx5743A0 *func_001D1C10(void) {
    Fx5743A0 *p;
    if (D_0039C554 > 0) {
        p = &D_005743A0[D_0039C550];
        while (p->used) {
            if (p->idx >= 31) p = D_005743A0;
            else p++;
        }
        p->used = 1;
        D_0039C550 = (p->idx >= 31) ? 0 : p->idx + 1;
        D_0039C554--;
        return p;
    }
    return NULL;
}

//@ func_001D1CC0 0x1d1cc0
void func_001D1CC0(Fx5743A0 *p) {
    p->used = 0;
    D_0039C554++;
}

//@ func_001D1CE0 0x1d1ce0
Fx55F3A0 *func_001D1CE0(void) {
    Fx55F3A0 *p;
    if (D_0039C54C > 5) {
        p = &D_0055F3A0[D_0039C548];
        while (p->used) {
            if (p->idx >= 95) p = D_0055F3A0;
            else p++;
        }
        p->used = 1;
        D_0039C548 = (p->idx >= 95) ? 0 : p->idx + 1;
        D_0039C54C--;
        return p;
    }
    return NULL;
}

//@ func_001D1D90 0x1d1d90
void func_001D1D90(Fx55F3A0 *p) {
    p->used = 0;
    D_0039C54C++;
}

//@ func_001D1DB0 0x1d1db0
Fx526730 *func_001D1DB0(void) {
    Fx526730 *p;
    if (D_0039C544 > 20) {
        p = &D_00526730[D_0039C540];
        while (p->used) {
            if (p->idx >= 254) p = D_00526730;
            else p++;
        }
        p->used = 1;
        D_0039C540 = (p->idx >= 254) ? 0 : p->idx + 1;
        D_0039C544--;
        return p;
    }
    return NULL;
}

//@ func_001D1E70 0x1d1e70
void func_001D1E70(Fx526730 *p) {
    p->used = 0;
    D_0039C544++;
}

//@ func_001D1E90 0x1d1e90
Fx524F30 *func_001D1E90(void) {
    Fx524F30 *p;
    if (D_0039C53C > 0) {
        p = &D_00524F30[D_0039C538];
        while (p->used) {
            if (p->idx >= 127) p = D_00524F30;
            else p++;
        }
        p->used = 1;
        D_0039C538 = (p->idx >= 127) ? 0 : p->idx + 1;
        D_0039C53C--;
        return p;
    }
    return NULL;
}

//@ func_001D1F40 0x1d1f40
void func_001D1F40(Fx524F30 *p) {
    p->used = 0;
    D_0039C53C++;
}

//@ func_001D1F60 0x1d1f60
void func_001D1F60(Fx5765A0 *p, u32 idx) {
    func_00118BC0(p, sizeof(Fx5765A0));
    p->idx = idx;
    p->f50[0] = 0;
    p->f50[1] = 0;
    p->f50[2] = 0x11000000;
    p->f50[3] = 0x6C040013;
    p->fA0[0] = 0;
    p->fA0[1] = 0;
    p->fA0[2] = 0x11000000;
    p->fA0[3] = 0x6C040013;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1FD0);

//@ func_001D20C0 0x1d20c0
void func_001D20C0(void *tim, int a, int b, int c) {
    TexInfo *t = func_001072C0(tim);
    func_00106C80((u8 *)t + *(u16 *)((u8 *)t + 0xC), a, 1, 0, 0, 0, b, c);
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2130);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D22F0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2430);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2700);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2970);

/* static: func_001D3470 keeps its arguments in t0/t1 across the calls (only caller) */
//@ func_001D2B00 0x1d2b00
static u32 *func_001D2B00(u32 *p, u32 a) {
    u32 m = (a >> 16) & 0x3FF;
    u32 k = 10;
    u32 i;
    for (i = 0; i < 10; i++) {
        int z = !(m & (1 << i));
        if (!z) {
            k = i;
            break;
        }
    }
    if (k != D_0039C0C8) {
        D_0039C0C8 = k;
        p[0] = 0x30000002;
        p[1] = (u32)D_00378480[k];
        p[2] = 0x13000000;
        p[3] = 0x51000002;
        p += 4;
    }
    return p;
}

/* static: see func_001D2B00 */
//@ func_001D2BA0 0x1d2ba0
static u32 *func_001D2BA0(u32 *p, u32 a) {
    u32 f = a & 0x10;
    if ((f && !D_0039C0D0) || (!f && D_0039C0D0)) {
        if (f) {
            p[0] = 0x30000002;
            p[1] = (u32)D_003785C0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            p += 4;
        } else {
            p[0] = 0x30000002;
            p[1] = (u32)D_003785E0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            p += 4;
        }
        D_0039C0D0 = f;
    }
    return p;
}

//@ func_001D2C50 0x1d2c50
void func_001D2C50(void *a, void *b) {
    D_00581C00[0] = 0;
    D_00581C04[0] = 0;
    D_00581C08[0] = 0x11000000;
    D_00581C0C[0] = 0x6C060000;
    vu0CopyMatrix(D_00581C10, (void *)0x70000000);
    vu0CopyVector(D_00581C50, a);
    vu0CopyVector(D_00581C60, b);
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2CD0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2E10);

//@ func_001D2F10 0x1d2f10
u32 *func_001D2F10(u32 *p, u32 *q) {
    q[3] = SCE_VIF1_SET_UNPACK(SPR(u32, 0xD64) * 18 | 0x8000, 0x12, 0x0C, 0);
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    SPR(u32, 0xD64)++;
    return p + 4;
}

/* DMA cnt + VIF UNPACK of one qword {SPR 0xD64, f, 0, a} to VU addr 0x18 */
static inline u32 *pk_unp18(u32 *p, u32 a, f32 f) {
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x6C010018;
    p[4] = SPR(u32, 0xD64);
    p[5] = *(u32 *)&f;
    p[6] = 0;
    p[7] = a;
    SPR(u32, 0xD64) = 0;
    return p + 8;
}
/* DMA cnt + VIF MSCNT (same words as func_001D30F0) */
static inline u32 *pk_mscnt(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

//@ func_001D2F60 0x1d2f60
u32 *func_001D2F60(u32 *p, u32 a, f32 f) {
    return pk_mscnt(pk_unp18(p, a, f));
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2FD0);

//@ func_001D30C0 0x1d30c0
u32 *func_001D30C0(u32 *p, u32 *q) {
    q[3] = 0x6C128004;
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

//@ func_001D30F0 0x1d30f0
u32 *func_001D30F0(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D3110);

//@ func_001D31E0 0x1d31e0
u32 *func_001D31E0(u32 *p, u32 *q) {
    q[3] = 0x6C128000;
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

//@ func_001D3210 0x1d3210
u32 *func_001D3210(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D3230);

//@ func_001D3300 0x1d3300
u32 *func_001D3300(u32 *p, u32 *q) {
    q[3] = 0x6C128004;
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

//@ func_001D3330 0x1d3330
u32 *func_001D3330(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D3350);

//@ func_001D3420 0x1d3420
u32 *func_001D3420(u32 *p) {
    p[0] = 0x30000003;
    p[1] = (u32)D_00378450;
    p[2] = 0x11000000;
    p[3] = 0x50000003;
    D_0039C0CC = 0x6F;
    D_0039C0C8 = 0;
    D_0039C0D0 = 1;
    D_0039C0D4 = 0x1E;
    return p + 4;
}

/* needs func_001D2B00 / func_001D2BA0 static and defined before it (a1/a2 kept in t1/t0) */
//@ func_001D3470 0x1d3470
void func_001D3470(u32 *p, int a, u32 b) {
    func_001D2970(func_001D2BA0(func_001D2B00(p, b), b), a);
}
