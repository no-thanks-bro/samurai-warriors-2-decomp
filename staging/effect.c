#include "common.h"
#include "types.h"
#include "vu0.h"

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
typedef struct { u8 pad0[0xFC]; int used; u32 idx; } Fx5765A0;                     /* x 48 */
typedef struct { u8 pad0[0x100]; u32 idx; u8 used; u8 pad105[0xB]; } Fx5743A0;     /* 0x110 x 32 */
typedef struct { u8 pad0[0x18]; int used; u32 idx; } Fx55F3A0;                     /* x 96 */
typedef struct { u8 pad0[0x1C]; int used; u32 idx; } Fx526730;                     /* x 254 */
/* 0x30 x 128; linked through `next` in list FxLists.c (func_001CB530 -> func_001CB4A0 frees) */
typedef struct Fx524F30 { u8 pad0[0x1C]; struct Fx524F30 *next; int used; u32 idx; u8 pad28[8]; } Fx524F30;
extern u32 D_0039C560;  /* free counts (.sbss) */
extern u32 D_0039C534;
extern u32 D_0039C554;
extern u32 D_0039C54C;
extern u32 D_0039C544;
extern u32 D_0039C53C;

/* list heads walked by func_001C9F90 / 1CAFF0 / 1CB530 (all three called by 0x1C7890,
 * 0x1C7970, 0x1C7A60) */
typedef struct FxNodeA { u8 pad0[0x14]; struct FxNodeA *next; } FxNodeA;
typedef struct FxNodeB { u8 pad0[0x18]; struct FxNodeB *next; } FxNodeB;
typedef struct { FxNodeA *a; u8 pad4[4]; FxNodeB *b; u8 padC[4]; Fx524F30 *c; } FxLists;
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
void func_001CD5A0(int id, Chara *o, int a2, int b, int c, int f);
void *func_001D01A0(void *p);
void *func_001D2970(void *p, int a);
void *func_001D2B00(void *p, int a);
void *func_001D2BA0(void *p, int a);
void *func_001D2CD0(void *p, void *a, void *b, void *c);
void *func_001D3350(void *p);
extern u8 D_00364B40[];  /* .data, passed to func_001D2CD0 */
extern u8 D_00364B60[];
extern u8 D_00364B80[];

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6780);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6870);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6AB0);

//@ func_001C6B10 0x1c6b10
void func_001C6B10(void) {
    func_0034B080();
    func_00223080();
    func_00235C00();
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6B40);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6C10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6CD0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6DE0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6E70);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C6EF0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C70B0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7180);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7210);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C72C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7400);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C75D0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7760);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7890);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7970);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7A60);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7B10);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7D40);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C7E30);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8660);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C87A0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8A70);

INCLUDE_ASM("asm/nonmatchings/effect", func_001C8C70);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB4A0);

//@ func_001CB530 0x1cb530
void func_001CB530(FxLists *l) {
    Fx524F30 *n = l->c;
    while (n != NULL) {
        func_001CB4A0(l, n);
        n = n->next;
    }
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB580);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CB6E0);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001CDC70);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001CEFA0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF000);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF060);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CF140);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFA50);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFAC0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFB80);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFCC0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001CFDB0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D0060);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D00C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D01A0);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001D04A0);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1A70);

//@ func_001D1B20 0x1d1b20
void func_001D1B20(Fx579BA0 *p) {
    p->used = 0;
    D_0039C560++;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1B40);

//@ func_001D1BF0 0x1d1bf0
void func_001D1BF0(Fx5765A0 *p) {
    p->used = 0;
    D_0039C534++;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1C10);

//@ func_001D1CC0 0x1d1cc0
void func_001D1CC0(Fx5743A0 *p) {
    p->used = 0;
    D_0039C554++;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1CE0);

//@ func_001D1D90 0x1d1d90
void func_001D1D90(Fx55F3A0 *p) {
    p->used = 0;
    D_0039C54C++;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1DB0);

//@ func_001D1E70 0x1d1e70
void func_001D1E70(Fx526730 *p) {
    p->used = 0;
    D_0039C544++;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1E90);

//@ func_001D1F40 0x1d1f40
void func_001D1F40(Fx524F30 *p) {
    p->used = 0;
    D_0039C53C++;
}

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1F60);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D1FD0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D20C0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2130);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D22F0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2430);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2700);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2970);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2B00);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2BA0);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2C50);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001D2F60);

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

INCLUDE_ASM("asm/nonmatchings/effect", func_001D3420);

INCLUDE_ASM("asm/nonmatchings/effect", func_001D3470);
#if 0
/* 31.6% (15 bad, comp 19 / orig 15). Blocked, not a C problem: the original keeps a1/a2 in
 * t1/t0 across the calls of func_001D2B00 / func_001D2BA0, so both must be static leaf
 * callees compiled from C earlier in the file (both still asm). Retry once they are C. */
void func_001D3470(void *p, int a, int b) {
    func_001D2970(func_001D2BA0(func_001D2B00(p, b), b), a);
}
#endif
