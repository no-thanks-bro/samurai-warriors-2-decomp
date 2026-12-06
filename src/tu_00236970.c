#include "common.h"
#include "vu0.h"

#include "types.h"
#include "Field.h"     /* StageHdr, FldInfo, FldCell (the stage cell grid) */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { f32 x, y; } __attribute__((aligned(8))) XY8;   /* ld/sd copy */

/* flag byte of a cell entry (entry + 0xC, four of them): kind in the low nibble, bit 7 = used */
typedef struct {
    u8 kind : 4;
    u8 b4 : 3;
    u8 on : 1;
} TuFlag;

/* list node: a 16-byte entry of a cell (FldCell f4 + i * 16) */
typedef struct TuNode {
    struct TuNode *next;    /* 0x0 */
    u8 *e;                  /* 0x4 */
    f32 d;                  /* 0x8 distance (func_00239460) */
    int st;                 /* 0xC 3 / 0 */
} TuNode;

/* the entries of one cell as a node list (0x90) */
typedef struct {
    FldCell *c;             /* 0x00 */
    TuNode *head;           /* 0x04 */
    int ok;                 /* 0x08 list built */
    int fC;
    TuNode n[8];            /* 0x10 */
} TuSet;

/* 16-byte record, linked through f0 (func_00236D10) */
typedef struct TuLink {
    struct TuLink *next;    /* 0x0 */
    TuSet *a;               /* 0x4 */
    TuSet *b;               /* 0x8 */
    int c;                  /* 0xC */
} TuLink;

/* the path object of func_002374F0: the stage, a list of links and six node sets */
typedef struct {
    StageHdr *h;            /* 0x00 */
    int f4;
    TuLink *links;          /* 0x08 list head */
    int fC;
    u8 pad10[0x30 - 0x10];
    TuLink l[4];            /* 0x30 */
    TuSet s[6];             /* 0x70 */
} TuPath;

/* loop counter of the 2-pass loops: an enum keeps the original's constant-init guard
   (slti / beqz before the first pass; batch 97) */
typedef enum { TU_E0 } TuE;

extern u8 D_003775E0[];         /* .rodata bit masks (Field.c) */
extern int D_0037C410[];        /* per direction */
extern int D_0037C150[][16];    /* [direction][k] next direction, 0..10 */
int func_0018F590(StageHdr *h, FldQ *q, u16 *to, int *k);     /* Field.c */

/* a cell's 16-byte entries (FldCell f4) read as word 1 of the cell: the original keeps &c->f4
   in a register across a loop and reloads through it - only an array-index form does that
   (c->f4 folds the offset into the load; batch 103, func_00236B30) */
#define TU_ENTS(c) (((u8 **)(c))[1])

f32 func_00239460(XY8 *a, XY8 *b);

/* PARKED: nonmatching/tu_00236970/func_00236970.c (96.9%, batch 103: the entry test reads a0, ours
   the s0 copy) - sorts a node list (quicksort on the links; cmp < 0 goes in front of the pivot) */
INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236970);

//@ func_00236A80 0x236A80
int func_00236A80(TuNode *a, TuNode *b) {
    if (a->d < b->d) {
        return -1;
    }
    if (a->d == b->d) {
        return 0;
    }
    return 1;
}

//@ func_00236AC0 0x236AC0
static void func_00236AC0(TuNode *n, u8 *e) {
    n->e = e;
    n->d = 0.0f;
    n->st = 3;
}

//@ func_00236AE0 0x236AE0
static void func_00236AE0(TuNode *n, u8 *e, XY8 *to) {
    n->e = e;
    n->d = func_00239460((XY8 *)e, to);
    n->st = 0;
}

//@ func_00236B20 0x236B20
static void func_00236B20(TuSet *s, FldCell *c) {
    s->c = c;
    s->ok = 0;
}

/* the entries of c with a used flag of this kind (0 = any) */
//@ func_00236B30 0x236B30
static void func_00236B30(TuSet *s, FldCell *c, int kind) {
    u32 i;      /* declared before tail: i t6, tail t5 */
    TuNode **tail;
    TuNode *n;
    u32 cnt;
    s->c = c;
    s->ok = 1;
    tail = &s->head;
    n = s->n;
    cnt = c->f0->f1D;
    for (i = 0; i < cnt; i++) {
        u8 *e = TU_ENTS(c) + i * 16;
        u32 j;
        int found = 0;
        for (j = 0; j < 4; j++) {
            TuFlag *f = (TuFlag *)(e + j + 0xC);
            if (!f->on) {
                break;
            }
            if (kind == 0 || kind == f->kind) {
                found = 1;
                break;
            }
        }
        if (found) {
            func_00236AC0(n, e);
            *tail = n;
            tail = &n->next;
            n++;
        }
    }
    *tail = NULL;
}

//@ func_00236C00 0x236C00
void func_00236C00(TuSet *s, FldCell *c, u8 *e) {
    TuNode *n = s->n;
    s->c = c;
    s->ok = 1;
    func_00236AC0(n, e);
    n->next = NULL;
    s->head = n;
}

/* PARKED: nonmatching/tu_00236970/func_00236C40.c (92.3%, batch 103: two strength-reduction IVs
   in swapped s-registers) */
INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236C40);

//@ func_00236D10 0x236D10
static void func_00236D10(TuLink *l, TuSet *a, TuSet *b, int c) {
    l->a = a;
    l->b = b;
    l->c = c;
}

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236D20);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236FA0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237100);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002371D0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002372A0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237420);

/* PARKED: nonmatching/tu_00236970/func_002374F0.c (91.6%, batch 103: s0 / s1 of dir and goal
   swapped, one k reload) - walks the cells towards a goal for two directions, links the sets */
INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002374F0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237A90);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237EE0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238320);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238340);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002383B0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238470);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002384D0);

/* PARKED: nonmatching/tu_00236970/func_00238780.c (70.1%, batch 103: loop structure of the
   nibble pass; its head lists the declarations it needs) */
INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238780);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238A50);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238E80);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002391A0);

//@ func_00239460 0x239460
f32 func_00239460(XY8 *a, XY8 *b) {
    XY8 c = *a;
    Vec vb;
    Vec va;
    va.x = b->x;
    va.z = b->y;
    vb.x = c.x;
    vb.z = c.y;
    return vu0DistanceXZ(&va, &vb);
}

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002394F0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239710);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239720);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239770);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239830);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239860);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239890);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239920);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239DD0);
