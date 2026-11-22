/* StateConfig.c -- 0x1EA370-0x1EE660 (34 functions, 0x42F0 bytes).
   Batch 8 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. No VU0 functions.
   Status: 30/34 MATCH (--data clean; batch 8: 13, batch 17: +11, batch 19: +6, all
   harness-only after batch 8). Parked: func_001EAAB0 (nonmatching/StateConfig/),
   func_001EA8C0, func_001EB700, func_001EC600 (best attempts in #if 0 below their INCLUDE_ASM
   lines; docs/notes/batch17.md, batch19.md).
   Options screen: copies the settings bytes after D_004E18F0 and the two pad set-ups in the
   game state to work copies (D_00582950 block, .bss) and back.
   func_001EA430 must stay static (func_001EC170 relies on its clobber set, batch 19).

   Data of this unit: .bss all extern (0x582950-0x582A40). .rodata the C emits (all of
   0x37AFC0-0x37B110): jump tables 0x37AFC0 (0x1C, func_001EA580), 0x37AFE0 (0x3C,
   func_001EADA0), "StateConfig.c" 0x37B020 (0xE, func_001EDC90), 0x37B030 (0x38,
   func_001EDDC0), 0x37B070 (0x18) / 0x37B090 (0x38) / 0x37B0D0 (0x38, func_001EE000). */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"
#include "tu_0017BFE0.h"

/* settings bytes after D_004E18F0 (Flags4E18F0, types.h) [V offsets, I meanings] */
typedef struct {
    u8 lang : 2;        /* bits 0-1 */
    u8 rest : 6;
} Bits4E18F1;
extern Bits4E18F1 D_004E18F1[];
extern u8 D_004E18F2[];
extern u8 D_004E18F4[];
extern volatile s8 D_004E18F5[];  /* volatile: func_001EA370 reads each twice */
extern volatile s8 D_004E18F6[];
extern u8 D_004E18DC[];

/* option work copy (func_001EA370 fills it from the settings) */
typedef struct {
    int f0;             /* 0x00 = D_004E18F5 */
    int f4;             /* 0x04 = D_004E18F6 */
    int f8;             /* 0x08 = D_004E18F5 */
    int fC;             /* 0x0C = D_004E18F6 */
    u8 f10;             /* 0x10 !D_004E18F0.b1 */
    u8 f11;             /* 0x11 D_004E18F0.b2 */
    u8 f12;             /* 0x12 D_004E18F0.f3 == 0 */
    u8 f13;             /* 0x13 D_004E18DC */
    u8 pad14[4];
} CfgOpt; /* 0x18 */

/* pad set-up of player pl in the game state: 0x12-byte records at D_004DEAB0 + 0x2E1C */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;          /* bit 1 (work copy f20 = !b1) */
    u8 b2 : 1;          /* bit 2 (work copy f21 = !b2) */
    u8 rest : 5;
} PadFlags;
typedef struct {
    u8 key[0x11];       /* 0x00 indexed through D_003690F0[] */
    PadFlags fl;        /* 0x11 */
} PadRec; /* 0x12 */
typedef struct {
    u8 head[0x2E1C];
    PadRec pad[2];      /* 0x2E1C */
} GsPad;
/* work copy of one pad set-up */
typedef struct {
    int key[8];         /* 0x00 */
    u8 f20;             /* 0x20 */
    u8 f21;             /* 0x21 */
    u8 pad22[2];
} PadW; /* 0x24 */
extern int D_003690F0[8];   /* .data: byte offsets into PadRec.key */
#define GSPAD(pl) (((GsPad *)&D_004DEAB0)->pad[pl])

/* game-state chara record (GameChara, types.h) with the field this unit reads */
typedef struct {
    u8 pad0[0x28];
    u8 f28;             /* 0x28 (func_001EA580: / 3 = level row) */
    u8 pad29[0xEC - 0x29];
} GChara28; /* 0xEC */
#define GCHARA(ch) (((GChara28 *)&D_004DEAB0)[ch])
extern u8 D_00378680[];     /* .rodata table (StateDemo.c: StageTbl); 0x20-byte chara rows at +0x1550 */

extern CfgOpt D_00582950;
extern int D_005829FC[];
extern int D_00582A00[];
extern int D_00582A04[];
extern void *D_00582A20[];
extern void *D_00582A24[];
extern int D_00582A3C[];
extern u8 D_00582988[];     /* sound settings work copy (5 bytes) */
extern u8 D_00582990[];     /* passed to func_00318330 (func_001EDC90) */
extern int D_00582A18[];
extern u8 D_00582A29[];
extern u8 D_00582A2A[];     /* cursor 0..2 (func_001EB560) */
extern int D_00582A1C[];    /* scroll direction 0 / 1 / 2 (func_001EB0A0) */
extern u8 D_00582A2E[];
extern u8 D_00582A2F[];

extern int D_00582A14[];
extern int D_00582A0C[];    /* key-config edit mode 0 / 1 (func_001EC600) */
extern int D_00582A10[];
extern int D_00582A38[];
extern PadW D_00582964;     /* pad set-up work copy (0x24): D_00582950 + 0x14 */
extern u8 D_00582A28[];
extern u8 D_00582A2B[];
extern u8 D_00582A2C[];
extern u8 D_00582A2D[];
extern u8 D_00582A30[];     /* = func_001EA580(...) */
extern u8 D_00582A32[];
extern u8 D_00582A31[];     /* tens digit kept while D_00582A33 = 0xFF (func_001ED550) */
extern u8 D_00582A33[];
extern u8 D_00582A34[];
extern u8 D_00582A35[];
extern int D_005EC5D8[];    /* .bss word before SaveLoad D_005EC5E0 (saveload.c) */

void func_00318330(void *p);
void func_002F9D10(int);
void func_001EADA0(int);
void func_001EB250(void);
void func_001EB700(void);
void func_001EBB70(void);
void func_001EC170(void);
void func_001EC600(void);
void func_001ECC80(void);
void func_001ED550(void);
void func_001A6730(int);
void func_001B5390(int, u8 *, int);         /* (saveload.c) */
void func_001B6640(int);                    /* (saveload.c) */
int func_00120820(u8 *buf, char *fmt, ...); /* sprintf [I] (saveload.c) */
extern char *const D_003890C4[];            /* .rodata string pointer (3 users, all here) */

/* 0x4E3090 block, 0x128-byte records from +0x2574 (copy of saveload.c's Ent128/E3090) */
typedef struct {
    int f0, f4, f8, fC, f10;    /* +0x00 */
    u8 pad14[0x11F - 0x14];
    u8 f11F;                    /* +0x11F */
    u8 f120;                    /* +0x120 */
    u8 pad121[0x126 - 0x121];
    u8 f126;                    /* +0x126 */
    u8 pad127;
} Ent128; /* 0x128 */
typedef struct {
    u8 pad[0x2574];
    Ent128 e[1];
} Big4E3090;
extern u8 D_004E3090[];
#define E3090(i) (((Big4E3090 *)D_004E3090)->e[i])

/* second pad (0x43FBEC = D_0043FA4C + 0x1A0), same helpers as pad_ok / pad_trig (types.h) */
extern Pad43FA4C D_0043FBEC;
inline int pad1_ok(void) {
    if (D_0043FBEC.f18 & 1) {
        return (D_0043FBEC.f19 & 1) == 1;
    }
    return 0;
}

inline u16 pad1_trig(void) {
    if (pad1_ok()) {
        return D_0043FBEC.trig;
    }
    return 0;
}

inline u16 pad1_rep(void) {
    if (pad1_ok()) {
        return D_0043FBEC.rep;
    }
    return 0;
}

void func_00100EA0(int *a, int *b);
void func_0030C0C0(void);
void func_0030C100(void);
void func_001EA8C0(int pl, PadW *w);
int func_001EAAB0(int pl, PadW *w);
void func_001EAC80(void);
/* saveload.c */
void func_0031FD10(void);
void func_0031FDF0(void);
int func_00322300(void);
int func_00322ED0(void);
void func_00352660(void);
extern int D_005F4200[];    /* .bss (saveload.c: u8[]) */

//@ func_001EA370 0x1ea370
static void func_001EA370(CfgOpt *c)
{
    if (D_004E18F0.b1) {
        c->f10 = 0;
    } else {
        c->f10 = 1;
    }
    if (D_004E18F0.b2) {
        c->f11 = 1;
    } else {
        c->f11 = 0;
    }
    if (!D_004E18F0.f3) {
        c->f12 = 1;
    } else {
        c->f12 = 0;
    }
    c->f13 = D_004E18DC[0];
    c->f8 = D_004E18F5[0];
    c->fC = D_004E18F6[0];
    c->f0 = D_004E18F5[0];
    c->f4 = D_004E18F6[0];
}

//@ func_001EA430 0x1ea430
static void func_001EA430(int pl, PadW *w)
{
    PadFlags *f = &GSPAD(pl).fl;
    u8 *k;

    if (f->b1) {
        w->f20 = 0;
    } else {
        w->f20 = 1;
    }
    if (f->b2) {
        w->f21 = 0;
    } else {
        w->f21 = 1;
    }
    k = GSPAD(pl).key;
    w->key[0] = *(u8 *)(D_003690F0[0] + (u32)k);
    w->key[1] = *(u8 *)(D_003690F0[1] + (u32)k);
    w->key[2] = *(u8 *)(D_003690F0[2] + (u32)k);
    w->key[3] = *(u8 *)(D_003690F0[3] + (u32)k);
    w->key[4] = *(u8 *)(D_003690F0[4] + (u32)k);
    w->key[5] = *(u8 *)(D_003690F0[5] + (u32)k);
    w->key[6] = *(u8 *)(D_003690F0[6] + (u32)k);
    w->key[7] = *(u8 *)(D_003690F0[7] + (u32)k);
}
//@ func_001EA540 0x1ea540
void func_001EA540(u8 *snd)
{
    snd[0] = D_004E18F1[0].lang;
    snd[1] = D_004E18F2[0];
    snd[2] = D_004E18F3[0];
    snd[3] = D_004E18F4[0];
    snd[4] = 0x1D;
}

//@ func_001EA580 0x1ea580
u8 func_001EA580(int ch)
{
    u8 r = 0;
    u8 lv = GCHARA(ch).f28 / 3;
    u8 *b = D_00378680 + ch * 0x20;

    switch (b[0x1551]) {
    case 1:
        switch (lv) {
        case 0: case 1: r = 7; break;
        case 2: r = 8; break;
        case 3: r = 9; break;
        case 4: r = 10; break;
        case 5: r = 11; break;
        case 6: r = 12; break;
        }
        break;
    case 0: r = 7; break;
    case 2: r = 7; break;
    }
    return r;
}

//@ func_001EA670 0x1ea670
void func_001EA670(CfgOpt *c)
{
    int x;

    if (c->f10 == 0) {
        D_004E18F0.b1 = 1;
    } else {
        D_004E18F0.b1 = 0;
    }
    if (c->f11 == 1) {
        D_004E18F0.b2 = 1;
    } else {
        D_004E18F0.b2 = 0;
    }
    if (c->f12 == 0) {
        D_004E18F0.f3 = 1;
    } else {
        D_004E18F0.f3 = 0;
    }
    D_004E18DC[0] = c->f13;
    x = c->f4;
    D_004E18F5[0] = c->f0;
    D_004E18F6[0] = x;
    func_00100EA0(&c->f0, &c->f4);
}
//@ func_001EA7C0 0x1ea7c0
int func_001EA7C0(CfgOpt *c)
{
    if (c->f10 == 0) {
        if (!D_004E18F0.b1) return 1;
    } else {
        if (D_004E18F0.b1) return 1;
    }
    if (c->f11 == 1) {
        if (!D_004E18F0.b2) return 1;
    } else {
        if (D_004E18F0.b2) return 1;
    }
    if (c->f12 == 0) {
        if (D_004E18F0.f3 != 1) return 1;
    } else {
        if (D_004E18F0.f3) return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EA8C0);
#if 0
/* PARKED func_001EA8C0: 82.1% (33 bad, 8 runs). Residual: store/load scheduling + register colouring only - the original computes pl*0x12 into a2 with the D_004DEAB0 base in a0 before the (a != 0) sltu, and interleaves port*0x68 after the b2 store; all 25 forms (local orders, byte/record pointers, direct GSPAD stores) keep our order. Flags part (opt_rebuildconditionals off, 'on' if/else, (x == 0) values, '!= 0' bitfield stores) already matches. */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 rest : 4;
} PadBits;
typedef struct {
    u8 pad00[0x4C];
    u16 trig;
    u16 rep;
    u8 pad50[0x14];
    u8 f64;
    u8 f65;
    u8 pad66[2];
} PadPort; /* 0x68 */
extern PadPort D_0043FA00[];
void func_001036C0(int port, int on);
inline int padn_ok(PadPort *p) {
    if (p->f64 & 1) {
        return (p->f65 & 1) == 1;
    }
    return 0;
}
#pragma push
#pragma opt_rebuildconditionals off
void func_001EA8C0(int pl, PadW *w)
{
    PadFlags *f;
    u8 *k;
    int port;
    int on;
    int a, b;
    PadPort *pp;
    PadBits *pb;

    if (w->f20 == 0) on = 0; else on = 1;
    a = w->f20 == 0;
    b = w->f21 == 0;
    if (pl == 0) port = 0;
    if (pl == 1) port = 4;
    f = &GSPAD(pl).fl;
    f->b1 = a != 0;
    func_001036C0(port, on);
    f->b2 = b != 0;
    pp = &D_0043FA00[port];
    pb = (PadBits *)&pp->f64;
    if (padn_ok(pp)) pb->b3 = b != 0;
    k = GSPAD(pl).key;
    *(u8 *)(D_003690F0[0] + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + (u32)k) = w->key[7];
}
#pragma pop
#endif

/* PARKED: nonmatching/StateConfig/func_001EAAB0.c (57.8%, scheduling of the two flag computations
   + loop IV colouring). Batch 19 (3 runs, 18 forms): opt_rebuildconditionals off changes nothing
   here (no if/else on f20 to anchor the loads); flags-first / b-first / || / inline compare /
   record pointer / opt_* pragmas all 53-57.8%. */
INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EAAB0);
//@ func_001EAB70 0x1eab70
void func_001EAB70(u8 *snd)
{
    D_004E18F1[0].lang = snd[0];
    D_004E18F2[0] = snd[1];
    D_004E18F3[0] = snd[2];
    D_004E18F4[0] = snd[3];
    func_00245A50(snd[0]);
    func_0017C270(snd[1], 0);
    func_00245070(snd[2]);
    func_002446F0(snd[3]);
}

//@ func_001EAC00 0x1eac00
int func_001EAC00(u8 *snd)
{
    if (snd[0] != D_004E18F1[0].lang) {
        return 1;
    }
    if (snd[1] != D_004E18F2[0]) {
        return 1;
    }
    if (snd[2] != D_004E18F3[0]) {
        return 1;
    }
    return snd[3] != D_004E18F4[0];
}

//@ func_001EAC80 0x1eac80
void func_001EAC80(void)
{
    u8 snd[5];
    CfgOpt c;
    PadW w[2];

    func_001EA370(&c);
    func_001EA430(0, &w[0]);
    func_001EA430(1, &w[1]);
    func_001EA540(snd);
    func_001EA670(&c);
    func_001EA8C0(0, &w[0]);
    func_001EA8C0(1, &w[1]);
    func_001EAB70(snd);
}

//@ func_001EACF0 0x1eacf0
void func_001EACF0(void)
{
    CfgOpt *const p = &D_00582950;

    func_001EA370(p);
    func_00100EA0(&p->f8, &p->fC);
}
//@ func_001EAD20 0x1ead20
void func_001EAD20(void)
{
    CfgOpt *const p = &D_00582950;

    p->f0 = 0;
    p->f4 = 0;
    func_00100EA0(&p->f0, &p->f4);
}
//@ func_001EAD50 0x1ead50
void func_001EAD50(void)
{
    u8 *const p = D_00582988;

    func_001EA540(p);
    func_00245A50(p[0]);
    func_0017C2C0(p[1]);
    func_00245070(p[2]);
    func_002446F0(p[3]);
}

//@ func_001EADA0 0x1eada0
void func_001EADA0(int s)
{
    u8 *const p = D_00582990;

    D_00582A04[0] = 2;
    switch (s) {
    case 0:
        func_002F9D10(1);
        break;
    case 1:
        if (D_005829FC[0] < s) {
            D_00582A2A[0] = 0;
        }
        func_002F9D10(2);
        break;
    case 2:
        if (D_005829FC[0] < s) {
            D_00582A2E[0] = 0;
            D_00582A2F[0] = 0;
            D_00582A33[0] = 0;
            func_002F9D10(0xB);
            func_002F9D10(0x19);
            func_002F9D10(0x1A);
            func_002F9D10(0x1C);
        }
        func_002F9D10(9);
        func_002F9D10(0x17);
        break;
    case 12:
        D_00582A30[0] = func_001EA580(((int *)p)[D_00582A2E[0]]);
        D_00582A32[0] = 0;
        break;
    case 3:
        func_002F9D10(2);
        break;
    case 5:
        if (D_005829FC[0] < s) {
            D_00582A2B[0] = 0;
            func_001EA370(&D_00582950);
        }
        func_002F9D10(8);
        break;
    case 6:
        func_002F9D10(0xD);
        break;
    case 9:
        if (D_005829FC[0] < s) {
            D_00582A2C[0] = 0;
            func_001EA430(D_00582A14[0], &D_00582964);
            func_002F9D10(0x10);
        }
        if (D_005829FC[0] == 6) {
            func_002F9D10(0x13);
            D_00582A3C[0] = 0;
            D_00582A28[0] = 0;
            func_002F9D10(D_00582A14[0] + 0xE);
        }
        break;
    case 10:
        D_00582A2D[0] = 0;
        func_002F9D10(0x11);
        func_002F9D10(0x17);
        func_002F9D10(0x19);
        break;
    case 7:
        if (D_005829FC[0] < s) {
            func_001EA540(D_00582988);
        }
        func_002F9D10(0x12);
        break;
    case 13:
        D_005EC5D8[0] = 0;
        func_002F9D10(5);
        D_00582A34[0] = 0;
        D_00582A33[0] = 0x28;
        break;
    case 14:
        func_001BF590(0, 6, 8);
        D_00582A04[0] = 3;
        break;
    }
    D_00582A35[0] = 0;
    D_00582A00[0] = s;
}

//@ func_001EB050 0x1eb050
void func_001EB050(void)
{
    func_0030C0C0();
    func_0030C100();
    D_005829FC[0] = D_00582A00[0];
    D_00582A04[0] = 0;
    D_00582A3C[0] = 0;
}
//@ func_001EB0A0 0x1eb0a0
int func_001EB0A0(void)
{
    int r = pad_rep();
    u8 *const p = D_00582990;

    D_00582A1C[0] = 0;
    if (r & 0x2000) {
        D_00582A1C[0] = 2;
        if (D_00582A2F[0] < p[0x68] - 1) {
            D_00582A2F[0]++;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (D_00582A2E[0] < 5) {
                D_00582A2E[0]++;
            }
        } else {
            D_00582A2F[0] = 0;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return 1;
    }
    if (r & 0x8000) {
        D_00582A1C[0] = 1;
        if (D_00582A2F[0] > 0) {
            D_00582A2F[0]--;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (D_00582A2E[0] > 0) {
                D_00582A2E[0]--;
            }
        } else {
            D_00582A2F[0] = p[0x68] - 1;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return 1;
    }
    return 0;
}

//@ func_001EB250 0x1eb250
void func_001EB250(void)
{
    u8 buf[0x100];
    int t = pad_trig();
    int r = pad_rep();
    int k;
    int v;

    k = 5;
    if (E3090(0).f11F) {
        k = 0;
    } else if (E3090(1).f11F) {
        k = 1;
    }
    if (k == 5) {
        v = 0;
    } else {
        v = E3090(k).f120;
    }
    if (k == 0) {
        return;
    }
    if (k == 1) {
        if (v == 4) {
            func_00352660();
            func_00120820(buf, D_003890C4[1]);
            func_001B5390(0, buf, 1);
            func_001B6640(0);
        }
        return;
    }
    if (t & 0x40) {
        if (D_00582A29[0] == 3) {
            if (D_005F4200[0] == 0) {
                func_00120820(buf, D_003890C4[2]);
                func_001B5390(0, buf, 1);
                func_001B6640(0);
            } else {
                func_00120820(buf, D_003890C4[3]);
                func_001B5390(1, buf, 1);
                func_001B6640(1);
            }
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(D_00582A29[0] + 1);
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0017C150();
        func_001EADA0(0xE);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A29[0] = (D_00582A29[0] + 3) % 4;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A29[0] = (D_00582A29[0] + 1) % 4;
    }
}

//@ func_001EB560 0x1eb560
void func_001EB560(void)
{
    int t = pad_trig();
    int r = pad_rep();

    if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(D_00582A2A[0] + 5);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(0);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2A[0] = (D_00582A2A[0] + 2) % 3;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2A[0] = (D_00582A2A[0] + 1) % 3;
    }
}

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EB700);
#if 0
/* PARKED func_001EB700 (batch 19): 98.6% (6 bad, 8 runs). Residual: register colouring only -
   the two luis of the volatile stores after func_001EACF0() come out F6 -> v1, F5 -> v0; the
   original has F6 -> v0, F5 -> v1 (same as func_001EA670) with the same instruction order.
   Writing F5 first gives the original registers but F5 stored first (q1/nv2); tried temps,
   non-volatile casts, pointer locals, inline helpers, declaration orders, comma forms. */
void func_001EB700(void)
{
    int t = pad_trig();
    int r = pad_rep();
    CfgOpt *const p = &D_00582950;

    if (D_00582A3C[0]) {
        if (++D_00582A28[0] > 0xF) {
            func_001EADA0(1);
            D_00582A28[0] = 0;
            D_00582A3C[0] = 0;
        }
        return;
    }
    if (t & 0x40) {
        switch (D_00582A2B[0] + 0xD) {
        case 0x10:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(8);
            break;
        case 0x11:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(1);
            func_001EA670(p);
            break;
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (func_001EA7C0(p)) {
            D_00582A28[0] = 0;
            D_00582A3C[0] = 1;
        } else {
            D_00582A28[0] = 0xF;
            D_00582A3C[0] = 1;
        }
        func_001EACF0();
        D_004E18F6[0] = p->fC;
        D_004E18F5[0] = p->f8;
        func_00100EA0(&p->f8, &p->fC);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2B[0] = (D_00582A2B[0] + 4) % 5;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2B[0] = (D_00582A2B[0] + 1) % 5;
    } else if (r & 0x8000) {
        switch (D_00582A2B[0] + 0xD) {
        case 0xD:
            if (p->f10 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f10 = 0;
            }
            break;
        case 0xE:
            if (p->f11 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f11 = 0;
            }
            break;
        case 0xF:
            if (p->f12 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f12 = 0;
            }
            break;
        case 0x10:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A2B[0] + 0xD) {
        case 0xD:
            if (p->f10 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f10 = 1;
            }
            break;
        case 0xE:
            if (p->f11 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f11 = 1;
            }
            break;
        case 0xF:
            if (p->f12 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f12 = 1;
            }
            break;
        case 0x10:
            break;
        }
    }
}
#endif

//@ func_001EBB70 0x1ebb70
void func_001EBB70(void)
{
    int t = pad_trig();
    int r = pad_rep();
    int v;

    if (D_00582A18[0] == 2) {
        v = func_00322ED0();
        if (v == 1) {
            func_0031FDF0();
            D_00582A18[0] = 1;
        } else if (v == 2) {
            func_0031FDF0();
            D_00582A18[0] = 1;
        }
        func_00103810(0);
    } else if (D_00582A18[0] == 3) {
        v = func_00322300();
        if (v == 1) {
            func_0031FDF0();
            func_001EAC80();
            D_00582A18[0] = 1;
        } else if (v == 2) {
            func_0031FDF0();
            D_00582A18[0] = 1;
        }
        func_00103810(0);
    } else if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0031FD10();
        if (D_00582A35[0] == 0) {
            D_00582A18[0] = 2;
        } else {
            D_00582A18[0] = 3;
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(0);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A35[0] = (D_00582A35[0] + 1) % 2;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A35[0] = (D_00582A35[0] + 1) % 2;
    }
}

//@ func_001EBE20 0x1ebe20
void func_001EBE20(void)
{
    int t = pad_trig();
    int r = pad_rep();
    CfgOpt *const p = &D_00582950;
    int v;

    if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(5);
    } else if (t & 0x800) {
        func_001EAD20();
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if (r & 0x8000) {
        v = p->f0 - 1;
        p->f0 = v < -0x18 ? -0x18 : v;
        func_00100EA0(&p->f0, &p->f4);
    } else if (r & 0x2000) {
        v = p->f0 + 1;
        p->f0 = v < 0x18 ? v : 0x18;
        func_00100EA0(&p->f0, &p->f4);
    } else if (r & 0x1000) {
        v = p->f4 - 1;
        p->f4 = v < -0x18 ? -0x18 : v;
        func_00100EA0(&p->f0, &p->f4);
    } else if (r & 0x4000) {
        v = p->f4 + 1;
        p->f4 = v < 0x18 ? v : 0x18;
        func_00100EA0(&p->f0, &p->f4);
    }
}

//@ func_001EC010 0x1ec010
void func_001EC010(void)
{
    int t0 = pad_trig();
    int t1 = pad1_trig();

    if (t0 & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A14[0] = 0;
        func_001EADA0(9);
    } else if (t1 & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A14[0] = 1;
        func_001EADA0(9);
    } else if (t0 & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(1);
    }
}

//@ func_001EC170 0x1ec170
void func_001EC170(void)
{
    PadW *const w = &D_00582964;
    int t;
    int r;

    if (D_00582A3C[0]) {
        if (++D_00582A28[0] > 0xF) {
            func_001EADA0(6);
            D_00582A14[0] = 0;
            D_00582A3C[0] = 0;
        }
        return;
    }
    if (D_00582A14[0] == 0) {
        t = pad_trig();
        r = pad_rep();
    } else if (D_00582A14[0] == 1) {
        t = pad1_trig();
        r = pad1_rep();
    } else {
        return;
    }
    if (t & 0x40) {
        switch (D_00582A2C[0] + 0x13) {
        case 0x15:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(0xA);
            break;
        case 0x16:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EA8C0(D_00582A14[0], &D_00582964);
            D_00582A3C[0] = 1;
            D_00582A28[0] = 0xA;
            break;
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (func_001EAAB0(D_00582A14[0], w)) {
            D_00582A3C[0] = 1;
            D_00582A28[0] = 0;
        } else {
            D_00582A3C[0] = 1;
            D_00582A28[0] = 0xA;
        }
        func_001EA430(D_00582A14[0], &D_00582964);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2C[0] = (D_00582A2C[0] + 3) % 4;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2C[0] = (D_00582A2C[0] + 1) % 4;
    } else if (r & 0x8000) {
        if (D_00582A2C[0] == 0) {
            if (w->f20 == 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                w->f20 = 0;
            }
        } else if (D_00582A2C[0] + 0x13 == 0x14) {
            if (w->f21 == 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                w->f21 = 0;
            }
        }
    } else if (r & 0x2000) {
        if (D_00582A2C[0] == 0) {
            if (w->f20 == 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                w->f20 = 1;
            }
        } else if (D_00582A2C[0] + 0x13 == 0x14) {
            if (w->f21 == 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                w->f21 = 1;
            }
        }
    }
}

void func_001A6CF0(int);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EC600);
#if 0
/* PARKED func_001EC600 (batch 19): 90.1% (43 bad, 7 runs). Residual, two patterns: (1) the original
   reloads D_00582A14 for func_001A6CF0() in the t & 0x800 path where ours reuses the load of the
   top test (no store or call in between), so a0 stays live and every pad-code register shifts by
   one (a0 -> a1 ...); (2) after the key search loop the original reloads D_00582A2D / D_00582A35
   after the store w->key[i] = ... (treats it as aliasing), ours reuses them. Tried: local pl,
   non-const / int * bases, inline out-parameter pad selection, store through a temp pointer or an
   inline, opt_common_subs / opt_propagation / opt_loop_invariants / opt_lifetimes /
   global_optimizer off. `default: return;` written FIRST in the t & 0x40 switch puts the
   `b +4; ld ra` on the default as in the original (matched part). */
void func_001EC600(void)
{
    PadW *const w = &D_00582964;
    int t;
    int r;
    int i;

    if (D_00582A14[0] == 0) {
        t = pad_trig();
        r = pad_rep();
    } else if (D_00582A14[0] == 1) {
        t = pad1_trig();
        r = pad1_rep();
    } else {
        return;
    }
    if (t & 0x40) {
        switch (D_00582A0C[0]) {
        default:
            return;
        case 0:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 1;
            D_00582A35[0] = w->key[D_00582A2D[0]];
            func_002F9D10(0x18);
            break;
        case 1:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            for (i = 0; i < 8; i++) {
                if (D_00582A35[0] == w->key[i]) {
                    break;
                }
            }
            w->key[i] = w->key[D_00582A2D[0]];
            w->key[D_00582A2D[0]] = D_00582A35[0];
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x10) {
        switch (D_00582A0C[0]) {
        case 0:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(9);
            break;
        case 1:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x800) {
        switch (D_00582A0C[0]) {
        case 0:
            func_001A6CF0(D_00582A14[0]);
            func_001EA430(D_00582A14[0], &D_00582964);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            break;
        case 1:
            break;
        }
    } else if (r & 0x1000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 3) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 7) % 8;
            break;
        }
    } else if (r & 0x4000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] - 1) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 1) % 8;
            break;
        }
    } else if (r & 0x8000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] > 1) {
                if (D_00582A2D[0] <= 3) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 0;
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 1;
                }
            }
            break;
        case 1:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] += 3;
            }
            break;
        case 1:
            break;
        }
    }
}
#endif

extern int D_0036DCF0[];    /* .data: BGM id per sound-test index (snd[4]) */
extern u8 D_004E1889[];     /* .bss: BGM unlocked bits */
int func_0017C250(void);    /* current BGM id [I] */

//@ func_001ECC80 0x1ecc80
void func_001ECC80(void)
{
    int t = pad_trig();
    int r = pad_rep();
    u8 *const p = D_00582988;

    if (D_00582A3C[0]) {
        if (++D_00582A28[0] > 0xF) {
            func_001EADA0(1);
            D_00582A28[0] = 0;
            D_00582A3C[0] = 0;
        }
        return;
    }
    if (t & 0x40) {
        switch (D_00582A35[0] + 0x17) {
        case 0x1B:
            if (D_004E1889[D_0036DCF0[p[4]] >> 3] & (u8)(1 << (D_0036DCF0[p[4]] % 8))) {
                if (D_0036DCF0[p[4]] != func_0017C250()) {
                    func_0017C150();
                    func_0017C170(D_0036DCF0[p[4]]);
                }
            }
            break;
        case 0x1C:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (func_0017C250() != 0x1C) {
                func_0017C150();
                func_0017C170(0x1C);
            }
            func_001EADA0(1);
            func_001EAB70(D_00582988);
            break;
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (func_001EAC00(p)) {
            D_00582A28[0] = 0;
            D_00582A3C[0] = 1;
        } else {
            D_00582A28[0] = 0xF;
            D_00582A3C[0] = 1;
        }
        func_001EAD50();
        if (func_0017C250() != 0x1C) {
            func_0017C150();
            func_0017C170(0x1C);
        }
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A35[0] = (D_00582A35[0] + 5) % 6;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A35[0] = (D_00582A35[0] + 1) % 6;
    } else if (r & 0x8000) {
        switch (D_00582A35[0] + 0x17) {
        case 0x17:
            if (p[0] > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[0]--;
                func_00245A50(p[0]);
            }
            break;
        case 0x18:
            if (p[1] > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[1]--;
                func_0017C2C0(p[1]);
            }
            break;
        case 0x19:
            if (p[2] > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[2]--;
                func_00245070(p[2]);
            }
            break;
        case 0x1A:
            if (p[3] > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[3]--;
                func_002446F0(p[3]);
            }
            break;
        case 0x1B:
            if (p[4] > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[4]--;
            }
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A35[0] + 0x17) {
        case 0x17:
            if (p[0] <= 2) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[0]++;
                func_00245A50(p[0]);
            }
            break;
        case 0x18:
            if (p[1] <= 0xE) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[1]++;
                func_0017C2C0(p[1]);
            }
            break;
        case 0x19:
            if (p[2] <= 0xE) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[2]++;
                func_00245070(p[2]);
            }
            break;
        case 0x1A:
            if (p[3] <= 0xE) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[3]++;
                func_002446F0(p[3]);
            }
            break;
        case 0x1B:
            if (p[4] <= 0x24) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p[4]++;
            }
            break;
        }
    }
}

//@ func_001ED320 0x1ed320
void func_001ED320(void)
{
    u8 buf[0x100];
    int t = pad_trig();
    u8 *p;
    int k;
    int v;

    D_00582A1C[0] = 0;
    k = 5;
    p = D_00582990;
    if (E3090(0).f11F) {
        k = 0;
    } else if (E3090(1).f11F) {
        k = 1;
    }
    if (k == 5) {
        v = 0;
    } else {
        v = E3090(k).f120;
    }
    if (k == 0) {
        return;
    }
    if (k == 1) {
        if (v == 4) {
            func_001A6730(((int *)p)[D_00582A2F[0]]);
        }
        return;
    }
    if (t & 0x800) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00120820(buf, D_003890C4[0]);
        func_001B5390(1, buf, 1);
        func_001B6640(1);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(0);
    } else if (t & 0x20) {
        if (D_00582A10[0] == 0) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(0xD);
        }
    } else if (t & 0x80) {
        if (D_00582A10[0] == 0) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(0xC);
        }
    } else if (func_001EB0A0()) {
        func_002F9D10(0xA);
    }
}

//@ func_001ED550 0x1ed550
void func_001ED550(void)
{
    u8 buf[0x100];
    int t = pad_trig();
    int r = pad_rep();
    u8 *p;
    int k;
    int v;

    k = 5;
    p = D_00582990;
    if (E3090(0).f11F) {
        k = 0;
    } else if (E3090(1).f11F) {
        k = 1;
    }
    if (k == 5) {
        v = 0;
    } else {
        v = E3090(k).f120;
    }
    if (k == 0) {
        return;
    }
    if (k == 1) {
        if (v == 4) {
            func_001A6730(((int *)p)[D_00582A2F[0]]);
        }
        return;
    }
    if (D_00582A34[0]) {
        if (t & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A33[0] = 0x28;
            D_00582A34[0] = 0;
            D_00582A1C[0] = 0;
            func_002F9D10(0x19);
            func_002F9D10(0x1C);
        } else if (t & 0x800) {
            func_00120820(buf, D_003890C4[0]);
            func_001B5390(1, buf, 1);
            func_001B6640(1);
        } else if (r & 0x4000) {
            if (D_00582A34[0]) {
                if (D_00582A33[0] == 0xFF) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A33[0] = D_00582A31[0] * 10;
                    func_002F9D10(6);
                } else if (D_00582A33[0] % 10 <= 8) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A33[0]++;
                }
            }
        } else if (r & 0x1000) {
            if (D_00582A33[0] != 0xFF) {
                if (D_00582A33[0] % 10 == 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A31[0] = D_00582A33[0] / 10;
                    D_00582A33[0] = 0xFF;
                    func_002F9D10(6);
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A33[0]--;
                    func_002F9D10(6);
                }
            }
        } else if (r & 0x2000) {
            if (D_00582A33[0] != 0xFF && D_00582A33[0] <= 0x1D) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A33[0] += 10;
                func_002F9D10(6);
            }
        } else if (r & 0x8000) {
            if (D_00582A33[0] != 0xFF && D_00582A33[0] >= 10) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A33[0] -= 10;
                func_002F9D10(6);
            }
        }
    } else if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A33[0] = 0;
        D_00582A34[0] = 1;
        D_00582A1C[0] = 3;
        func_002F9D10(0x18);
        func_002F9D10(0x1B);
    } else if (t & 0x800) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00120820(buf, D_003890C4[0]);
        func_001B5390(1, buf, 1);
        func_001B6640(1);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(2);
    } else if (t & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(2);
    } else {
        func_001EB0A0();
    }
}

//@ func_001EDAB0 0x1edab0
void func_001EDAB0(void)
{
    u8 buf[0x100];
    int t = pad_trig();
    u8 *const p = D_00582990;
    int k;
    int v;

    D_00582A1C[0] = 0;
    k = 5;
    if (E3090(0).f11F) {
        k = 0;
    } else if (E3090(1).f11F) {
        k = 1;
    }
    if (k == 5) {
        v = 0;
    } else {
        v = E3090(k).f120;
    }
    if (k == 0) {
        return;
    }
    if (k == 1) {
        if (v == 4) {
            func_001A6730(((int *)p)[D_00582A2F[0]]);
        }
        return;
    }
    if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(2);
    } else if (t & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EADA0(2);
    } else if (t & 0x800) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00120820(buf, D_003890C4[0]);
        func_001B5390(1, buf, 1);
        func_001B6640(1);
    } else {
        func_001EB0A0();
    }
}

//@ func_001EDC90 0x1edc90
void func_001EDC90(void)
{
    D_00582A20[0] = func_001026A0(1, 0x30, NULL, 1, 0, 0, "StateConfig.c", 0x7F7);
    D_00582A24[0] = func_001026A0(1, 0x3D, NULL, 1, 0, 0, "StateConfig.c", 0x7F8);
    func_00102930(1);
    D_005829FC[0] = 0;
    D_00582A04[0] = 0;
    D_00582A29[0] = 0;
    D_00582A18[0] = 1;
    D_00582A3C[0] = 0;
    func_00318330(D_00582990);
    if (!func_0017C020()) {
        func_0017C170(0x1C);
    }
    func_002F9D10(0);
    func_0030C0C0();
    func_0030C100();
    func_001BF590(1, 6, 8);
}

//@ func_001EDD90 0x1edd90
void func_001EDD90(void)
{
    func_00102E90(D_00582A24[0]);
    func_00102E90(D_00582A20[0]);
}
//@ func_001EDDC0 0x1eddc0
int func_001EDDC0(void)
{
    switch (D_00582A04[0]) {
    case 0:
        if (D_00582A38[0] == 0) {
            D_00582A04[0] = 1;
        }
        return 1;
    case 1:
        break;
    case 2:
        if (D_00582A38[0] == 0) {
            func_001EB050();
        }
        return 1;
    case 3:
        if (!ready_4E5BCE()) {
            if (D_0039C894.req < 0x1C && D_0039C894.cur != D_0039C894.req) {
                D_0039C894.prev = D_0039C894.cur;
                D_0039C894.cur = D_0039C894.req;
                D_0039C894.next = 0x1C;
            } else {
                D_0039C894.prev = D_0039C894.cur;
                D_0039C894.cur = D_0039C894.next;
                D_0039C894.next = D_0039C894.req;
            }
        }
        return 1;
    }
    switch (D_005829FC[0]) {
    case 0:
        func_001EB250();
        break;
    case 1:
        func_001EB560();
        break;
    case 2:
        func_001ED320();
        break;
    case 12:
        func_001EDAB0();
        break;
    case 13:
        func_001ED550();
        break;
    case 3:
        func_001EBB70();
        break;
    case 5:
        func_001EB700();
        break;
    case 8:
        func_001EBE20();
        break;
    case 6:
        func_001EC010();
        break;
    case 9:
        func_001EC170();
        break;
    case 10:
        func_001EC600();
        break;
    case 7:
        func_001ECC80();
        break;
    }
    return 1;
}

//@ func_001EDFF0 0x1edff0
void func_001EDFF0(void)
{
}

/* func_001EE000 (draw): callees and the .rodata string pointers it passes to func_001AD6D0 */
extern char *const D_00389334[];
extern char *const D_003893A4[];
extern char *const D_003893A8[];
extern char *const D_003893AC[];
extern char *const D_003893B4[];
extern char *const D_003893B8[];
extern char *const D_003893BC[];
extern char *const D_003893C0[];
extern char *const D_00389450[];
extern char *const D_00389454[];
extern char *const D_00389458[];
extern char *const D_0038945C[];
void func_002A6F90(void);
u64 *func_00106170(void);
void func_00106210(u64 *, int);
void func_001062E0(u64 *);
void func_002FABC0(void *);
void func_002FADD0(void *, int, int, int, int, int, int, int, int);
int func_002FCF30(void *, u8);
int func_002FE450(void *, u8);
int func_002FD9E0(void *, void *, u8 *, int, u8, u8);
int func_002FDD20(void *, u8 *, int, u8, u8);
void func_002FDCA0(void *, u8 *, int, u8, u8, u8);
int func_002FE4E0(void *, u8);
void func_00322530(void);
void func_00323100(void);
int func_002FE570(void *, CfgOpt *, u8);
int func_002FEE90(void *);
int func_002FF0C0(void *);
int func_002FF2A0(void *, PadW *, u8);
int func_002FF790(void *, PadW *, u8, u8, int);
int func_002FF940(void *, u8 *, u8);
void func_001AD6D0(char *, int, int);

//@ func_001EE000 0x1ee000
void func_001EE000(void)
{
    u64 *s;

    if (D_005829FC[0] != 8) {
        func_002A6F90();
    }
    s = func_00106170();
    func_00106210(s, 0);
    func_001062E0(s);
    func_002FABC0(D_00582A20[0]);
    func_002FADD0(D_00582A20[0], D_005829FC[0], 0x10, 0xC, 0, 0xD8, 0x23, 0x80, D_00582A14[0]);
    switch (D_005829FC[0]) {
    case 0:
        D_00582A38[0] = func_002FCF30(D_00582A20[0], D_00582A29[0]);
        break;
    case 1:
        D_00582A38[0] = func_002FE450(D_00582A20[0], D_00582A2A[0]);
        break;
    case 2:
        D_00582A38[0] = func_002FD9E0(D_00582A20[0], D_00582A24[0], D_00582990, D_00582A1C[0],
                                      D_00582A2E[0], D_00582A2F[0]);
        break;
    case 12:
        D_00582A38[0] = func_002FDD20(D_00582A20[0], D_00582990, D_00582A1C[0], D_00582A2E[0],
                                      D_00582A2F[0]);
        break;
    case 13:
        func_002FDCA0(D_00582A20[0], D_00582990, D_00582A1C[0], D_00582A2E[0], D_00582A33[0],
                      D_00582A2F[0]);
        break;
    case 3:
        D_00582A38[0] = func_002FE4E0(D_00582A20[0], D_00582A35[0]);
        if (D_00582A18[0] == 3) {
            func_00322530();
        } else if (D_00582A18[0] == 2) {
            func_00323100();
        }
        break;
    case 5:
        D_00582A38[0] = func_002FE570(D_00582A20[0], &D_00582950, D_00582A2B[0]);
        break;
    case 8:
        D_00582A38[0] = func_002FEE90(D_00582A20[0]);
        break;
    case 6:
        D_00582A38[0] = func_002FF0C0(D_00582A20[0]);
        break;
    case 9:
        D_00582A38[0] = func_002FF2A0(D_00582A20[0], &D_00582964, D_00582A2C[0]);
        break;
    case 10:
        if (D_00582A0C[0] == 0) {
            D_00582A38[0] = func_002FF790(D_00582A20[0], &D_00582964, D_00582A2D[0], 0, 0);
        } else {
            D_00582A38[0] = func_002FF790(D_00582A20[0], &D_00582964, D_00582A2D[0], D_00582A35[0], 1);
        }
        break;
    case 7:
        D_00582A38[0] = func_002FF940(D_00582A20[0], D_00582988, D_00582A35[0]);
        break;
    }
    switch (D_005829FC[0]) {
    case 0:
        func_001AD6D0(D_00389334[0], 0x80, 0);
        break;
    case 1:
        func_001AD6D0(D_00389334[0], 0x80, 0);
        break;
    case 2:
        func_001AD6D0(D_003893B4[0], 0x80, 0);
        break;
    case 12:
        func_001AD6D0(D_003893B8[0], 0x80, 0);
        break;
    case 13:
        if (D_00582A34[0] == 1) {
            func_001AD6D0(D_003893C0[0], 0x80, 0);
        } else {
            func_001AD6D0(D_003893BC[0], 0x80, 0);
        }
        break;
    case 3:
        func_001AD6D0(D_00389334[0], 0x80, 0);
        break;
    case 5:
        switch (D_00582A2B[0] + 0xD) {
        case 0xD: case 0xE: case 0xF:
            func_001AD6D0(D_00389454[0], 0x80, 0);
            break;
        case 0x10: case 0x11:
            func_001AD6D0(D_00389450[0], 0x80, 0);
            break;
        }
        break;
    case 8:
        func_001AD6D0(D_003893A4[0], 0x80, 0);
        break;
    case 6:
        func_001AD6D0(D_0038945C[0], 0x80, 0);
        break;
    case 9:
        switch (D_00582A2C[0] + 0x13) {
        case 0x13: case 0x14:
            func_001AD6D0(D_00389454[0], 0x80, 0);
            break;
        case 0x15: case 0x16:
            func_001AD6D0(D_00389450[0], 0x80, 0);
            break;
        }
        break;
    case 10:
        switch (D_00582A0C[0]) {
        case 0:
            func_001AD6D0(D_003893A8[0], 0x80, 0);
            break;
        case 1:
            func_001AD6D0(D_003893AC[0], 0x80, 0);
            break;
        }
        break;
    case 7:
        switch (D_00582A35[0] + 0x17) {
        case 0x17: case 0x18: case 0x19: case 0x1A:
            func_001AD6D0(D_00389454[0], 0x80, 0);
            break;
        case 0x1B:
            func_001AD6D0(D_00389458[0], 0x80, 0);
            break;
        case 0x1C:
            func_001AD6D0(D_00389450[0], 0x80, 0);
            break;
        }
        break;
    }
}
