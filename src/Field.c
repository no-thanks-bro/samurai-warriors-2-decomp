/* Field.c -- 0x18C930-0x190780 (50 functions, 15,952 bytes; 1 VU0 function, 0x18D8E0).
   Status: 30/50 C (batch 23: +14, batch 24: +14). Parked (nonmatching/Field/): func_0018D8E0
   (96.6%), func_0018D840 (86.8%), func_0018F370 (83.3%).
   Data: none emitted by the C ("Field.c" 0x3775C0 and the tables are externs; no rodata range).
   func_0018D3F0 / func_0018D480 are static (func_0018D560 keeps temps live across them). */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"
#include "ObjAction.h"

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

/* what a cell's f0 points at */
typedef struct {
    u32 f0;             /* 0x0 default flags (func_0018F2C0 ors them back) */
    u8 pad4[2];
    u16 f6;             /* 0x6 cell pair (u8 x, u8 z) passed to func_002BA170 */
    u8 pad8;
    u8 f9;              /* 0x9 */
} FldInfo;

/* the h->f54 records of 0x80 bytes at h->f50; the 32 x 32 grid h->f4 points at them
   (cells addressed by (u8 x, u8 z), both < 0x20) */
typedef struct {
    FldInfo *f0;        /* 0x00 */
    u8 pad04[0x10 - 0x4];
    u32 f10;            /* 0x10 flags: 0x40, 0x1000000, 0x2000000 */
    u8 pad14[0x18 - 0x14];
    u8 f18[8];          /* 0x18 bit bytes (D_003775E0 masks) */
    u8 pad20[0x80 - 0x20];
} FldCell;

/* h->f100: 0x40 nodes of 0x20 bytes, a hash table (h->f104: 0x57 chain heads) with an LRU
   list (fD links, f4 = the byte that holds this node's index, h->f109 = tail) */
typedef struct {
    u8 *f0;             /* 0x00 the hash-chain byte that holds this node's index (func_0018D6C0) */
    u8 *f4;             /* 0x04 */
    u32 f8;             /* 0x08 hash (func_0018D3F0) */
    u8 fC;              /* 0x0C next node of the hash chain, 0xFF = end */
    u8 fD;              /* 0x0D next node of the LRU list, 0xFF = end */
    u8 bE0 : 1;         /* 0x0E used */
    u8 bE1 : 1;         /* key flag (Key18D480.f8) */
    u8 bE2 : 1;         /* func_0018D560's *out */
    u8 bE3 : 5;
    u8 padF;
    u64 f10;            /* 0x10 key word 0 */
    u64 f18;            /* 0x18 key word 1 */
} FldNode;

/* h->f8 is the first of an array of u16 tables (func_0018F8A0) */
#define FLD_TBL(h, i) (((u16 **)&(h)->f8)[i])

/* u32 table at h->f0: count, then offsets of the parts from the table start */
typedef struct {
    u32 n;
    u32 ofs[1];
} FldPack;
typedef struct {
    u8 *p;
    u32 size;
} FldPart;

extern u8 D_003775E0[];             /* .rodata bit masks (shared with tu_00236970) */
extern u8 D_0039B550[];             /* .rodata [0x15] */
extern u8 D_0039BE40[];             /* .rodata [0x14] ids searched by func_0018E5C0 */
extern u8 D_0039BE60[];             /* .rodata [0x14] */
extern StageHdrEnt *D_0036FF30[];   /* .data [0x15] */
extern StageHdrEnt *D_00370030[];   /* .data [0x14] */

void func_0018CF00(void *a, void *buf, u32 size);
void func_0018D1D0(StageHdr *h);
void func_0018D840(StageHdr *h);
void func_0018DE30(StageHdr *h, void *rec, int j);
void func_0018E5C0(StageHdr *h, int id);
void func_0018EC20(void);
int func_0018F050(u8 *p);
void func_0018F0F0(void *p);
int func_0018F590(StageHdr *h, FldQ *q, s8 *to, int a3);
int func_0018F8A0(StageHdr *h, FldQ *q);
int func_0018FAC0(StageHdr *h, u8 *c, int i, int bit);
void func_0018FCA0(void *a, void *b);
int func_0018FF00(void *a, void *b, u8 kind);
void func_001905D0(int a0);

/* the (int) casts keep the impossible bltz of the original; the || form (not && or an
   int-parameter helper, which materialise 0/1) gives its fail block before the lookup */
static inline FldCell *fld_cell(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)c[0] < 0 || (int)c[0] >= 0x20 || (int)c[1] < 0 || (int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[c[1] * 32 + c[0]];
}

/* like stg_cur() (types.h) but on the D_004E2DDC words, and the != 2 arm first */
static inline int stg_dd(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

//@ func_0018C930 0x18c930
void func_0018C930(void *a, int idx)
{
    void *buf = func_001026A0(1, idx, NULL, 1, 0, 0, D_003775C0, 0x133);
    func_0018CF00(a, buf, func_00102650(1, idx));
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018C9A0);

//@ func_0018CB40 0x18cb40
void func_0018CB40(void)
{
    u32 i;
    StageHdr *h;
    if (D_004E2DC0[0] == 2) {
        for (i = 0, h = D_004CA8D0; i < 5; i++, h++) {
            func_0018D1D0(h);
        }
        D_0039C4E8 = NULL;
    } else {
        func_0018D1D0(D_0039C4E8);
        D_0039C4E8 = NULL;
    }
}

//@ func_0018CBC0 0x18cbc0
void func_0018CBC0(void)
{
    D_0039C4E8 = &D_004CA8D0[D_004E2FA8[0] % 5];
    func_0018EC20();
}

//@ func_0018CC10 0x18cc10
u32 func_0018CC10(FldPart **out, FldPack *pk, u32 size)
{
    FldPart *e = func_00102D00(pk->n * sizeof(FldPart));
    u32 i;
    size -= pk->ofs[0];
    for (i = 0; i < pk->n; i++) {
        e[i].p = (u8 *)pk + pk->ofs[i];
        if (i != 0) {
            e[i - 1].size = e[i].p - e[i - 1].p;
            size -= e[i - 1].size;
        }
    }
    if (i != 0) {
        e[i - 1].size = size;
    }
    *out = e;
    return pk->n;
}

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

/* two keys: f0 / f4 point at 64-bit words, f8 bit 0 */
typedef struct {
    u64 *f0;
    u64 *f4;
    u32 f8;
} Key18D480;

/* static: func_0018D560 keeps t2-t4 live across the call (asm func_0018D6C0 still links) */
//@ func_0018D3F0 0x18d3f0
static int func_0018D3F0(Key18D480 *k)
{
    int h = 0;          /* u64 locals for *k->f0 / *k->f4 colour the loads differently */
    h += (int)(*k->f0 >> 32);
    h += (int)(*k->f0 & 0xFFFFFFFF);
    h += ~(int)(*k->f4 >> 32);
    h += ~(int)(*k->f4 & 0xFFFFFFFF);
    if (k->f8 & 1) {
        h ^= 0x1895F7C2;
    }
    return h;
}

/* static: func_0018D560 keeps t0-t4, a2, a3 live across the call */
//@ func_0018D480 0x18d480
static int func_0018D480(Key18D480 *a, Key18D480 *b)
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

//@ func_0018D560 0x18d560
int func_0018D560(StageHdr *h, Key18D480 *k, int *out)
{
    u32 hv = func_0018D3F0(k);
    u8 idx = ((u8 *)h->f104)[hv % 0x57];
    u8 n;
    FldNode *nd;
    Key18D480 t;
    for (n = 0; idx != 0xFF; n++, idx = nd->fC) {
        if (n > 0x40) {
            return 0;
        }
        nd = &((FldNode *)h->f100)[idx];
        if (nd->bE0 && nd->f8 == hv) {
            t.f0 = &nd->f10;
            t.f4 = &nd->f18;
            t.f8 = nd->bE1 != 0;
            if (func_0018D480(k, &t)) {
                if (nd->fD != 0xFF) {
                    FldNode *base = h->f100;    /* addu off, base (not base, off) */
                    base[nd->fD].f4 = nd->f4;
                    *nd->f4 = nd->fD;
                    nd->f4 = &((FldNode *)h->f100)[h->f109].fD;
                    nd->fD = 0xFF;
                    *nd->f4 = idx;
                    h->f109 = idx;
                }
                *out = nd->bE2 != 0;
                return 1;
            }
        }
    }
    return 0;
}

//@ func_0018D6C0 0x18d6c0
void func_0018D6C0(StageHdr *h, Key18D480 *k, int r)
{
    u8 idx = h->f108;
    FldNode *base = h->f100;
    FldNode *nd = &base[idx];
    u32 hv;
    base[nd->fD].f4 = nd->f4;
    *nd->f4 = nd->fD;
    nd->f4 = &((FldNode *)h->f100)[h->f109].fD;
    nd->fD = 0xFF;
    *nd->f4 = idx;
    h->f109 = idx;
    if (nd->bE0) {
        if (nd->fC != 0xFF) {
            ((FldNode *)h->f100)[nd->fC].f0 = nd->f0;
        }
        *nd->f0 = nd->fC;
    }
    hv = func_0018D3F0(k);
    nd->f10 = *k->f0;
    nd->f18 = *k->f4;
    nd->bE1 = k->f8 & 1 ? 1 : 0;     /* "!= 0" for both bits colours the key copies differently */
    nd->bE2 = r ? 1 : 0;
    nd->bE0 = 1;
    nd->f8 = hv;
    nd->f0 = (u8 *)h->f104 + hv % 0x57;
    nd->fC = *nd->f0;
    if (nd->fC != 0xFF) {
        ((FldNode *)h->f100)[nd->fC].f0 = &nd->fC;
    }
    *nd->f0 = idx;
}

/* PARKED: nonmatching/Field/func_0018D840.c (86.8%, id increment scheduled early) */
INCLUDE_ASM("asm/nonmatchings/Field", func_0018D840);

/* PARKED: nonmatching/Field/func_0018D8E0.c (96.6%, VU0 exact; addu operand order / colouring) */
INCLUDE_ASM("asm/nonmatchings/Field", func_0018D8E0);

/* opt_propagation off keeps the inner loop's unfolded guard (slti at, s0(=0), 2); the outer
   guard is folded in the original (blez f54), so it is written out as if + do-while */
#pragma push
#pragma opt_propagation off
//@ func_0018DD90 0x18dd90
void func_0018DD90(StageHdr *h)
{
    u8 i;
    int j;
    i = 0;
    if (h->f54 > 0) {
        do {
            for (j = 0; j < 2; j++) {
                func_0018DE30(h, (u8 *)h->f50 + i * 0x80, j);
            }
            i++;
        } while (i < h->f54);
    }
}
#pragma pop

INCLUDE_ASM("asm/nonmatchings/Field", func_0018DE30);

/* PARKED: nonmatching/Field/func_0018E410.c (73.6%, register colouring of the three nested loops) */
INCLUDE_ASM("asm/nonmatchings/Field", func_0018E410);

//@ func_0018E5C0 0x18e5c0
void func_0018E5C0(StageHdr *h, int id)
{
    int i;
    if (D_004E2DC0[0] == 2) {
        id = (id - 0x20) % 0x46;
        for (i = 0; i < 0x14; i++) {
            if (id == D_0039BE40[i]) {
                break;
            }
        }
        if (i >= 0 && i < 0x14) {
            h->f10A = i < 0x14 ? D_0039BE60[i] : 0;
            h->f10C = i < 0x14 ? D_00370030[i] : NULL;
        } else {
            h->f10A = 0;
            h->f10C = NULL;
        }
    } else {
        if (id >= 0 && id < 0x15) {
            h->f10A = id < 0x15 ? D_0039B550[id] : 0;
            h->f10C = id < 0x15 ? D_0036FF30[id] : NULL;
        } else {
            h->f10A = 0;
            h->f10C = NULL;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E700);

//@ func_0018EA70 0x18ea70
void func_0018EA70(int on)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    int i;
    for (i = 0; i < n; i++) {
        StageHdrEnt *e = &h->f10C[i];
        if (e->fB == 0xFF && (e->fA & 0x60) == 0x60) {
            u8 c[2];
            FldCell *f;
            c[0] = e->f8;
            c[1] = e->f9;
            f = fld_cell(h, c);
            if (f != NULL) {
                if (on) {
                    f->f10 |= 0x1000000;
                } else {
                    f->f10 &= ~0x1000000;
                    f->f10 |= f->f0->f0;
                }
            }
            if (on) {
                D_0058DBA0[0x278 + (i >> 3)] |= (u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] |= (u8)(1 << (i % 8));
            } else {
                D_0058DBA0[0x278 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
            }
        }
    }
}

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

//@ func_0018F050 0x18f050
int func_0018F050(u8 *p)
{
    StageHdr *h = D_0039C4E8;
    u8 c[2];
    FldCell *e;
    c[0] = p[8];
    c[1] = p[9];
    e = fld_cell(h, c);
    if (e == NULL) {
        return 0;
    }
    return (e->f10 & 0x1000000) != 0;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F0F0);

//@ func_0018F2C0 0x18f2c0
void func_0018F2C0(u8 *c, int on)
{
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e != NULL) {
        int z = !(on != 0);     /* materialised: sltu; xori 1; beqz */
        if (z) {
            e->f10 |= 0x2000000;
        } else {
            e->f10 &= ~0x2000000;
            e->f10 |= e->f0->f0;
        }
    }
}

/* PARKED: nonmatching/Field/func_0018F370.c (83.3%, e->f10 read three times) */
INCLUDE_ASM("asm/nonmatchings/Field", func_0018F370);

//@ func_0018F430 0x18f430
void func_0018F430(void)
{
    StageHdr *h = D_0039C4E8;
    u32 i;
    u32 n = h->f54;     /* a bound re-read per iteration is not unrolled */
    for (i = 0; i < n; i++) {
        ((FldCell *)h->f50)[i].f10 |= 0x1000000;
    }
    func_0018EC20();
    func_002B9FC0();
}

//@ func_0018F570 0x18f570
void func_0018F570(void)
{
    func_0018D840(D_0039C4E8);
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F590);

//@ func_0018F8A0 0x18f8a0
int func_0018F8A0(StageHdr *h, FldQ *q)
{
    FldCell *a = fld_cell(h, (u8 *)&q->a);
    FldCell *b = fld_cell(h, (u8 *)&q->b);
    u8 ia, ib;
    if (a == NULL || b == NULL) {
        return 0xFFF;
    }
    ia = a - (FldCell *)h->f50;
    ib = b - (FldCell *)h->f50;
    return (FLD_TBL(h, q->f0) + ia * h->f54)[ib] & 0xFFF;    /* row pointer first */
}

//@ func_0018F9E0 0x18f9e0
u16 func_0018F9E0(StageHdr *h, FldQ *q)
{
    u16 r = func_0018F8A0(h, q);
    if (r > 0x100) {
        return 0xFFF;   /* r = 0xFFF gives daddiu (u16 local) */
    }
    return r;
}

//@ func_0018FA10 0x18fa10
void func_0018FA10(s8 *out, s8 *from, s8 *to, int flag)
{
    FldQ q;
    q.a = *(u16 *)from;
    q.b = *(u16 *)to;
    q.f0 = flag;
    if (func_0018F590(D_0039C4E8, &q, out, 0) == 0) {
        *(u16 *)out = *(u16 *)from;
    }
}

//@ func_0018FA80 0x18fa80
u16 func_0018FA80(s8 *from, s8 *to, int flag)
{
    FldQ q;
    q.a = *(u16 *)from;
    q.b = *(u16 *)to;
    q.f0 = flag;
    return func_0018F9E0(D_0039C4E8, &q);
}

//@ func_0018FAC0 0x18fac0
int func_0018FAC0(StageHdr *h, u8 *c, int i, int bit)
{
    FldCell *e = fld_cell(h, c);
    if (e == NULL) {
        return 0;
    }
    return (D_003775E0[bit] & ((u8 *)e)[i + 0x18]) != 0;
}

//@ func_0018FB60 0x18fb60
int func_0018FB60(u8 *c, int a1, int a2)
{
    return func_0018FAC0(D_0039C4E8, c, a1, a2);
}

/* the returns inside one inline give the materialised v0 = 0 / 1 and the `b L; nop` stub */
static inline int fb_ok(u8 k)
{
    if (stg_dd() < 0x15) {
        switch (k) {
        case 0:
        case 1:
            return 1;
        case 2:
        case 3:
            return 0;
        }
        return 0;
    }
    return 0;
}

//@ func_0018FB90 0x18fb90
int func_0018FB90(void *a, void *b, u8 kind)
{
    if (func_0018FF00(a, b, kind)) {
        if (fb_ok(kind)) {
            func_0018FCA0(a, b);
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FCA0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FF00);

//@ func_00190220 0x190220
void func_00190220(u8 *c, int dir, QVec *out, f32 *d)
{
    StageHdr *h = D_0039C4E8;
    u8 n[2];
    FldCell *e0, *e1;
    u8 p0[2], p1[2];    /* u8[2] (not u16): 4-byte stack slots 0x1C / 0x18 / 0x14 */
    int k;
    n[0] = c[0] + D_003772E0[dir];
    n[1] = c[1] + D_00377300[dir];
    e0 = fld_cell(h, c);
    e1 = fld_cell(h, n);
    *(u16 *)p0 = e0->f0->f6;
    k = e1->f0->f9;     /* read before the p1 store (lbu above the aliasing sh) */
    *(u16 *)p1 = e1->f0->f6;
    func_002BA170(k, p0, p1, out, d);
}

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
