/* func_001FDAA0 - NON-MATCHING (StgTexture.c, batch 6).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/StgTexture/func_001FDAA0.c --diff
 */
/* PARKED: 4 bad, orig 121 / compiled 121 insns, 96.7% (5 harness runs, ~20 variants).
 * Residual: stack slot only - the original keeps the spilled return value "ret" at
 * 0xD0(sp) (bottom of the 16-byte local area), this C at 0xDC(sp); all code, the three
 * sq/lq spills (0xA0/0xB0/0xC0) and every register match. Tried: ret as void * / u16 * /
 * int, ret declared first / last / between, other decl orders, K&R vs prototype
 * definition (same). "a != 0" (not "a ||") is needed for the andi re-mask of a. */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SecretsScene.h"

/* a word of the scratchpad work area (0x70000000 + ofs) */
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define SPR_ADDR(ofs) ((void *)(0x70000000 + (ofs)))

/* DMA packet write pointer at SPR 0x158: the original's packet macros [I: forms that match
   func_001FC430 - the 32-bit stores force a reload of the pointer, the 64-bit ones do not] */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define PKT64(a, b) do { u64 *_q = SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); SPR(u64 *, 0x158) = _q + 2; } while (0)

/* 0x70-byte object, array at SPR 0x1D0 */
typedef struct {
    u8 pad00[0x54];
    u16 f54;        /* 0x54 */
    u8 pad56[2];
    u16 f58;        /* 0x58 0xFFFF = none */
    u8 f5A;         /* 0x5A */
    u8 f5B;         /* 0x5B */
    u32 f5C;        /* 0x5C bit per entry of the func_002081F0 record */
    u8 pad60;
    u8 f61;         /* 0x61 */
    u8 f62;         /* 0x62 */
    u8 f63;         /* 0x63 */
    u8 f64;         /* 0x64 flags (func_001FD7C0) */
    u8 f65;         /* 0x65 flags (func_001FD5F0) */
    u8 f66;         /* 0x66 state 0..5 */
    u8 pad67;
    u8 f68;         /* 0x68 */
    u8 f69;         /* 0x69 */
    u8 f6A;         /* 0x6A */
    u8 f6B;         /* 0x6B */
    u8 pad6C[4];
} Obj70; /* 0x70 */

/* 100-byte row of 25 ints, array at SPR 0x1DC */
typedef struct {
    int v[25];
} Row25;

/* list node walked by func_001FCB00 */
typedef struct Node {
    int id;             /* 0x0 index into the SPR 0x1D0 array */
    struct Node *next;  /* 0x4 */
} Node;

/* offset table at the start of a loaded file: count, then offsets from the table start */
typedef struct {
    int count;
    int ofs[1];
} OfsTbl;

/* one texture entry of the stage texture file: type 2 has a second image */
typedef struct {
    int type;
    int ofs[2];         /* from the start of this entry */
} TexEnt;

/* 16 bytes per stage texture at SPR 0x760: two GS register values (d[0] from
   func_00107830, d[1] 0x60 or the second image's setting) */
typedef struct {
    u64 d[2];
} TexRegs;

/* TIM2 picture header (file + 0x10) */
typedef struct {
    u8 pad0[4];
    int f4;             /* 0x04 */
    u8 pad8[0x13 - 8];
    u8 f13;             /* 0x13 */
} Tim2Pic;

/* table at SPR 0xB50 */
typedef struct {
    u8 pad[2];
    u8 e[1];            /* 0x2 */
} TblB50;

extern void *D_005830F0[];
extern int D_005830F4[];
extern int D_005830F8[];
extern int D_005830FC[];
extern u8 *D_0039C5F0;
extern float D_0039C648[2];

int func_001FACE0(void *a, void *b, int c);
int func_001FBB50(void *a, void *b, int c, float f);
u32 func_00196F70(void);
void func_00197320(Obj70 *o);
void func_00118920(void *p, u32 qw);
u8 func_002081B0(int a, int b);
void func_00206AA0(int, int);
void func_002066F0(int);
void func_002069F0(void);
void func_00250BF0(void);
void func_00205000(void);
void func_00206C70(void);
int func_002BB320(int r);         /* ObjAction.c */
int func_001972D0(Obj70 *o);
void func_00250970(Obj70 *o, float *pos, Chara *c, int n);
int func_00208260(int a);
void func_001FCFA0(Obj70 *o, int a);
void func_001FD330(Obj70 *o);
int func_001FBE10(void *a, void *b);
extern u8 *D_0039C4C0;
void *func_001FDAA0();   /* (Obj70 *o), K&R definition: see func_001FDC90 */
void func_001FD8E0(Obj70 *o, void *sel);
int func_001FD490(Obj70 *o, u16 *e, void *k, int f);
u8 func_001FD5F0(Obj70 *o, u16 *e);
void *func_00210650(int id);
Node *func_00194990(int a, int b, int c);
u8 func_00194C60(int a, int b, int c, Node *e, u8 f);
u8 func_00194BE0(int b, int c, Node *e, u8 f, int d);
void func_002075F0(int);
void func_002068C0(void);
void func_00207EB0(int);
void func_00197400(void);
int func_00197060(void);
void func_00196FB0(void);
int func_00196FA0(void);
int func_001071B0(void *tim2);                                  /* "TIM2" header check */
void func_00107790(void *tim2, int vram, int cbp, int *pvram, int *pcbp);
u64 func_00107830(void *tim2, int vram, int cbp);
void func_001FC530(u64 *dst, u8 *tim2, u32 second);
void func_001FC6A0(void *buf, int n);
void func_001FC720(OfsTbl *t);
int func_001FCAA0(int a, int b);
void func_001FCAD0(int a, int b, int c);
/* record returned by func_002081F0: entry list at +0x30 (func_002082B0 = next entry) */
typedef struct {
    u8 pad0[4];
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry (u16 id first) */
} Rec2081F0;
Rec2081F0 *func_002081F0(int id);
u16 *func_002082B0(u16 *e);
u32 func_00210670(int id);
u8 *func_00210690(int id);
void func_00197570(Obj70 *o);
void func_001975E0(Obj70 *o);
u8 func_00194D70(int x, int y);
int func_00194690(int x, int y);
u8 func_00194DB0(int x, int y);
extern const int D_003772E0[8];     /* direction tables (Field.c) */
extern const int D_00377300[8];
u8 func_002082E0(u16 *e, u8 v);
u8 func_00208310(u16 *e, u8 v);
u8 func_00208340(u16 *e, u8 v);

//@ func_001FDAA0 0x1fdaa0
void *func_001FDAA0(Obj70 *o) {
    Rec2081F0 *s = func_002081F0(o->f54);
    u16 *p = s->e;
    int sel = 0xFFFF;
    void *ret = NULL;
    u32 i;
    u32 n;
    u8 a;
    u8 b;
    u8 *k;
    u8 *q;
    u32 j;
    for (i = 0; i < s->f4; i++, p = func_002082B0(p)) {
        n = func_00210670(*p);
        a = func_001FD7C0(o, p);
        b = func_001FD5F0(o, p);
        if (n) {
            o->f65 |= b;
            o->f64 |= a;
            if (a != 0 || (b & ~0x80)) /* "a ||" tests s1 unmasked */ {
                k = func_00210650(*p);
                q = func_00210690(*p);
                for (j = 0; j < n; j++, k += 0x20) {
                    o->f5C |= 1 << i;
                    if (q[j] == 4 && sel == 0xFFFF) {
                        sel = func_001FD490(o, p, k, a || (b & 4));
                        ret = p;
                    } else {
                        func_001FD490(o, p, k, a || (b & 4));
                        ret = NULL;
                    }
                }
            }
        }
    }
    return ret;
}
