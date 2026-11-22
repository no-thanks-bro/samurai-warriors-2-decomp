/* Field.c -- 0x18C930-0x190780 (50 functions, 15,952 bytes; 1 VU0 function, 0x18D8E0).
   Status: 16/50 C (batch 23: +14). Parked: func_0018D8E0 (nonmatching/Field/, 96.6%).
   Data: none emitted by the C ("Field.c" 0x3775C0 is an extern; no rodata range yet). */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"

/* Field object = StageHdr (types.h), 0x110 bytes, 5 of them; D_0039C4E8 points at the
   current one (func_0018CBC0) */
extern StageHdr D_004CA8D0[5];      /* .bss */
extern char D_003775C0[];           /* "Field.c" [I] (only func_0018C930) */

/* query block passed to func_0018F8A0 / func_0018F590: f0 + two cells (x, z bytes) */
typedef struct {
    int f0;             /* 0x0 */
    u16 a;              /* 0x4 cell (s8 x, s8 z) */
    u16 b;              /* 0x6 cell */
} FldQ;

void func_0018CF00(void *a, void *buf, u32 size);
void func_0018D840(StageHdr *h);
void func_0018EC20(void);
void func_0018F050(void *p);
void func_0018F0F0(void *p);
int func_0018F590(StageHdr *h, FldQ *q, s8 *to, int a3);
int func_0018F8A0(StageHdr *h, FldQ *q);
int func_0018FAC0(StageHdr *h, s8 *c, int a2, int a3);
void func_001905D0(int a0);

//@ func_0018C930 0x18c930
void func_0018C930(void *a, int idx)
{
    void *buf = func_001026A0(1, idx, NULL, 1, 0, 0, D_003775C0, 0x133);
    func_0018CF00(a, buf, func_00102650(1, idx));
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018C9A0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CB40);

//@ func_0018CBC0 0x18cbc0
void func_0018CBC0(void)
{
    D_0039C4E8 = &D_004CA8D0[D_004E2FA8[0] % 5];
    func_0018EC20();
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CC10);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CCD0);

/* ---- s01: 0x18cea0, leaf, struct copy with shift */
typedef struct { u32 a; u32 b; } Src_18cea0;
typedef struct { u8 pad[0x58]; u32 x58; u32 x5c; u32 x60; u32 x64; u32 x68; u32 x6c; } Dst_18cea0;
//@ func_0018CEA0 0x18cea0
void func_0018CEA0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x58 = s->b >> 4;
    d->x5c = s->a;
}

//@ func_0018CEC0 0x18cec0
void func_0018CEC0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x60 = s->b >> 4;
    d->x64 = s->a;
}

//@ func_0018CEE0 0x18cee0
void func_0018CEE0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x68 = s->b >> 3;
    d->x6c = s->a;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CF00);

void func_0018D520(StageHdr *h);

//@ func_0018D1D0 0x18d1d0
void func_0018D1D0(StageHdr *h)
{
    func_0018D520(h);
    func_00102E90(h->f8);
    h->f8 = NULL;
    func_00102E90(h->fF4);
    h->fF4 = NULL;
    func_00102E90(h->f4);
    h->f4 = NULL;
    func_00102E90(h->f50);
    h->f50 = NULL;
    func_00102E90(h->f0);
    h->f0 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D230);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D3F0);

/* two keys: f0 / f4 point at 64-bit words, f8 bit 0 */
typedef struct {
    u64 *f0;
    u64 *f4;
    u32 f8;
} Key18D480;

//@ func_0018D480 0x18d480
int func_0018D480(Key18D480 *a, Key18D480 *b)
{
    if (*a->f0 != *b->f0) {
        return 0;
    }
    if (*a->f4 != *b->f4) {
        return 0;
    }
    return ((a->f8 ^ b->f8) & 1) == 0;
}

//@ func_0018D4E0 0x18d4e0
void func_0018D4E0(StageHdr *h)
{
    h->f100 = func_00102D00(0x800);
    h->f104 = func_00102D00(0x57);
    func_0018D840(h);
}

//@ func_0018D520 0x18d520
void func_0018D520(StageHdr *h)
{
    func_00102E90(h->f100);
    h->f100 = NULL;
    func_00102E90(h->f104);
    h->f104 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D560);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D6C0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D840);

/* PARKED: nonmatching/Field/func_0018D8E0.c (96.6%, VU0 exact; addu operand order / colouring) */
INCLUDE_ASM("asm/nonmatchings/Field", func_0018D8E0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018DD90);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018DE30);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E410);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E5C0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E700);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018EA70);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018EC20);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018EE10);

//@ func_0018F010 0x18f010
void func_0018F010(u8 *p)
{
    if (p[0xA] & 0x40) {
        func_0018F050(p);
    } else {
        func_0018F0F0(p);
    }
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F050);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F0F0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F2C0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F370);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F430);

//@ func_0018F570 0x18f570
void func_0018F570(void)
{
    func_0018D840(D_0039C4E8);
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F590);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F8A0);

//@ func_0018F9E0 0x18f9e0
u16 func_0018F9E0(StageHdr *h, FldQ *q)
{
    u16 r = func_0018F8A0(h, q);
    if (r > 0x100) {
        return 0xFFF;   /* r = 0xFFF gives daddiu (u16 local) */
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FA10);

//@ func_0018FA80 0x18fa80
u16 func_0018FA80(s8 *from, s8 *to, int flag)
{
    FldQ q;
    q.a = *(u16 *)from;
    q.b = *(u16 *)to;
    q.f0 = flag;
    return func_0018F9E0(D_0039C4E8, &q);
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FAC0);

//@ func_0018FB60 0x18fb60
int func_0018FB60(s8 *c, int a1, int a2)
{
    return func_0018FAC0(D_0039C4E8, c, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FB90);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FCA0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FF00);

INCLUDE_ASM("asm/nonmatchings/Field", func_00190220);

INCLUDE_ASM("asm/nonmatchings/Field", func_00190350);

/* ---- s02: 0x1905a0, gp-relative pointer, != 0 */
/* D_0039C4E8 (StageHdr *): include/types.h */
//@ func_001905A0 0x1905a0
int func_001905A0(void) {
    return D_0039C4E8->f56 != 0;
}

//@ func_001905B0 0x1905b0
void func_001905B0(void)
{
    func_001905D0(0x75300);
}

INCLUDE_ASM("asm/nonmatchings/Field", func_001905D0);
