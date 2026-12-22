/* Field.c -- 0x18C930-0x190780 (50 functions, 15,952 bytes; 1 VU0 function, 0x18D8E0).
   Status: 50/50 C (the last four in batch 313, from study 330).
   Data: none emitted by the C ("Field.c" 0x3775C0 and the tables are externs; no rodata range).
   func_0018D3F0 / func_0018D480 are static (func_0018D560 keeps temps live across them). */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"
#include "ObjAction.h"
#include "RelayCamera.h"
#include "tu_003524F0.h"    /* func_003525B0 (batch 229) */
#include "vu0.h"
#include "Stage.h"          /* func_00193780 */
#include "SecretsScene.h"   /* func_001FA700 */

/* Field object = StageHdr (types.h), 0x110 bytes, 5 of them; D_0039C4E8 points at the
   current one (func_0018CBC0) */
extern StageHdr D_004CA8D0[5];      /* .bss */
extern char D_003775C0[];           /* "Field.c" [I] (only func_0018C930) */

/* FldQ, FldBits, FldInfo, FldCell, func_0018F9E0 and the inlines fld_cell / fld_rec: Field.h
   (batch 95: tu_0021DBE0.c uses them too) */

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

/* the type of a direction counter whose loop keeps its constant-init guard (`slti at, j(=0), K`
   unfolded) and is not reduced: an enum-typed counter does that for one loop (guide §6 "Loop
   pragmas as plain C (batch 90)"; it replaced opt_propagation off in func_0018CCD0,
   func_0018DD90, func_00190350) */
typedef enum { FLD_J0 } FldJ;

extern u8 D_003775E0[];             /* .rodata bit masks (shared with tu_00236970) */

static void func_0018CF00(StageHdr *h, void *buf, u32 size);
static void func_0018D1D0(StageHdr *h);
void func_0018D840(StageHdr *h);
static void func_0018DE30(StageHdr *h, void *rec, int j);
static void func_0018E5C0(StageHdr *h, int id);
static void func_0018EA70(int on);
static void func_0018E700(u8 *c, int k);                      /* C since batch 225; called by func_0018FF00 */
static void func_0018EC20(void);
static int func_0018F010(u8 *p);
static int func_0018F050(u8 *p);
static int func_0018F0F0(u8 *p);
int func_0018F590(StageHdr *h, FldQ *q, u16 *to, int *k);
int func_0018F8A0(StageHdr *h, FldQ *q);
static int func_0018FAC0(StageHdr *h, u8 *c, int i, int bit);
static void func_0018FCA0(u8 *c, int j);
static void func_00190220(u8 *c, int dir, QVec *out, f32 *d);
static void func_001905D0(int a0);

/* tu_00100DE0_gs_dma: start / stop a timer that sets *flag (func_001905D0) [I] */
int func_00191540(int a, int b, int c, int *d);        /* tu_00191540.c: the timer callback */
/* tu_00236970: the StageHdr fA0 bit array / fF0 bit index */
void func_00238780(StageHdr *h, u32 bit);
int func_002383B0(u8 *bits, u32 *cur);
int func_002BA030(u8 k, u8 *a, u8 *b, u8 kind);        /* ObjAction.c: a door's object (func_0018FF00) */
void func_002384D0(StageHdr *h, u8 *a, u8 *b);          /* tu_00236970 (asm, parked): func_0018FF00 */

/* like stg_cur() (types.h) but on the D_004E2DDC words, and the != 2 arm first */
static inline int stg_dd(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

//@ func_0018C930 0x18c930
static void func_0018C930(void *a, int idx)
{
    void *buf = func_001026A0(1, idx, NULL, 1, 0, 0, D_003775C0, 0x133);
    func_0018CF00(a, buf, func_00102650(1, idx));
}

extern int D_00377320[];            /* .rodata file index per stage texture set (Info64.f2) */
extern int D_00377390[];            /* .rodata file index per f432C id, read as [id - 0x20] */

/* loads the stage's Field object: all five in game mode 2 (one per f432C id), else the current
   one */
//@ func_0018C9A0 0x18c9a0
void func_0018C9A0(void)
{
    u32 i;
    StageHdr *h = D_004CA8D0;
    D_0039C4E8 = h;
    if (D_004E2DC0[0] == 2) {
        for (i = 0; i < 5; h++, i++) {
            func_0018C930(h, D_00377390[D_004DEAB0.f432C[i] - 0x20]);
            func_0018E5C0(h, D_004DEAB0.f432C[i]);
        }
    } else {
        StageHdr *cur;
        Info64 *r;
        int k = stg_cur();
        if (D_004E2DC0[0] == 2) {
            k = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            k = 0x55;
        }
        cur = *(StageHdr **)&D_0039C4E8;    /* the cast keeps the read-back's sign extension */
        r = &D_004C7844[0][k];
        func_0018C930(cur, D_00377320[r->f2]);
        func_0018E5C0(cur, stg_dd());
    }
    func_0018EC20();
}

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
static u32 func_0018CC10(FldPart **out, FldPack *pk, u32 size)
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

//@ func_0018CCD0 0x18ccd0
static void func_0018CCD0(StageHdr *h, FldPart *part)
{
    FldInfo *info = (FldInfo *)part->p;   /* loaded right after part->size */
    u32 size;
    u8 i;
    FldCell *c;
    FldJ j;
    u8 *src;
    h->f54 = part->size >> 6;
    h->f55 = 0;
    h->fF9 = 0;
    size = h->f54 * sizeof(FldCell);
    h->f50 = func_00102D00(size);
    func_00118BC0(h->f50, size);
    for (i = 0; i < h->f54; i++) {
        c = fld_rec(h, i);
        c->f0 = &info[i];
        c->f10 = c->f0->f0;
        func_00118E30(c->f18, c->f0->f10, 8);
        func_00118BC0(c->f14, 3);
        c->f4 = h->f5C + c->f0->f1E * 16;
        if (c->f0->f8 != 0xFF) {
            h->f10[c->f0->f8][0] = i;
            h->f55++;
        }
        for (j = 0; j < 4; j++) {
            if (c->f18[j] & 1) {
                h->fF9++;
            }
        }
    }
    if (D_004E2F7C[0] == 1) {
        src = func_003525B0(4);
        for (i = 0; i < h->f54; i++, src += 0x10) {
            func_00118E30(&fld_rec(h, i)->f10, src, 0x10);
        }
    }
}

/* ---- s01: 0x18cea0, leaf, struct copy with shift */
typedef struct { u32 a; u32 b; } Src_18cea0;
typedef struct { u8 pad[0x58]; u32 x58; u32 x5c; u32 x60; u32 x64; u32 x68; u32 x6c; } Dst_18cea0;
//@ func_0018CEA0 0x18cea0
static void func_0018CEA0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x58 = s->b >> 4;
    d->x5c = s->a;
}

//@ func_0018CEC0 0x18cec0
static void func_0018CEC0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x60 = s->b >> 4;
    d->x64 = s->a;
}

//@ func_0018CEE0 0x18cee0
static void func_0018CEE0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x68 = s->b >> 3;
    d->x6c = s->a;
}

/* the three 16-byte entries at h + 0x70 and the byte at 0xF8 (not in StageHdr yet), and the u16
   tables at h->f8 as members (FLD_TBL's cast gives `addu v1, v0, s1`, the member `s1, v0`) */
typedef struct { int f0; s8 f4; s8 f5; u8 f6; u8 pad7; f32 f8; f32 fC; } FldEnt;
typedef struct { u8 pad[0x70]; FldEnt e[3]; u8 padA0[0xF8 - 0xA0]; u8 fF8; } FldHdrE;
typedef struct { u8 pad[8]; u16 *tbl[2]; } FldHdrT;
static void func_0018D4E0(StageHdr *h);
static void func_0018DD90(StageHdr *h);
void func_00238470(StageHdr *h);                        /* tu_00236970.c */
void func_0021DBE0(StageHdr *h);                        /* tu_0021DBE0 (parked) */

/* batch 97: load the stage file parts into h. Matched by: the three leaf callees above made
   `static` (they never write a0, which stays h across them), the enum counter j (the guarded
   1..2 loop), the cell pairs copied with `*(u16 *)&a` into u32 locals (4-byte stack slots in
   declaration order below parts; u16 locals are packed 2 bytes apart), and k / a / b loaded
   before e is taken (e first gives another register choice) */
//@ func_0018CF00 0x18cf00
static void func_0018CF00(StageHdr *h, void *buf, u32 size)
{
    FldPart *parts;
    int t;
    int n;
    FldJ j;
    u8 i;
    FldEnt *e;
    FldCell *c;
    u32 a;
    u32 b;
    u32 xz;
    h->f0 = buf;
    t = func_00102FD0(0);
    func_0018CC10(&parts, buf, size);
    t = func_00102FD0(t);
    func_0018CEA0((Dst_18cea0 *)h, (Src_18cea0 *)&parts[1]);
    func_0018CEE0((Dst_18cea0 *)h, (Src_18cea0 *)&parts[3]);
    func_0018CEC0((Dst_18cea0 *)h, (Src_18cea0 *)&parts[2]);
    func_0018CCD0(h, parts);
    t = func_00102FD0(t);
    func_00102E90(parts);
    func_00102FD0(t);
    n = h->f54 * h->f54;
    h->f56 = 0;
    func_00118BC0(h->fA0, 0x50);
    h->f8 = func_00102D00(n * 4);
    h->fF4 = func_00102D00(0x14000);
    for (j = 1; j < 2; j++) {
        ((FldHdrT *)h)->tbl[j] = (u16 *)h->f8 + n * j;
    }
    func_0018D4E0(h);
    func_00118BC0(((FldHdrE *)h)->e, 0x30);
    for (i = 0; i < h->f54; i++) {
        FldInfo *info = fld_rec(h, i)->f0;
        u8 k = info->f9;
        *(u16 *)&a = info->f4;
        *(u16 *)&b = info->f6;
        e = &((FldHdrE *)h)->e[k];
        if (e->f0 == 0) {
            ((FldHdrE *)h)->e[k].f4 = ((u8 *)&a)[0] - ((u8 *)&b)[0];
            ((FldHdrE *)h)->e[k].f5 = ((u8 *)&a)[1] - ((u8 *)&b)[1];
            e->f0 = 1;
        }
    }
    h->f4 = func_00102D00(0x1000);
    func_00118BC0(h->f4, 0x1000);
    for (i = 0; i < h->f54; i++) {
        c = fld_rec(h, i);
        *(u16 *)&xz = c->f0->f4;
        ((FldCell **)h->f4)[((u8 *)&xz)[0] + ((u8 *)&xz)[1] * 32] = c;
    }
    for (i = 0; i < 3; i++) {
        e = &((FldHdrE *)h)->e[i];
        if (e->f0 == 0) {
            break;
        }
        e->f8 = e->f4 * 5000;
        e->fC = e->f5 * 5000;
        e->f6 = i;
    }
    ((FldHdrE *)h)->fF8 = i;
    func_0018DD90(h);
    func_00238470(h);
    func_0021DBE0(h);
}

static void func_0018D520(StageHdr *h);

//@ func_0018D1D0 0x18d1d0
static void func_0018D1D0(StageHdr *h)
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

/* returns the end of out (a T3524Fn of tu_003524F0; func_0018CCD0 reads the block back) */
//@ func_0018D230 0x18d230
u8 *func_0018D230(u8 *out)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f55;
    u32 i;
    u32 m;
    for (i = 0; i < n; i++) {
        u8 *e = h->f10[i];      /* record index, byte */
        fld_rec(h, e[0])->f17 = e[1];
    }
    m = h->f54;
    for (i = 0; i < m; i++) {
        func_00118E30(out, &((FldCell *)h->f50)[i].f10, 0x10);
        out += 0x10;
    }
    return out;
}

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
static void func_0018D4E0(StageHdr *h)
{
    h->f100 = func_00102D00(0x800);
    h->f104 = func_00102D00(0x57);
    func_0018D840(h);
}

//@ func_0018D520 0x18d520
static void func_0018D520(StageHdr *h)
{
    func_00102E90(h->f100);
    h->f100 = NULL;
    func_00102E90(h->f104);
    h->f104 = NULL;
}

//@ func_0018D560 0x18d560
static int func_0018D560(StageHdr *h, Key18D480 *k, int *out)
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
static void func_0018D6C0(StageHdr *h, Key18D480 *k, int r)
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

/* empties the node list: all 0x40 nodes free, linked one after the other, the hash chains cut */
//@ func_0018D840 0x18d840
void func_0018D840(StageHdr *h)
{
    u8 id;
    u8 n;
    FldNode *p;
    func_00118BC0(h->f100, 0x800);
    func_00118950(h->f104, 0x57, 0xFF);
    h->f108 = 0;
    h->f109 = 0x3F;
    p = h->f100;
    p->f4 = &h->f108;
    n = 0x40;
    id = 1;
    while (--n > 0) {
        FldNode *q = p + 1;
        p->fD = id;
        id++;               /* before the next store: decides the loop's instruction order */
        q->f4 = &p->fD;
        p = q;
    }
    p->fD = 0xFF;
}

int func_001FC110(void *a, void *b);        /* StgTexture.c (void there; it returns func_001FBB50's result) */
int func_001FB880(void *a, void *b);        /* StgTexture.c */

/* the ray (tu_00236970's TuRay): two x / z points, mode bit 0: stop r short of the end, bit 1: use the node list */
typedef struct {
    f32 *a;                 /* 0x0 */
    f32 *b;                 /* 0x4 */
    int mode;               /* 0x8 */
    f32 r;                  /* 0xC */
} FldRay;

/* the cell at c, NULL outside the grid (fld_cell with the index sum the other way round) */
static inline FldCell *fld_cell_xz(StageHdr *h, u8 *c)
{
    FldCell *r;
    if (c == NULL || c[0] < 0 || c[0] > 0x1F || c[1] < 0 || c[1] >= 0x20) {
        r = NULL;
    } else {
        r = ((FldCell **)h->f4)[c[0] + c[1] * 32];
    }
    return r;
}

/* line-of-sight test between the two field points of s, with the 0x40 results kept in the node
   list */
//@ func_0018D8E0 0x18d8e0
int func_0018D8E0(StageHdr *h, FldRay *s)
{
    u8 c0[2];
    u8 c1[2];
    int hit;
    QVec a;
    QVec b;
    QVec c;
    QVec m;
    QVec e;
    QVec g;
    int keep = (s->mode & 2) != 0;
    f32 *p0;
    f32 *p1;
    FldCell *k0;
    FldCell *k1;
    int i0;
    u8 i1;
    QVec *pa;
    QVec *pb;
    QVec *src;
    QVec *hi;
    f32 d2, d;

    if (keep && func_0018D560(h, (Key18D480 *)s, &hit)) {
        return hit;
    }
    p0 = s->a;
    p1 = s->b;
    c0[0] = (int)p0[0] / 5000;
    c0[1] = (int)p0[1] / 5000;
    c1[0] = (int)p1[0] / 5000;
    c1[1] = (int)p1[1] / 5000;
    k0 = fld_cell_xz(h, c0);
    if (k0 == NULL) {
        return 0;
    }
    k1 = fld_cell_xz(h, c1);
    if (k1 == NULL) {
        return 0;
    }
    i0 = k0->f0->f9;
    i1 = k1->f0->f9;
    a.x = p0[0] - ((FldHdrE *)h)->e[i0].f8;
    a.y = 0.0f;
    a.z = p0[1] - ((FldHdrE *)h)->e[i0].fC;
    a.w = 1.0f;
    a.y = func_00193780(i0);
    a.w = 1.0f;
    b.x = p1[0] - ((FldHdrE *)h)->e[i1].f8;
    b.y = 0.0f;
    b.z = p1[1] - ((FldHdrE *)h)->e[i1].fC;
    b.w = 1.0f;
    b.y = func_00193780(i1);
    b.w = 1.0f;
    if (i0 == i1) {
        pa = &a;
        pb = &b;
    } else {
        if (i1 < i0) {
            src = &b;
            hi = &a;
            pa = hi;
            pb = &c;
        } else if (i0 < i1) {
            src = &a;
            hi = &b;
            pa = &c;
            pb = hi;
        }
        vu0CopyVector(&c, src);
        c.y = hi->y;
        if (func_001FA700(&c) <= hi->y) {
            return 0;
        }
    }
    d2 = vu0Distance2XZ(pa, pb);
    if (d2 < 0.1f * 0.1f) {
        return 1;
    }
    if (!(s->mode & 1)) {
        hit = func_001FC110(pa, pb);
    } else {
        d = vu0Sqrt(d2);
        if (d - s->r < 0.1f) {
            hit = func_001FB880(pa, pb);
        } else {
            vu0SubVector(&e, pb, pa);
            vu0ScaleVector(&g, &e, (d - s->r) / d);
            vu0AddVector(&m, pa, &g);
            hit = func_001FC110(pa, &m) && func_001FB880(&m, pb);
        }
    }
    if (keep) {
        func_0018D6C0(h, (Key18D480 *)s, hit);
    }
    return hit;
}

/* the FldJ counter keeps the inner loop's unfolded guard (slti at, s0(=0), 2); the outer guard
   is folded in the original (blez f54), as MWCC folds it for a plain for (batch 90) */
//@ func_0018DD90 0x18dd90
static void func_0018DD90(StageHdr *h)
{
    u8 i;
    FldJ j;
    for (i = 0; i < h->f54; i++) {
        for (j = 0; j < 2; j++) {
            func_0018DE30(h, (u8 *)h->f50 + i * 0x80, j);
        }
    }
}

/* an entry of the FLD_TBL u16 tables: route length (0xFFF = none) and first step */
typedef struct {
    u16 d : 12;
    u16 k : 4;
} FldDist;
/* a neighbour test of D_0037C460 (as tu_00236970's TuFn) */
typedef struct {
    int (*fn)(StageHdr *h, u8 *a, u8 *b, int arg);
    int arg;
} FldFn;
extern const u16 D_003775D0[];      /* .rodata cost per direction (const: batch 139, func_0018E410) */
extern const int D_0037C440[];      /* .rodata (func_0018E410) */
extern int D_0037C410[];            /* .rodata direction of neighbour k (-1 / >= 8: a test) */
extern FldFn D_0037C460[11];        /* .rodata the 11 neighbour tests */

/* func_0018DE30 (batch 109): Dijkstra from the record rec over table j - fills its FLD_TBL row
   with the route length to every record and the first step k (neighbour 1-10 of D_0037C410 /
   D_0037C460), with a binary heap of record indices (heap) and their heap slots (pos, 0xFF =
   not queued). Cost: D_003775D0[dir] for an open side (mask bit of j), + 0x100 for a side with
   bit 0 only, 2 through a neighbour test. What it needed: the FldJ counter written `kk <= 10`
   (keeps the constant-init guard like `< 11`, but the bottom test is `slti at` - `< 11` gives
   `slti v0`), the sift-down child index as an int `c` set from `(u8)(i * 2 + 1)`, the table
   entry through a pointer set before the cell store, `cnt--` after the popped entry is read,
   and `p = pos[ni]` read before the row store. */
//@ func_0018DE30 0x18de30
static void func_0018DE30(StageHdr *h, void *rec, int j)
{
    u8 idx;
    u8 mask;
    u16 *row;
    u8 *heap;
    u8 *pos;
    u8 cnt;
    FldDist *e;
    u16 d;
    u16 k;
    FldJ kk;
    idx = (FldCell *)rec - (FldCell *)h->f50;
    row = FLD_TBL(h, j) + idx * h->f54;
    mask = D_003775E0[j];
    heap = func_00102D00(h->f54);
    pos = func_00102D00(h->f54);
    cnt = 0;
    func_00118950(row, h->f54 * 2, 0xFF);
    func_00118950(pos, h->f54, 0xFF);
    pos[idx] = 0;
    heap[0] = idx;
    cnt++;
    e = (FldDist *)&row[idx];
    e->d = 0;
    e->k = 0;
    while (cnt > 0) {
        u8 top = heap[0];
        FldCell *cur;
        e = (FldDist *)&row[top];
        cur = (FldCell *)h->f50 + top;
        d = e->d;
        k = e->k;
        pos[top] = 0xFF;
        cnt--;
        if (cnt > 0) {
            u8 last = heap[cnt];
            u8 i = 0;
            int c;
            u16 ld = ((FldDist *)&row[last])->d;
            heap[0] = last;
            c = i * 2 + 1;
            while (c < cnt) {
                u8 ci = c;
                u8 cn = heap[ci];
                u16 cd = ((FldDist *)&row[cn])->d;
                if (c < cnt - 1) {
                    u8 c2 = c + 1;
                    u8 cn2 = heap[c2];
                    u16 cd2 = ((FldDist *)&row[cn2])->d;
                    if (cd2 < cd) {
                        ci = c2;
                        cn = cn2;
                        cd = cd2;
                    }
                }
                if (cd >= ld) {
                    break;
                }
                heap[i] = cn;
                pos[cn] = i;
                i = ci;
                c = (u8)(i * 2 + 1);
            }
            heap[i] = last;
            pos[last] = i;
        }
        for (kk = 1; kk <= 10; kk++) {
            int dir = D_0037C410[kk];
            FldCell *nb;
            u16 cost;
            if (dir >= 0 && dir < 8) {
                u8 b = cur->f18[dir];
                u8 c2[2];
                if (b & mask) {
                    cost = D_003775D0[dir];
                } else if (b & 1) {
                    cost = D_003775D0[dir] + 0x100;
                } else {
                    continue;
                }
                *(u16 *)c2 = cur->f0->f4;
                c2[0] = c2[0] + D_003772E0[dir];
                c2[1] = c2[1] + D_00377300[dir];
                nb = fld_cell(h, c2);
            } else {
                u8 c3[2];
                FldFn *t;
                t = &D_0037C460[kk];
                *(u16 *)c3 = cur->f0->f4;
                if (!t->fn(h, c3, c3, t->arg)) {
                    nb = NULL;
                } else {
                    nb = fld_cell(h, c3);
                }
                if (nb == NULL) {
                    continue;
                }
                cost = 2;
            }
            {
                u16 nd = d + cost;
                u8 ni = nb - (FldCell *)h->f50;
                FldDist *ne = (FldDist *)&row[ni];
                if (nd < ne->d) {
                    u8 p;
                    p = pos[ni];
                    ne->d = nd;
                    ne->k = (cur == rec) ? kk : k;
                    if (p == 0xFF) {
                        p = cnt;
                        cnt++;
                    }
                    while (p > 0) {
                        u8 par = (p - 1) / 2;
                        u8 pn = heap[par];
                        if (((FldDist *)&row[pn])->d < nd) {
                            break;
                        }
                        heap[p] = pn;
                        pos[pn] = p;
                        p = par;
                    }
                    heap[p] = ni;
                    pos[ni] = p;
                }
            }
        }
    }
    func_00102E90(heap);
    func_00102E90(pos);
}

/* Batch 139 (batch 138's const sweep): matched once D_003775D0 / D_0037C440 are declared const -
   MWCC schedules a load from a const object above the prologue's register saves (95.3% before). */
//@ func_0018E410 0x18e410
static void func_0018E410(StageHdr *h, u8 b, u8 c, int t)
{
    FldJ j;
    u16 w = D_003775D0[t];
    int v = D_0037C440[t];
    for (j = 0; j < 2; j++) {
        u8 i = 0;
        u8 m;
        u16 *row = *(u16 **)((u8 *)h + 8 + (u32)j * 4);
        u16 *rc = row + c * h->f54;
        if (h->f54 > 0) {
            do {
                FldDist *e = (FldDist *)&row[b];
                u16 d = e->d;
                u16 k = (b == i) ? v : e->k;
                if (d != 0xFFF) {
                    m = 0;
                    if (h->f54 > 0) {
                        do {
                            FldDist *q = (FldDist *)&row[m];
                            u16 x = ((FldDist *)&rc[m])->d;
                            u16 cur = q->d;
                            if (x != 0xFFF) {
                                u16 s = x + (d + w);
                                if (s < cur) {
                                    q->d = s;
                                    q->k = k;
                                }
                            }
                            m++;
                        } while (m < h->f54);
                    }
                }
                row += h->f54;
                i++;
            } while (i < h->f54);
        }
    }
}

//@ func_0018E5C0 0x18e5c0
static void func_0018E5C0(StageHdr *h, int id)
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

//@ func_0018E700 0x18e700
static void func_0018E700(u8 *c, int k)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    union { u16 w; u8 b[2]; } t;
    u8 m[2];
    FldCell *a, *b;
    u8 d;
    int i;
    a = fld_cell(h, c);
    m[0] = c[0] + D_003772E0[k];
    m[1] = c[1] + D_00377300[k];
    b = fld_cell(h, m);
    if (a == NULL || b == NULL) {
        return;
    }
    if (k < 4) {
        t.w = *(u16 *)c;
    } else {
        t.w = *(u16 *)m;
        k = (k + 4) & 7;
    }
    switch (k) {
    case 0:
        d = 0;
        break;
    case 2:
        d = 1;
        break;
    default:
        return;
    }
    for (i = 0; i < n; i++) {
        StageHdrEnt *e = &h->f10C[i];
        if (e->fB == 0xFF && !(e->fA & 0x40) && (e->fA & 1) == d && e->f8 == t.b[0] && e->f9 == t.b[1]) {
            int r = func_0018F0F0((u8 *)e);
            if (D_0039C4E8->f10C[(u32)i].fA & 0x20) {
                if ((D_0058DBA0[0x278 + (i >> 3)] & (u8)(1 << (i % 8))) ? !(r != 0) : r) {
                    func_0018EA70(r);
                }
            } else if (r) {
                D_0058DBA0[0x278 + (i >> 3)] |= (u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] |= (u8)(1 << (i % 8));
            } else {
                D_0058DBA0[0x278 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
            }
        }
    }
}

//@ func_0018EA70 0x18ea70
static void func_0018EA70(int on)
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

//@ func_0018EC20 0x18ec20
static void func_0018EC20(void)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    int i;
    for (i = 0; i < n; i++) {
        StageHdrEnt *e = &h->f10C[i];
        if (e->fB == 0xFF && (int)e->f8 >= 0 && (int)e->f8 < 0x20 && (int)e->f9 >= 0 && (int)e->f9 < 0x20) {
            int r = func_0018F010((u8 *)e);
            if (D_0039C4E8->f10C[(u32)i].fA & 0x20) {   /* (u32): i * 12 recomputed, not the loop IV */
                if ((D_0058DBA0[0x278 + (i >> 3)] & (u8)(1 << (i % 8))) ? !(r != 0) : r) {
                    func_0018EA70(r);
                }
            } else if (r) {
                D_0058DBA0[0x278 + (i >> 3)] |= (u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] |= (u8)(1 << (i % 8));
            } else {
                D_0058DBA0[0x278 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
            }
        }
    }
}

/* func_0018EC20 for the entries without fA bit 0x40, through func_0018F0F0 */
//@ func_0018EE10 0x18ee10
void func_0018EE10(void)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    int i;
    for (i = 0; i < n; i++) {
        StageHdrEnt *e = &h->f10C[i];
        if (e->fB == 0xFF && !(e->fA & 0x40) && (int)e->f8 >= 0 && (int)e->f8 < 0x20 && (int)e->f9 >= 0 && (int)e->f9 < 0x20) {
            int r = func_0018F0F0((u8 *)e);
            if (D_0039C4E8->f10C[(u32)i].fA & 0x20) {
                if ((D_0058DBA0[0x278 + (i >> 3)] & (u8)(1 << (i % 8))) ? !(r != 0) : r) {
                    func_0018EA70(r);
                }
            } else if (r) {
                D_0058DBA0[0x278 + (i >> 3)] |= (u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] |= (u8)(1 << (i % 8));
            } else {
                D_0058DBA0[0x278 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
            }
        }
    }
}

//@ func_0018F010 0x18f010
static int func_0018F010(u8 *p)
{
    if (p[0xA] & 0x40) {
        return func_0018F050(p);
    } else {
        return func_0018F0F0(p);
    }
}

//@ func_0018F050 0x18f050
static int func_0018F050(u8 *p)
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

/* The stack re-read of c[1] inside fld_cell(h, c): the caller's n[1] sum reads c[1] through
   a pointer to the local array (q), c[0] directly. A load through a pointer is killed by the
   later stores to n[]; the named element is not, so fld_cell reuses c[0] and reloads c[1]
   (reread study R4, batch 42). */
//@ func_0018F0F0 0x18f0f0
#pragma push
#pragma opt_rebuildconditionals off
static int func_0018F0F0(u8 *p)
{
    StageHdr *h = D_0039C4E8;
    u8 fl = p[0xA];
    int s = (fl & 0x80) != 0;
    int d;
    u8 c[2], n[2];
    u8 *q = c;
    FldCell *a, *b;
    int r;
    if (!(fl & 1)) {
        d = 0;
    } else {
        d = 2;
    }
    c[0] = p[8];
    c[1] = p[9];
    n[0] = c[0] + D_003772E0[d];
    n[1] = q[1] + D_00377300[d];
    a = fld_cell(h, c);
    b = fld_cell(h, n);
    if (a == NULL || b == NULL) {
        return 0;
    }
    {
        u32 x = a->f10 & b->f10;
        u32 o = a->f10 | b->f10;
        if (o & 0x2000000) {
            return 0;
        }
        if ((x & 0x40) && !(o & 0x1000000)) {
            return 0;
        }
    }
    r = func_0018FAC0(h, c, d, 0);
    return s ? r : !(r != 0);
}
#pragma pop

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

/* e->f10 is loaded three times: the tests go through f (declared inside the block, so the
   first folds into 0x10(a2) with the addiu in the delay slot), the |= through e. Load 3 is a
   real aliasing reload (the store through e kills loads through f); load 2 right after load 1
   needs the volatile (reread study R3, batch 42). */
//@ func_0018F370 0x18f370
void func_0018F370(u8 *c)
{
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e != NULL) {
        volatile u32 *f = &e->f10;
        if (!(*f & 0x1000000)) {
            e->f10 |= 0x1000000;
            if (*f & 0x40) {
                func_0018EC20();
                func_002B9E70(c);
            }
        }
    }
}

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

/* one step of the route q->a -> q->b over table q->f0: *to = the next cell, *k = the neighbour
   test taken (1-10 of D_0037C410 / D_0037C460, 0 = none); 0 when there is no route (then *to =
   q->a) or the side it crosses is closed for the table's mask. Batch 219: the cell's side byte
   through a block-local `u8 v` gives the original's `and v0, a0, v0` (any order of the plain
   `&` gives the operands swapped) */
//@ func_0018F590 0x18f590
int func_0018F590(StageHdr *h, FldQ *q, u16 *to, int *k)
{
    int d;
    int ok = 1;
    FldCell *a, *b;
    if (h->f56 & (1 << q->f0)) {
        *to = q->a;
        if (k != NULL) {
            *k = 0;
        }
        return 0;
    }
    a = fld_cell(h, (u8 *)&q->a);
    b = fld_cell(h, (u8 *)&q->b);
    if (a == NULL || b == NULL) {
        *to = q->a;
        if (k != NULL) {
            *k = 0;
        }
        return 0;
    }
    if (a == b) {
        *to = q->a;
        d = 0;
    } else {
        u8 ia = a - (FldCell *)h->f50;
        u8 ib = b - (FldCell *)h->f50;
        FldDist *e = (FldDist *)&(FLD_TBL(h, q->f0) + ia * h->f54)[ib];
        u8 c[2];
        FldFn *f;
        FldCell *nb;
        int dir;
        if (e->d == 0xFFF) {
            *to = q->a;
            if (k != NULL) {
                *k = 0;
            }
            return 0;
        }
        d = e->k;
        dir = D_0037C410[d];
        if (dir >= 0 && dir < 8) {
            u8 v = ((u8 *)a)[dir + 0x18];
            if (!(v & D_003775E0[q->f0])) {
                ok = 0;
            }
        }
        f = &D_0037C460[d];
        *(u16 *)c = a->f0->f4;
        if (!f->fn(h, c, c, f->arg)) {
            nb = NULL;
        } else {
            nb = fld_cell(h, c);
        }
        *to = nb->f0->f4;
    }
    if (k != NULL) {
        *k = d;
    }
    return ok;
}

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
    if (func_0018F590(D_0039C4E8, &q, (u16 *)out, 0) == 0) {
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
static int func_0018FAC0(StageHdr *h, u8 *c, int i, int bit)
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
int func_0018FB90(u8 *a, int b, u8 kind)
{
    if (func_0018FF00(a, b, kind)) {
        if (fb_ok(kind)) {
            func_0018FCA0(a, b);
        }
        return 1;
    }
    return 0;
}

static inline f32 fld_fabs(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* (once per D_004E2F70 bit 0x400000) puts the camera at the cell c (j >= 4: the neighbour in
   direction j, looking back) facing the direction func_00190220 returns */
//@ func_0018FCA0 0x18fca0
static void func_0018FCA0(u8 *c, int j)
{
    u8 n[2];
    u8 m[2];
    QVec v;
    QVec d;
    StageHdr *h;
    FldCell *e;
    FldBits *b;
    f32 a;
    if (D_004E2F70[0] & 0x400000) {
        return;
    }
    h = D_0039C4E8;
    if (j < 4) {
        *(u16 *)n = *(u16 *)c;
    } else {
        n[0] = c[0] + D_003772E0[j];
        n[1] = c[1] + D_00377300[j];
        j = (j + 4) & 7;
    }
    e = fld_cell(h, n);
    b = &e->f0->f28[j];
    if (!b->b6) {
        func_00190220(n, j, &v, &d.x);
    } else {
        m[0] = n[0] + D_003772E0[j];
        m[1] = n[1] + D_00377300[j];
        func_00190220(m, (j + 4) & 7, &v, &d.x);
    }
    if (fld_fabs(d.z - 1.0f) < 0.0001f) {
        a = 0.0f;
    } else if (fld_fabs(d.x - 1.0f) < 0.0001f) {
        a = 1.5707964f;
    } else if (fld_fabs(1.0f + d.z) < 0.0001f) {
        a = 3.1415927f;
    } else if (fld_fabs(1.0f + d.x) < 0.0001f) {
        a = -1.5707964f;
    } else {
        a = 0.0f;
    }
    D_004E2F70[0] |= 0x400000;
    func_00343BA0((Vec4s *)&v, b->k, a);
}

/* open (kind 0 / 2) or close (1 / 3) the side between cell c and its neighbour in direction j:
   0 when it is already so; the door object (func_002BA030), the side bits 0x18 of both cells,
   the route tables (func_0018E410 both ways, or a pending pass), the side's objects. Batch 219:
   the two lookups written out (not fld_cell) with the locals declared `a, b, h, ia, ib` give the
   original's s-registers (with fld_cell no declaration order did: 85.5%); `x = x | y` for the
   side bits after the close */
//@ func_0018FF00 0x18ff00
int func_0018FF00(u8 *c, int j, u8 kind)
{
    FldCell *a;
    FldCell *b;
    StageHdr *h = D_0039C4E8;
    u8 ia;
    u8 ib;
    u8 n[2];
    u8 pa[2];
    u8 pb[2];
    int open;
    int f9;
    n[0] = c[0] + D_003772E0[j];
    n[1] = c[1] + D_00377300[j];
    if (c == NULL || (int)c[0] < 0 || (int)c[0] >= 0x20 || (int)c[1] < 0 || (int)c[1] >= 0x20) {
        a = NULL;
    } else {
        a = ((FldCell **)h->f4)[c[1] * 32 + c[0]];
    }
    if (n == NULL || (int)n[0] < 0 || (int)n[0] >= 0x20 || (int)n[1] < 0 || (int)n[1] >= 0x20) {
        b = NULL;
    } else {
        b = ((FldCell **)h->f4)[n[1] * 32 + n[0]];
    }
    if (a == NULL || b == NULL) {
        return 0;
    }
    switch (kind) {
    case 0:
    case 2:
        open = 1;
        break;
    case 1:
    case 3:
        open = 0;
        break;
    default:
        open = 0;
        break;
    }
    ia = a - (FldCell *)h->f50;
    ib = b - (FldCell *)h->f50;
    *(u16 *)pa = a->f0->f6;
    f9 = b->f0->f9;
    *(u16 *)pb = b->f0->f6;
    if (!(((u8 *)a)[j + 0x18] & 0x18)) {
        if (!open) {
            return 0;
        }
        func_002BA030(f9, pa, pb, kind);
        a->f18[j] |= 0x18;
        b->f18[(j + 4) & 7] |= 0x18;
        func_0018E410(h, ia, ib, j);
        func_0018E410(h, ib, ia, (j + 4) & 7);
    } else {
        if (open) {
            return 0;
        }
        func_002BA030(f9, pa, pb, kind);
        a->f18[j] &= ~0x18;
        a->f18[j] = a->f18[j] | a->f0->f10[j];
        b->f18[(j + 4) & 7] &= ~0x18;
        b->f18[(j + 4) & 7] = b->f18[(j + 4) & 7] | b->f0->f10[(j + 4) & 7];
        h->f56 |= 3;
        h->f57 = 0;
    }
    func_0018E700(c, j);
    func_002384D0(h, c, n);
    return 1;
}

//@ func_00190220 0x190220
static void func_00190220(u8 *c, int dir, QVec *out, f32 *d)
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

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
/* the game's LCG on the scratchpad word 0x15C (as MotionManager.c rand_sp) */
inline u32 fld_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* collects the (cell, direction) pairs of the records whose f18[j] bit 0 is set and that
   func_0018FF00 accepts, then passes a random one to func_0018FCA0 */
/* n is reused as the counter and the record offset is a byte-offset local: both give the original's s1 / s3 */
//@ func_00190350 0x190350
void func_00190350(u8 kind)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->fF9;
    u16 *cells;
    u8 *dirs;
    u32 i;
    FldJ j;
    u8 c[2];
    u32 off;
    u16 *w;
    if (n != 0) {
        cells = func_00102D00(n * 2);
        dirs = func_00102D00(n);
        n = 0;
        i = 0;
        if (h->f54 != 0) {
            w = cells;
            off = 0;
            do {
                FldCell *r = (FldCell *)((u8 *)h->f50 + off);
                for (j = 0; j < 4; j++) {
                    *(u16 *)c = r->f0->f4;
                    if ((r->f18[j] & 1) && func_0018FF00(c, j, kind)) {
                        *w = *(u16 *)c;
                        dirs[n] = j;
                        n++;
                        w++;
                    }
                }
                i++;
                off += 0x80;
            } while (i < h->f54);
        }
        if (fb_ok(kind)) {
            u32 k = n ? fld_rand() % n : 0;
            func_0018FCA0((u8 *)&cells[k], dirs[k]);
        }
        func_00102E90(cells);
        func_00102E90(dirs);
    }
}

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

/* "timer not expired" materialised in a local (sltu; xori 1; beqz): the bit-scan loop's tests;
   the first loop's `!done` tests the word directly */
static inline int tm_ok(int *f)
{
    int z = !(*f != 0);
    return z;
}

/* a0 != 0: bounded by the 0x75300 timer (func_00102330 sets done); runs the pending f50 record
   passes (f56 bits 0/1, f57 next record), then the fA0 bit scan (f56 bit 7) */
//@ func_001905D0 0x1905d0
static void func_001905D0(int a0)
{
    StageHdr *h = D_0039C4E8;
    int i = 0;
    int t = -1;
    int done = 0;
    if (a0) {
        t = func_00102330(0x75300, func_00191540, &done);
    }
    while (i < 2 && !done) {
        if (h->f56 & (1 << i)) {
            if (h->f57 != h->f54) {
                func_0018DE30(h, (FldCell *)h->f50 + h->f57, i);
                h->f57++;
            } else {
                h->f56 &= (u8)~(1 << i);
                i++;
                h->f57 = 0;
            }
        } else {
            i++;
        }
    }
    if (h->f56 & 0x80) {
        while (tm_ok(&done)) {
            func_00238780(h, h->fF0);
            h->fA0[h->fF0 >> 3] &= (u8)~(1 << (h->fF0 & 7));
            if (func_002383B0(h->fA0, &h->fF0) == 0) {
                h->f56 &= 0x7F;
                break;
            }
        }
    }
    if (a0) {
        func_00102310(t);
    }
}
