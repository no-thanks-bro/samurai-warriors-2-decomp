#include "common.h"
#include "linkdata.h"   /* func_00102E90, func_001026A0 */
#include "types.h"      /* D_004E2F70, D_004E2F7C, GameState D_004DEAB0, Big4E5BE0 D_004E5BE0, func_00118E30 */
#include "sc_ubase.h"   /* func_0019A710, func_0019A730 */
#include "sc_sysmsg.h"  /* func_002486C0, func_002486E0 */
#include "ObjAction.h"  /* func_002BB340 */
#include "macros.h"     /* MAX */
#include "tu_0017BFE0.h" /* func_0017C0C0, func_0017C150, func_0017C250 */
#include "Field.h"      /* func_0018FB90, func_0018FF00 */
#include "SceneTitle.h"  /* func_002A8900, func_002A8980, func_002A8A20, func_002A8AA0 */
#include "sc_ctrl.h"     /* this unit's functions other units call (batch 67) */

/* sc_ctrl.c - 0x181EC0-0x18BC80 (130 functions). Batch 31: the first C functions, batch 33: 26 more; see
 * docs/notes/batch31.md / batch33.md. Script command handlers take a u16 argument array. */

/* 0x4C7840 (.bss): start of the unit's work area. Word 0 is the loaded LINKDATA file
 * (func_00185C70 / func_00185C50); 0x4C7844 / 0x4C7848 / 0x4C7854.. are reached through
 * their own D_ labels, the arrays below through this base with the offset in the access
 * (write them with the cast ((ScBlk *)&D_004C7840)->...). */
typedef struct {
    int a;                      /* +0 */
    int b;                      /* +4 */
} ScFlag;
typedef struct {
    void *buf;                  /* 0x0000 */
    u8 pad0004[0x10];
    void *f14[5];               /* 0x0014 (0x4C7854..64) loaded buffers, freed by func_00184F10 */
    u8 pad0028[0x1AE8 - 0x28];
    ScFlag f1AE8[24];           /* 0x1AE8 (0x4C9328) per argument 0 (func_0018A540) */
    int f1BA8[0x10];            /* 0x1BA8 (0x4C93E8) per argument 0 (func_00189410) */
} ScBlk;
extern ScBlk D_004C7840;
/* D_004C7844 (types.h, Info64 *) = buf + 4 */
extern u32 D_004C7848[];        /* = *(u32 *)buf (count) */
extern int D_004C7854[];        /* zeroed by func_00185D00 */
extern int D_004C7858[];
extern int D_004C785C[];
extern int D_004C7860[];
extern int D_004C7864[];

/* 0x4C794C (.bss, 7 units): word 0 points to the current id */
typedef struct {
    int *p;
    u8 *f4;                     /* 0x20-byte records, u16 at +0x14 (func_00185E40) */
    int pad[6];
} Sc4C794C;
extern Sc4C794C D_004C794C;

/* 0x4C7954 (.bss): a loaded table; buf + 0xC is an offset table */
typedef struct {
    u8 *buf;                    /* 0x00 */
    int f4;                     /* 0x04 */
    int f8;                     /* 0x08 base index into the offset table */
    int fC;                     /* 0x0C */
    u8 **f10;                   /* 0x10 pointer table per offset-table index (freed by func_00186420) */
    u8 **f14;                   /* 0x14 pointer table, 0x10-byte u16 command records (freed by func_00186420) */
    u8 pad18[4];
} Sc4C7954;                     /* up to D_004C7970 */
extern Sc4C7954 D_004C7954;
/* f10[k] points to entry k's records: count = byte 4 of the entry (buf + offset table [k]) */
typedef struct {
    u8 f0;
    u8 f1;                      /* saved / loaded by func_00186320 / func_00186220 */
    u8 pad02[0x10];
} Sc12;                         /* 0x12 */

/* 0x4C7970 (.bss): 16 records of 0x170 + a count / index word; saved / loaded as one
 * block (func_0018BA90 / func_0018BAD0). func_0018ADD0 / func_0018AE30 take a pointer to
 * a block of this layout. */
typedef struct {
    f32 x, y;
} ScPt;
typedef struct {
    f32 x, y;
} __attribute__((aligned(8))) ScPt8;   /* copied with ld / sd (func_00189D90) */
typedef struct {
    u8 f0;                      /* 0x00 */
    u8 id;                      /* 0x01 */
    u8 f2;                      /* 0x02 */
    u8 f3;                      /* 0x03 0 = free (func_0018AE30) */
    u32 f4;                     /* 0x04 = D_004E2FAC at set-up (func_0018B130) */
    u32 f8;                     /* 0x08 = D_004E2FAC when f3 is set (func_0018B020) */
    u8 n;                     /* 0x0C pt count, at most 8 */
    u8 m;                       /* 0x0D f50 count, at most 8 */
    u8 fE;                      /* 0x0E */
    u8 pad0F;
    ScPt pt[8];                 /* 0x10 */
    int f50[8];                 /* 0x50 unit indices (func_0018AFB0) */
    u8 f70[0x100];              /* 0x70 passed to func_00120C98 */
} ScEnt;                        /* 0x170 */
typedef struct {
    ScEnt e[16];                /* 0x0000 */
    u32 f1700;                  /* 0x1700 index of the current record (func_0018AEA0) /
                                   record count (func_0018AE30) */
    u32 f1704[8];               /* 0x1704 map entry indices, -1 = none (func_0018AAF0 clears) */
    u32 f1724;                  /* 0x1724 record index set by func_0018ADD0 (< 16: in use) */
    u32 f1728;                  /* 0x1728 */
    u8 pad172C[4];
} ScEnts;                       /* 0x1730 */
extern ScEnts D_004C7970;

/* The two 0x290-byte map objects at 0x58DBA0 (types.h D_0058DBA0, u8[]) and 0x58DE30
 * (the second one, used when D_004E2F70 & 2); func_0018AAF0 clears entry k of both. */
typedef struct {
    u64 a;                      /* 0x00 */
    u64 pad08;
    u64 b;                      /* 0x10 */
    u8 pad18[0x38];
} ScMapSub;                     /* 0x50 */
typedef struct {
    ScMapSub s[3];
} ScMapRec;                     /* 0xF0 */
typedef struct {
    u8 pad[0x9EE0];
    ScMapRec r[8];              /* 0x9EE0 */
} ScMapBuf;
typedef struct {
    u32 f0, f4, f8, fC;
    f32 f10, f14;               /* -1.0f = unset */
    u32 f18;
} ScMapEnt;                     /* 0x1C */
typedef struct {
    u8 pad000[8];
    ScMapBuf *buf[2];           /* 0x08, 0x0C */
    ScMapEnt pt[12];            /* 0x010 point slots, f0 = life (0xF0 when set; func_00182810) */
    ScMapEnt ent[8];            /* 0x160 */
    u8 pad240[0x280 - 0x240];
    u8 f280;                    /* 0x280 set to 0xF0 with a new point (func_00182810) */
    u8 pad281[0x290 - 0x281];
} ScMap;                        /* 0x290 */
extern ScMap D_0058DE30;
#define SC_MAP0 ((ScMap *)D_0058DBA0)

/* 0x4C9428 (.bss): a 64-entry request queue (func_00182270 / func_00182380 take the first
 * entry by f3, run it and shift the rest down); 0x4C9528 / 0x4C952C: the two current
 * requests (filled by func_00182130: 3 bytes + 0). Byte 0 = flags (1 = active, 2 = kind). */
typedef struct {
    u8 f0;                      /* flags */
    u8 f1;
    u8 f2;                      /* index into D_004C7954's tables */
    u8 f3;                      /* state (1 = ...) */
} ScReq;
extern ScReq D_004C9428[64];
extern u8 D_004C9528[];
extern u8 D_004C952C[];
extern u8 *D_004CA8AC[];        /* .bss pointer, byte table at +0x2C (7 units) */
extern ScPt8 D_004CA8B0[];      /* .bss point set by func_00189D90 */
extern int D_004CA8C0[];        /* .bss, = 1 in func_00185000 */
extern int D_004CA8C4[];        /* .bss, = p[0] in func_00189450 */
extern u8 D_004CA8CB[];         /* .bss flag byte (func_00182770) */
/* D_004E186E: types.h (batch 77) */
/* D_004E2FAC (int; was u32 here: only stored to a u32 field), D_004E2F80: types.h (batch 60) */
extern char D_00377220[];       /* "sc_ctrl.c", also used by the asm 0x183A20 / 0x185AC0 */

int func_002481A0(u8 *p);
void func_001F5D00(int a);
void func_001DB920(int a, int b, int c);
void func_0023BE50(void);
void func_00182270(void);
void func_00182380(void);
void func_001833B0(UnitInfo *info);
void func_00185080(void);
void func_001851C0(void);
void func_00186C50(u16 *p);
void func_00186F00(u16 *p);
void func_0018AF20(u8 *b);
void func_002484A0(u16 *m, int a, int b);
void func_0019A470(u8 *p, int a);
void func_0031E100(void);
void func_0018A5A0(u16 *p, u8 a1, int a2);
int func_00185E40(u32 id);
void func_001DC460(Rec6C *g);
void func_001DC4C0(Rec6C *g, int a);
void func_001DC520(Rec6C *g, int a);
void func_001F5DC0(Unit88 *u);
void func_001F5F00(Unit88 *u, u8 a);
void func_001F5FA0(Unit88 *u, u8 a);
void func_0018AC90(ScEnts *d, ScEnt *e);
void func_0018C560(void);
void func_0018C3F0(void);
void func_0030B1C0(void);
void func_0023C890(void);
void func_0018C220(void);
void func_0018BB10(void);
void func_0023C860(void);
void func_00186420(void);
void func_0019CCE0(void);
void func_001C3D80(void);
void func_0031EB40(void);
void func_00186E20(u16 *p);
void func_00186B80(u16 *p);
void func_00183D70(void);
void func_001C3350(int a);
void func_00183F40(void);
void func_00182BE0(int a);
int func_0017C260(void);
void func_0017C0D0(int a);
void func_00182810(ScPt8 *p);
void func_0018ADD0(ScEnts *d, u32 n);
/* func_002A8900 / 8980 / 8A20 / 8AA0: SceneTitle.h (batch 54; types.h before) */
void func_001DBA80(Rec6C *g, int a, int b);
void func_001DC640(Rec6C *g, int a);
void func_001F6240(Unit88 *u, u8 a);
void func_0018AFB0(int i);
void func_0018BDE0(int a, int *b);
void func_00346750(int a);
void func_0018C2C0(void);
void func_00186000(void);
void func_0018B1B0(void);
void func_00182500(int a);
void func_001DC0C0(Rec6C *g, int a, int b, int c);
void func_001DC040(Rec6C *g, int a);
void func_001DC1B0(Rec6C *g, f32 a);
void func_001DC3B0(Rec6C *g);
void func_001DBC10(Unit88 *u);
void func_001F5A90(Unit88 *u);
void func_001F5C10(Unit88 *u);
void func_001F6470(Unit88 *u);
void func_001F64D0(Unit88 *u);
void func_0019D730(int a, int b);
int func_00182550(int a, u32 b, int c, u8 d, int e);  /* d: u8 (masked at each use, `daddiu` constant; batch 40) */
void func_00183440(void);
void func_00183550(void);
void func_001836C0(void);
/* func_002A8790 / func_002A8CB0: SceneTitle.h (batch 60) */
int func_001F80E0(int a);
extern u8 D_004CA8C8[];         /* .bss flag bytes set by func_00187540 */
extern u8 D_004CA8C9[];
extern u8 D_004CA8CA[];
extern u8 D_004CA8CC[];
extern u8 D_004E2FB9[];
extern u8 D_004E2FBA[];
void func_0019CCF0(u8 *a);
void func_00186470(int a, int b, int *c);
void func_0023C870(u8 *a, u8 *b);
void func_0023C8A0(void);
void func_001C3DB0(void);
void func_00184B30(void);
void func_0031EB60(int a, int b);
void func_001DC140(Rec6C *g, int a, int b);
void func_001F42B0(Unit88 *u, int a, int b);
void func_0023BE00(u8 *buf, int n);
void func_0023BAE0(u8 *a, int b, int c);
void func_0018B130(int id, int a1, int a2, u8 *s);
void func_0018B020(u8 id, int c);
void func_0018B0F0(u8 id, u8 *arg);
void func_001DC5F0(Rec6C *g, int a);
void func_001DC5A0(Rec6C *g, int a);
void func_001DC2C0(Rec6C *g, int a);
void func_001DC260(Rec6C *g, int a);
void func_001DC200(Rec6C *g, int a);
void func_001F6760(Unit88 *u, int a);
void func_001F6660(Unit88 *u, int a);
void func_001F6560(Unit88 *u, int a);
Unit88 *func_001F57C0(Unit88 *u);   /* a unit standing in for u, else u */
void func_001DC370(Rec6C *g, Unit88 *t);
typedef struct {
    int v[11];
} ScIdx11;
extern int D_00363210[];        /* .data: 11 sc_ubase record indices (func_00183440) */
/* 0x4C90A0 object of tu_0023BAE0_gs (also used by 2 other asm units) */
typedef struct {
    u8 pad00[8];
    u8 f8[0x144];               /* 0x008 passed to func_0023BE00 / func_0018B130 */
    int f14C;                   /* 0x14C */
} Sc4C90A0;
extern Sc4C90A0 D_004C90A0;
extern int D_004E2F94[];        /* game state words (func_00183130) */
/* D_004E2F98, D_004E2FC8: types.h (batch 77) */
/* D_004E18C5, D_004E0BF8 (money): types.h (batch 60) */
/* func_00183090: sc_ctrl.h (batch 71; two parameters - func_00183200 passes its k on in a1) */
void func_0031E9A0(UnitInfo *info, u8 *a, int b);

/* one-instruction EE FPU min / max (as fminf_ee in SecretsScene.c) */
static inline float sc_fmin(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float sc_fmax(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
void func_001F6A10(Unit88 *u, int a, int b, int c);

/* SPR(T, ofs) (scratchpad word) comes from macros.h */

//@ func_00181EC0 0x181ec0
void func_00181EC0(void) {
    D_004E2F70[0] |= 0x4000000;
    D_004E2F80[0] = 3;
    func_001F5D00(1);
}

//@ func_00181F00 0x181f00
void func_00181F00(void) {
    D_004E2F70[0] |= 0x4000000;
    if (D_004E2F70[0] & 4) {
        if (D_004E2FA8[0] % 5 == 4) {
            D_004E2F80[0] = 8;
        } else {
            D_004E2F80[0] = 9;
        }
    } else {
        D_004E2F80[0] = 0;
        func_001F5D00(0);
    }
}

//@ func_00181F90 0x181f90
void func_00181F90(void) {
    u32 f = D_004E2F70[0];
    u16 m[4];
    if (f & 0x4000008) {
        return;
    }
    if (f & 0x10) {
        D_004E2F70[0] = f | 0xC000000;
        D_004E2F80[0] = 5;
        return;
    }
    m[0] = 0x11;
    func_002484A0(m, 9, 0);
    m[0] = 0x12;
    func_002484A0(m, 8, 0);
    D_004E2F70[0] |= 0x4000000;
    D_004E2F80[0] = 4;
}

//@ func_00182040 0x182040
int func_00182040(u8 *p) {
    if (!func_002481A0(p)) {
        return 0;
    }
    *p &= ~3;
    return 1;
}

//@ func_00182090 0x182090
void func_00182090(u8 *p) {
    Sc4C7954 *const s = &D_004C7954;
    u32 k = p[2];
    u8 *e = s->buf + *(u32 *)(s->buf + k * 4 + 0xC);
    func_0018A5A0((u16 *)(s->f14[k] + p[3] * 16), p[1], 0);
    p[3]++;
    if (p[3] >= e[5]) {
        p[0] &= ~1;
    }
}

//@ func_00182130 0x182130
static void func_00182130(u8 *d, u8 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = 0;
}

//@ func_00182150 0x182150
static void func_00182150(u8 *c, int sel) {
    func_00182130(sel ? D_004C952C : D_004C9528, c);
}

//@ func_00182190 0x182190
void func_00182190(u8 *p) {
    Sc4C7954 *const s = &D_004C7954;
    u32 k = p[2];
    u8 *e = s->buf + *(u32 *)(s->buf + k * 4 + 0xC);
    u8 *t = s->f10[k];
    if (p[3] < 7) {
        func_0019A470(t, 2);
    }
    if (!(t[1] & 3)) {
        e[0] &= ~3;
    } else {
        if (e[5] > 0) {
            func_00182130(D_004C9528, p);
        } else if (p[0] & 0x40) {
            func_0031E100();
        }
        e[0] |= 2;
    }
}

//@ func_00182270 0x182270
void func_00182270(void) {
    u32 i;
    u8 *c;
    ScReq *q;
    if (D_004C9528[0] & 0x20) {
        return;
    }
    c = D_004C952C;
    for (;;) {
        if ((c[0] & 8) != 0) {
            return;
        }
        if (c[0] & 1) {
            func_00182040(c);
            continue;
        }
        for (q = D_004C9428, i = 0; i < 0x40; i++, q++) {
            if (q->f3 == 1) {
                break;
            }
        }
        if (i >= 0x40) {
            return;
        }
        if (!(q->f0 & 1)) {
            return;
        }
        func_00182150((u8 *)q, 1);
        for (; i < 0x3F; i++, q++) {
            func_00118E30(q, q + 1, 4);
        }
        q->f0 = 0;
        q->f3 = 0;
    }
}

//@ func_00182380 0x182380
void func_00182380(void) {
    u32 i;
    u8 *const c = D_004C9528;
    ScReq *q;
    for (;;) {
        u32 f = D_004E2F70[0];
        if ((f & 0x8000000) != 0) {
            return;
        }
        if (c[0] & 0x38) {
            return;
        }
        if (c[0] & 1) {
            if (c[0] & 2) {
                if (!func_00182040(c)) {
                    return;
                }
            } else {
                func_00182090(c);
            }
            continue;
        }
        if (c[0] & 0x40) {
            if (!(f & 8)) {
                func_0031E100();
            }
            return;
        }
        for (i = 0, q = D_004C9428; i < 0x40; i++, q++) {
            if (q->f3 != 1) {
                break;
            }
        }
        if (i >= 0x40) {
            return;
        }
        if (!(q->f0 & 1)) {
            return;
        }
        if (q->f0 & 2) {
            func_00182150((u8 *)q, 0);
        } else {
            func_00182190((u8 *)q);
        }
        for (; i < 0x3F; i++, q++) {
            func_00118E30(q, q + 1, 4);
        }
        q->f0 = 0;
        q->f3 = 0;
    }
}

//@ func_00182500 0x182500
void func_00182500(int a) {
    if (a && (D_004E2F80[0] == 1 || D_004E2F80[0] == 2)) {
        return;
    }
    func_0023BE50();
    func_00182380();
    func_00182270();
}

//@ func_00182550 0x182550
int func_00182550(int a, u32 b, int c, u8 d, int e) {
    u32 i;
    u32 j;
    ScReq *q;
    ScReq *p;
    u8 m;
    if (d == 7) {
        m = 2;
    } else {
        m = d;
        if (e) {
            d = 6;
        }
    }
    for (q = D_004C9428, i = 0; i < 0x40; i++, q++) {
        if (!(q->f0 & 1)) {
            break;
        }
        if (m > q->f3) {   /* `slt at` (q->f3 < m gives `slt v0`) */
            break;
        }
    }
    if (i >= 0x40) {
        return 0;
    }
    for (p = &D_004C9428[0x3F], j = 0x3F; i < j; j--, p--) {   /* p first: j = 0x3F in the delay slot */
        func_00118E30(p, p - 1, 4);
    }
    q->f0 = 0;
    if (a) {
        q->f0 |= 3;
    } else {
        q->f0 |= 5;
    }
    if (d == 7) {
        func_00181F00();
        q->f0 |= 0x40;
    } else if (d == 8) {
        func_00181EC0();
        q->f0 |= 0x40;
    }
    q->f1 = c;
    q->f2 = b;
    q->f3 = d;
    return 1;
}

//@ func_001826E0 0x1826e0
void func_001826E0(void) {
    D_004C952C[0] = 0;
}

//@ func_001826F0 0x1826f0
void func_001826F0(void) {
    D_004C9528[0] = 0;
}

//@ func_00182700 0x182700
void func_00182700(void) {
    u32 i;
    for (i = 0; i < 0x40; i++) {
        D_004C9428[i].f0 = 0;
        D_004C9428[i].f3 = 0;
    }
}

//@ func_00182770 0x182770
void func_00182770(int a) {
    int v;
    if (D_004E2F70[0] & 0x4000000) {
        return;
    }
    if (a) {
        v = 0x16;
        D_004CA8CB[0] = 1;
    } else {
        if (func_0017C250() != 0x16) {
            return;
        }
        if (func_0017C260() != 0x28) {
            return;
        }
        v = D_004CA8C4[0];
    }
    if (v < 0x28) {
        func_0017C0D0(v);
    } else {
        func_0017C150();
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182810);

//@ func_001829C0 0x1829c0
f32 func_001829C0(void) {
    f32 v;
    /* cast base: `lbu 0x28(v0)` (D_004DEAB0.chara[k].f28 folds 0x28 into %lo) */
    if (D_004E2DC0[0] == 3 && (D_004E2F70[0] & 2)) {
        v = ((GameState *)&D_004DEAB0)->chara[D_004E2E38[0]].f28;
    } else {
        v = ((GameState *)&D_004DEAB0)->chara[D_004E2DF0[0]].f28;
        if (D_004E2F70[0] & 2) {
            v += ((GameState *)&D_004DEAB0)->chara[D_004E2E38[0]].f28;
            v *= 0.5f;      /* `mul.s v, 0.5`: (v + x) * 0.5f puts the constant first */
        }
    }
    return 0.9f + v / 165.0f;
}

//@ func_00182B50 0x182b50
int func_00182B50(int x) {
    if (D_004E2F70[0] & 2) {
        x <<= 1;
    }
    return x;
}

/* D_004E2F84 (.bss word, also read by asm in tu_001BF8E0 / tu_001F2180 / ScenePreBattle); the
 * two arrays are words / bytes of the game-state block past the end of GameState (types.h stops
 * at 0x43D0): a local view */
extern int D_004E2F84[];
typedef struct { u8 pad0[0x44D8]; int f44D8[3]; u8 pad44E4[0x4508 - 0x44E4]; u8 f4508[3]; } GsX;
/* the in-loop select needs its constant arm first (`i < n ? w[i] : 0` gives `sltu at; beqz`) */
//@ func_00182B70 0x182b70
int func_00182B70(void) {
    int s = 0;
    u32 i;
    for (i = 0; i < 3; i++) {
        if (!((GsX *)&D_004DEAB0)->f4508[i]) {
            s += i >= D_004E2F84[0] ? 0 : ((GsX *)&D_004DEAB0)->f44D8[i];
        }
    }
    return s;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182BE0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183090);

//@ func_00183130 0x183130
void func_00183130(int m) {
    int v;
    if (m == 2) {
        v = D_004E2FA8[0] / 3;
        v = v > 19 ? 19 : v;
    } else if (m == 3) {
        v = 4;
    } else {
        v = 0.78f * (D_004E2F94[0] + D_004E18C5[0] * 6);
        v = v > 19 ? 19 : v;
    }
    D_004E2F98[0] = v;
}

//@ func_00183200 0x183200
void func_00183200(int m, int k) {
    int v;
    if (m == 0) {
        v = func_00183090(D_004E2DC4[0], k);
    } else if (m == 1) {
        int s = D_004E2DC0[0];
        if (s == 2) {
            k = 0x54;
        } else if (s == 3) {
            k = 0x55;
        }
        {
            Info64 *r = &D_004C7844[0][k];  /* `D_004C7844[0][k].f06` swaps a0/a1/v1 (6 bad) */
            v = r->f06;
        }
    } else if (m == 2) {
        v = D_004E2FA8[0] / 9;
        v = v > 7 ? 7 : v;
    } else {
        v = 0;
    }
    D_004E2F94[0] = v;
}

//@ func_001832F0 0x1832f0
void func_001832F0(void) {
    u32 f = D_004E2F70[0];
    if (f & 0x4000000) {
        if (f & 8) {
            func_00346750(0);
        }
        func_00182500(1);
    } else if (f & 0x10000000) {
        func_0018C2C0();
    } else {
        func_00186000();
        if (D_004E2F70[0] & 8) {
            func_00346750(0);
        }
        func_00182500(0);
        func_0018C2C0();
        func_00182BE0(0);
    }
    func_0018B1B0();
}

//@ func_001833B0 0x1833b0
void func_001833B0(UnitInfo *info) {
    UBaseRec *r = &D_004C7850[0][info->f20];
    func_002A8900(info->f06);
    func_002A8900(r->f06);
    func_002A8980(info->f07, 0);
    func_002A8980(r->f07, 0);
    func_002A8A20(info->f09);
    func_002A8A20(r->f09);
}

//@ func_00183440 0x183440
void func_00183440(void) {
    ScIdx11 t = *(ScIdx11 *)D_00363210;
    u32 i;
    for (i = 0x28; i < 0x1A4; i++) {
        func_001833B0((UnitInfo *)&D_004C7850[0][i]);
    }
    for (i = 0; i < 11; i++) {
        func_001833B0((UnitInfo *)&D_004C7850[0][t.v[i]]);
    }
}

typedef struct {
    int v[10];
} ScIdx10;
extern int D_00363240[];        /* .data: 10 sc_ubase record indices (func_00183550) */

//@ func_00183550 0x183550
void func_00183550(void) {
    ScIdx10 t = *(ScIdx10 *)D_00363240;
    int k;
    u32 i;
    for (k = 0; k < 5; k++) {
        u8 *b = D_004C7840.f14[k];
        u8 *h = b + *(int *)(b + 4);
        u32 n = *(u32 *)h - 4;
        u8 *e = h + 0x10;
        for (i = 0; i < n; i++, e += 0x20) {
            func_001833B0((UnitInfo *)&D_004C7850[0][*(u16 *)e]);
        }
    }
    for (i = 0; i < 10; i++) {
        func_001833B0((UnitInfo *)&D_004C7850[0][t.v[i]]);
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001836C0);

//@ func_00183890 0x183890
void func_00183890(void) {
    u32 i;
    Unit88 *u;
    for (i = 4, u = &D_004E5BE0.unit[4]; i < 0x184; i++, u++) {
        if (u->flags & 1) {
            func_001833B0(u->info);
        }
    }
}

//@ func_001838F0 0x1838f0
void func_001838F0(int m) {
    if (m == 3) {
        func_00183440();
        return;
    }
    func_002A8790();
    {
        UnitInfo *inf = D_004E5BE0.unit[0].info;
        func_002A8900(inf->f06);
        func_002A8980(inf->f07, D_004E5BE0.unit[0].flags & 0x30);
    }
    if (D_004E2F70[0] & 2) {
        Unit88 *u = &D_004E5BE0.unit[1];
        UnitInfo *inf = u->info;
        func_002A8900(inf->f06);
        func_002A8980(inf->f07, u->flags & 0x30);
    }
    if (m == 2) {
        func_00183550();
    } else {
        func_00183890();
        func_001836C0();
    }
    {
        u32 n = D_004CA8AC[0][7];
        u32 i;
        for (i = 0; i < n; i++) {
            func_002A8AA0(func_001F80E0(((u8 *)&D_004DEAB0)[0x450E + i]));
        }
    }
    func_002A8CB0(D_004E2F70[0] & 2);
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183A20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183D70);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183F40);

//@ func_00184750 0x184750
void func_00184750(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_004DEAB0.pl[i].active = 1;
        if (i == 1 && !(D_004E2F70[0] & 2)) {
            D_004DEAB0.pl[i].active = 0;
        } else {
            int k = i + 0x24E;
            UBaseRec *r = &D_004C7850[0][k];
            int j = func_0019A520(D_004DEAB0.pl[i].chara);
            func_00118E30(r, &D_004C7850[0][j], 0x2C);
            D_004DEAB0.pl[i].f40 = r->f06;
            D_004DEAB0.pl[i].f14 = k;
            func_0019DA50(i, 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184840);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184B30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184CF0);

//@ func_00184EA0 0x184ea0
void func_00184EA0(void) {
    func_0018C560();
    func_0018C3F0();
    func_0030B1C0();
    func_0023C890();
    func_0018C220();
    func_0018BB10();
    func_0023C860();
    func_00186420();
    func_0019CCE0();
    func_001C3D80();
    func_0031EB40();
}

//@ func_00184F10 0x184f10
void func_00184F10(void) {
    if (D_004E2DC0[0] == 2) {
        int m = D_004E2F80[0];
        if (m == 7 || m == 4 || m == 1 || m == 3 || D_004E2FA8[0] % 5 == 4) {
            u32 i;
            for (i = 0; i < 5; i++) {
                if (((ScBlk *)&D_004C7840)->f14[i]) {
                    func_00102E90(((ScBlk *)&D_004C7840)->f14[i]);
                    ((ScBlk *)&D_004C7840)->f14[i] = 0;
                }
            }
        }
    } else if (D_004C7854[0]) {
        func_00102E90((void *)D_004C7854[0]);
        D_004C7854[0] = 0;
    }
}

//@ func_00185000 0x185000
void func_00185000(void) {
    if (D_004E2F7C[0] == 1) {
        func_00183D70();
        func_001C3350(0);
    } else {
        func_00182700();
        func_001826F0();
        func_001826E0();
        func_00183F40();
        D_004CA8C0[0] = 1;
        func_00182BE0(0);
    }
}

//@ func_00185080 0x185080
void func_00185080(void) {
    int st = stg_cur();
    u8 *b = (u8 *)D_004C7854[0];
    func_0019CCF0(b + *(int *)(b + 4));
    func_00186470(0, 0, D_004C7854);
    func_0023C870(b + *(int *)(b + 0xC), b + *(int *)(b + 0x10));
    {
        int k = st;
        int s = D_004E2DC0[0];
        if (s == 2) {
            k = 0x54;
        } else if (s == 3) {
            k = 0x55;
        }
        D_004CA8AC[0] = (u8 *)&D_004C7844[0][k];
    }
    func_0023C8A0();
    func_001C3DB0();
    func_00184B30();
    func_001C3350(1);
    {
        int m = D_004E2DC0[0];
        func_001838F0(m);
        func_0031EB60(m, st);
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001851C0);

//@ func_00185A80 0x185a80
void func_00185A80(void) {
    if (D_004E2F7C[0] == 1) {
        func_00185080();
    } else {
        func_001851C0();
    }
}

void func_00183A20(int k, u8 *p);

//@ func_00185AC0 0x185ac0
void func_00185AC0(void) {
    int m = D_004E2DC0[0];
    if (m == 2) {
        if (D_004E2FA8[0] % 5 == 0) {
            u32 i;
            for (i = 0; i < 5; i++) {
                u8 *b = func_001026A0(1, D_004DEAB0.f4318[i] + 0x750, 0, 1, 0, 0, D_00377220, 0x6FF);
                D_004C7840.f14[i] = b;
                func_00183A20(i, b + *(int *)(b + 4));
            }
        }
    } else if (m == 3) {
        D_004C7854[0] = (int)func_001026A0(1, 0x890, 0, 0, 0, 0, D_00377220, 0x706);
        func_001838F0(m);
    } else {
        /* stg_cur() tests D_004E2DC0 == 2 again (CSE'd into m: `bne s0, v1`) */
        D_004C7854[0] = (int)func_001026A0(1, stg_cur() + 0x6FC, 0, 1, 0, 0, D_00377220, 0x70C);
    }
}

//@ func_00185C50 0x185c50
void func_00185C50(void) {
    func_00102E90(D_004C7840.buf);
}

//@ func_00185C70 0x185c70
void func_00185C70(void) {
    u32 *h = func_001026A0(1, 0x28, 0, 1, 0, 0, D_00377220, 0x71D);
    D_004C7840.buf = h;
    D_004C7848[0] = h[0];
    D_004C7844[0] = (Info64 *)(h + 1);
}

//@ func_00185CD0 0x185cd0
void func_00185CD0(void) {
    func_002486C0();
    func_0019A710();
    func_00185C50();
}

//@ func_00185D00 0x185d00
void func_00185D00(void) {
    func_00185C70();
    func_0019A730();
    func_002486E0();
    D_004C7854[0] = 0;
    D_004C7858[0] = 0;
    D_004C785C[0] = 0;
    D_004C7860[0] = 0;
    D_004C7864[0] = 0;
}

/* unit usable: active and none of 0xC40002 (func_00185D60, func_00189CE0) */
static inline int sc_unit_ok(Unit88 *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

//@ func_00185D60 0x185d60
u32 func_00185D60(u32 id, int a) {
    Unit88 *u;
    id = func_00185E40(id);
    if (func_00185E20(id)) {
        return 0x184;
    }
    u = &D_004E5BE0.unit[id];
    if (!sc_unit_ok(u)) {
        return 0x184;
    }
    if (a && (u->flags & 0x30)) {
        return 0x184;
    }
    return id;
}

//@ func_00185E20 0x185e20
int func_00185E20(int x) {
    return x == *D_004C794C.p;
}

//@ func_00185E40 0x185e40
int func_00185E40(u32 id) {
    Sc4C794C *const s = &D_004C794C;
    u32 n = *s->p;
    if (id < n - 4) {
        u16 r = *(u16 *)(s->f4 + id * 0x20 + 0x14);
        u8 z = r != 0x184;
        if (z) {
            id = r;
        }
    } else if (id == n - 4) {
        id = 0;
    } else if (id == n - 3) {
        id = 1;
    } else if (id == n - 2) {
        id = 2;
    } else if (id == n - 1) {
        id = 3;
    }
    return id;
}

//@ func_00185EE0 0x185ee0
void func_00185EE0(u8 *e, u8 *p, u16 *c, int x) {
    u32 i;
    e[0] |= 2;
    {
        u32 n = e[5];
        u8 a = p[1];
        for (i = 0; i < n; i++, c += 8) {
            func_0018A5A0(c, a, x);
        }
    }
}

//@ func_00185F60 0x185f60
int func_00185F60(u8 *e, u8 *t, int c) {
    if (e[4] > 0) {
        if (c) {
            func_0019A470(t, 1);
            if (!(t[1] & 3)) {
                return 0;
            }
        }
        func_0019A470(t, 0);
        if (!(t[1] & 3)) {
            return 0;
        }
    }
    e[0] |= 1;
    return 1;
}

//@ func_00186000 0x186000
void func_00186000(void) {
    Sc4C7954 *const s = &D_004C7954;
    u32 n = s->f4;
    u32 i;
    for (i = 0; i < n; i++) {
        u8 *e = s->buf + *(u32 *)(s->buf + i * 4 + 0xC);
        if (!(e[0] & 3)) {
            u8 z = e[2] != 0;
            if (!z) {
                u8 *t = s->f10[i];
                if (func_00185F60(e, t, 1)) {
                    u8 z3 = e[3] != 0;
                    if (z3) {
                        func_00185EE0(e, t, (u16 *)s->f14[i], 0);
                    } else if (!func_00182550(0, i, t[1], e[1], 0)) {
                        e[0] &= 0xFC;
                    }
                }
            }
        }
    }
}

//@ func_00186130 0x186130
void func_00186130(void) {
    Sc4C7954 *const s = &D_004C7954;
    u32 n = s->f4;
    u32 i;
    if (n == 0) {
        func_002BA080(0, 2);
        return;
    }
    for (i = 0; i < n; i++) {
        u8 *e = s->buf + *(u32 *)(s->buf + i * 4 + 0xC);
        u8 z = e[2] != 0;
        if (z) {
            u8 *t = s->f10[i];
            if (func_00185F60(e, t, 0)) {
                func_00185EE0(e, t, (u16 *)s->f14[i], 1);
            }
        }
    }
}

//@ func_00186220 0x186220
u8 *func_00186220(u8 *src) {
    Sc4C7954 *const s = &D_004C7954;
    u32 n = s->f4;
    u32 i;
    for (i = 0; i < n; i++) {
        u32 j;
        u32 m;
        u8 *e = s->buf + *(u32 *)(s->buf + i * 4 + 0xC);
        Sc12 *d = (Sc12 *)s->f10[i];
        m = e[4];
        e[0] = *src++;
        for (j = 0; j < m; j++, d++) {
            d->f1 = *src++;
        }
    }
    return src;
}

//@ func_00186320 0x186320
u8 *func_00186320(u8 *dst) {
    Sc4C7954 *const s = &D_004C7954;
    u32 n = s->f4;
    u32 i;
    for (i = 0; i < n; i++) {
        u32 j;
        u32 m;
        u8 *e = s->buf + *(u32 *)(s->buf + i * 4 + 0xC);
        Sc12 *d = (Sc12 *)s->f10[i];
        m = e[4];
        *dst++ = e[0];
        for (j = 0; j < m; j++, d++) {
            *dst++ = d->f1;
        }
    }
    return dst;
}

//@ func_00186420 0x186420
void func_00186420(void) {
    Sc4C7954 *const s = &D_004C7954;
    if (s->f10) {
        func_00102E90(s->f10);
    }
    if (s->f14) {
        func_00102E90(s->f14);
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186470);

#pragma push
#pragma opt_rebuildconditionals off
//@ func_00186880 0x186880
int func_00186880(u8 x) {
    if (x & 1) {
        return 0;
    } else {
        return 1;
    }
}
#pragma pop

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001868B0);

//@ func_00186B80 0x186b80
void func_00186B80(u16 *p) {
    int i = func_00185E40(p[1]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        u32 g;
        if (u->flags & 0x30) {
            return;
        }
        if (u->flags & 0x840002) {
            return;
        }
        g = u->f10;
        if (p[0] == 0 && g < 0x70) {
            func_001DC040(&D_004E5BE0.grp[g], 1);
        } else {
            func_001F64D0(u);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186C50);

//@ func_00186E20 0x186e20
void func_00186E20(u16 *p) {
    int i = func_00185E40(p[1]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        u32 g;
        if (u->flags & 0x30) {
            return;
        }
        if (u->flags & 0x840002) {
            return;
        }
        g = u->f10;
        if (p[0] == 0 && g < 0x70) {
            func_001DC3B0(&D_004E5BE0.grp[g]);
        } else {
            func_001DBC10(u);
            func_001F5C10(u);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186F00);

//@ func_001870F0 0x1870f0
void func_001870F0(u16 *p) {
    int i = func_00185E40(p[1]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->flags & 0x30) {
            return;
        }
        if (u->flags & 0x840002) {
            return;
        }
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC460(&D_004E5BE0.grp[u->f10]);
        } else {
            func_001F5DC0(u);
        }
    }
}

/* the s16 min the original inlined; MAX (macros.h) evaluates it twice */
static inline s16 sc_lt16(s16 a, s16 b) {
    return a < b ? a : b;
}

//@ func_001871C0 0x1871c0
void func_001871C0(u16 *p) {
    int i = func_00185E40(p[0]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->flags & 6) {
            return;
        }
        if (u->flags & 0x30) {
            return;
        }
        u->f74 = 0;
        u->f52 = MAX(sc_lt16(u->f50, u->f4E), 0);
    }
}

//@ func_00187290 0x187290
void func_00187290(u16 *p) {
    int n = p[0];
    if (p[1]) {
        D_004E186E[n >> 3] |= (u8)(1 << (n % 8));
    } else {
        D_004E186E[n >> 3] &= (u8)~(u8)(1 << (n % 8));
    }
}

//@ func_00187330 0x187330
void func_00187330(u16 *p) {
    int i = func_00185E40(p[1]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->flags & 0x30) {
            return;
        }
        if (p[0] == 0 && u->f10 < 0x70) {
            Rec6C *g = &D_004E5BE0.grp[u->f10];
            switch (p[2]) {
            case 0:
                func_001DC2C0(g, (s16)p[3]);
                break;
            case 1:
                func_001DC260(g, (s16)p[3]);
                break;
            case 2:
                func_001DC200(g, (s16)p[3]);
                break;
            }
            return;
        }
        switch (p[2]) {
        case 0:
            func_001F6760(u, (s16)p[3]);
            break;
        case 1:
            func_001F6660(u, (s16)p[3]);
            break;
        case 2:
            func_001F6560(u, (s16)p[3]);
            break;
        }
    }
}

//@ func_00187490 0x187490
void func_00187490(u16 *p, u8 x) {
    int buf[6];
    u32 i;
    int k;
    u16 *q;
    int *d;
    for (i = 0, d = buf, q = p + 1; i < 6; i++, d++, q++) {
        k = func_00185E40(*q);
        if (func_00185E20(k)) {
            *d = func_00186880(x);
        } else {
            *d = k;
        }
    }
    func_0018BDE0(p[0], buf);
}

//@ func_00187540 0x187540
void func_00187540(u16 *p) {
    int f = p[1] == 1;
    switch (p[0]) {
    case 0:
        D_004CA8C8[0] = f != 0;
        break;
    case 1:
        if (!(D_004E2F70[0] & 0x10)) {
            D_0058DE23.b2 = !f ? 0 : 1;
            D_0058E0B3.b2 = !f ? 0 : 1;
        }
        break;
    case 2:
        D_004E2FB9[0] = f != 0;
        break;
    case 3:
        D_004E2FBA[0] = f != 0;
        break;
    case 4:
        D_004CA8CC[0] = f != 0;
        break;
    case 5:
        D_004CA8C9[0] = f != 0;
        break;
    case 6:
        D_004E2FC1[0] = f != 0;
        break;
    case 7:
        D_004E2FC2[0] = f != 0;
        break;
    case 8:
        D_004E2FC3[0] = f != 0;
        break;
    case 9:
        D_004CA8CA[0] = f != 0;
        break;
    }
}

//@ func_00187670 0x187670
void func_00187670(u16 *p) {
    switch (p[2]) {
    case 0:
        func_001870F0(p);
        break;
    case 1:
        func_00186E20(p);
        break;
    case 2:
        func_00186B80(p);
        break;
    default:
        return;
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001876E0);

//@ func_00187A60 0x187a60
void func_00187A60(u16 *p) {
    int i = func_00185E40(p[1]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->flags & 0x30) {
            return;
        }
        if (u->flags & 2) {
            func_001F5A90(u);
        } else if (p[0] == 0) {
            func_001DC040(&D_004E5BE0.grp[u->f10], 0);
        } else {
            func_001F6470(u);
        }
    }
}

//@ func_00187B30 0x187b30
void func_00187B30(u16 *p, u8 x) {
    int i;
    Unit88 *u;
    if (D_004E18F0.b2 && p[2] != 1) {
        return;
    }
    i = func_00185E40(p[1]);
    if (func_00185E20(i)) {
        i = func_00186880(x);
        u = &D_004E5BE0.unit[i];
    } else {
        u = &D_004E5BE0.unit[i];
        if (!(u->flags & 1)) {
            return;
        }
    }
    {
        UnitInfo *inf = u->info;
        func_0031E9A0(inf, (u->flags & 0x20000) ? (u8 *)u + 0x30 : (u8 *)u + 0x28, p[0] + 1);
    }
    D_004C9528[0] |= 0x10;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187C30);

//@ func_00187E20 0x187e20
void func_00187E20(u16 *p) {
    u8 buf[0x100];
    Sc4C90A0 *const s = &D_004C90A0;
    u8 *q = s->f8;
    int k;
    if (p[5] == 1) {
        u8 z = D_004CA8AC[0][5] != 0;
        if (z && (D_004E2DF0[0] == 0xD || D_004E2E38[0] == 0xD)) {
            p[3]++;
        }
    }
    if (p[1] == 3) {
        func_0023BE00(buf, p[3]);
        func_0018B0F0(p[0], buf);
        return;
    }
    func_0023BE00(q, p[3]);
    s->f14C = 2;
    if (p[1] == 0) {
        func_0018B130((u8)p[0], (u8)p[2], (u8)p[4], q);
        k = 5;
    } else {
        func_0018B020(p[0], p[1] == 1);
        k = p[1] == 1 ? 6 : 2;
    }
    func_0023BAE0(D_004C9528, k, 2);
}

/* the word view of D_004C90A0's message block (Sc4C90A0.f8 holds these words) */
typedef struct { u8 pad[0x110]; int f110, f114, f118, f11C, f120, f124; u8 pad128[0x24]; int f14C; } ScMsgW;
void func_0023BDB0(u8 *buf, int n);
static inline int sc_live(u32 fl) {
    return (fl & 1) && !(fl & 0xC40002);
}

/* batch 97: message for unit-base record p[0] (15 instead of 0x25 when a player is 0xD); returns
   early when the unit of that record is active but not live. Matched by: the cast view
   ((UBaseRec *)D_004C7850[0])[k] at the tail (the plain index loads the table pointer before the
   index math), the loop pointer initialised before the counter (`u = ..., j = 0`: the order of
   the two inits decides where `daddu t2, zero, zero` goes), s set after the loop (a `const s`
   at the top is set in the prologue), and the 1 of f14C reused for f118 (`one = 1; ... if
   (p[2] == 0) one = 0;` - the original's `bnez; daddu a0, zero, zero`) */
//@ func_00187F60 0x187f60
void func_00187F60(u16 *p) {
    ScMsgW *s;
    u32 k = p[0];
    u32 j;
    Unit88 *u;
    int one;
    if (k == 0x25 && p[2] == 0) {
        if (D_004E2DF0[0] == 0xD || ((D_004E2F70[0] & 2) && D_004E2E38[0] == 0xD)) {
            k = 15;
        }
    }
    if (k < 0x1A4 && p[5] == 0) {
        for (u = D_004E5BE0.unit, j = 0; j < 0x184; j++, u++) {
            if ((u->flags & 1) && k == (UBaseRec *)u->info - D_004C7850[0]) {
                if (sc_live(u->flags)) {
                    break;
                }
                return;
            }
        }
    }
    s = (ScMsgW *)&D_004C90A0;
    func_0023BDB0((u8 *)s + 8, p[1]);
    s->f114 = k;
    one = 1;
    s->f14C = one;
    s->f11C = ((UBaseRec *)D_004C7850[0])[k].f06;
    s->f120 = p[3];
    s->f124 = p[4] == 1;
    if (p[2] == 0) {
        one = 0;
    }
    s->f118 = one;
    func_0023BAE0(D_004C9528, s->f110, 1);
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188120);

//@ func_00188340 0x188340
void func_00188340(u16 *p) {
    if (!(D_004E2F70[0] & 0x10)) {
        int v = func_00182B50(((ScBlk *)&D_004C7840)->f1BA8[p[0]]);
        if (D_004E2F70[0] & 4) {
            u64 s = (u64)v + D_004E2FC8[0];
            if (s > 9999999) {
                s = 9999999;
            }
            D_004E2FC8[0] = s;
        } else {
            u64 s = D_004E0BF8[0] + (u64)(u32)v;
            if (s > 9999999) {
                s = 9999999;
            }
            D_004E0BF8[0] = s;
        }
    }
}

//@ func_00188420 0x188420
void func_00188420(u16 *p) {
    ScPt v;
    u8 out[0x18];
    v.x = 100.0f * (u32)p[0];
    v.y = 100.0f * (u32)p[1];
    func_001914B0(out, &v);
    func_00255E90(p[2], (QVec *)out);
}

//@ func_001884E0 0x1884e0
void func_001884E0(u16 *p) {
    u32 i = func_00185D60(p[0], 1);
    if (i < 0x184 && p[1] < 4) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->f7C == 0) {
            u32 n = D_004E5BE0.n;
            if (n != 0) {
                u32 k;
                for (k = 0; k < n; k++) {
                    if (u == D_004E5BE0.list[k]) {
                        break;
                    }
                }
                for (; k < D_004E5BE0.n - 1; k++) {
                    D_004E5BE0.list[k] = D_004E5BE0.list[k + 1];
                }
                D_004E5BE0.n--;
            }
            u->flags &= ~0x200;
            u->f7E = 0;
        }
        if (p[1] == 0) {
            u->flags |= 0x200;
            D_004E5BE0.list[D_004E5BE0.n] = u;
            D_004E5BE0.n++;
            u->f7E = 3;
        }
        u->f7C = p[1];
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188660);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188A20);

//@ func_00188E60 0x188e60
void func_00188E60(u16 *p) {
    switch (p[5]) {
    case 0:
        func_00186F00(p);
        break;
    case 1:
        func_00186C50(p);
        break;
    case 2:
        break;
    default:
        return;
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188EC0);

//@ func_001892F0 0x1892f0
void func_001892F0(u16 *p) {
    int a = ((ScBlk *)&D_004C7840)->f1BA8[p[0]];
    int b = ((ScBlk *)&D_004C7840)->f1BA8[p[1]];
    int r;
    switch (p[2]) {
    case 0:
        r = a + b;
        break;
    case 1:
        r = a * b;
        break;
    default:
        return;
    }
    ((ScBlk *)&D_004C7840)->f1BA8[p[3]] = r;
}

/* the game's LCG on the scratchpad seed (0x7000015C), upper 16 bits */
static inline u32 sc_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

//@ func_00189370 0x189370
void func_00189370(u16 *p) {
    int a = (s16)p[1];
    int b = (s16)p[2];
    u32 n;
    u32 r;
    if (b <= a) {
        n = a - b + 1;
    } else {
        n = b - a + 1;
        b = a;
    }
    if (n) {
        r = sc_rand() % n;
    } else {
        r = 0;
    }
    ((ScBlk *)&D_004C7840)->f1BA8[p[0]] = b + r;
}

//@ func_00189410 0x189410
void func_00189410(u16 *p) {
    ((ScBlk *)&D_004C7840)->f1BA8[p[0]] = ((GameState *)&D_004DEAB0)->pl[p[1]].f04;
}

//@ func_00189450 0x189450
void func_00189450(u16 *p) {
    if (D_004E2F70[0] & 0x4000000) {
        return;
    }
    if (func_0017C250() != 0x16 && func_0017C260() != 0x16) {
        func_0017C0C0();
        func_0017C0D0(p[0]);
    }
    D_004CA8C4[0] = p[0];
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001894D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189590);

//@ func_00189740 0x189740
void func_00189740(u16 *p) {
    u32 i = func_00185D60(p[1], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC1B0(&D_004E5BE0.grp[u->f10], (s16)p[2]);
        } else {
            u->f24 = sc_fmax(sc_fmin((s16)p[2], 20.0f), 1.0f);
        }
    }
}

//@ func_00189810 0x189810
void func_00189810(u16 *p) {
    u32 i = func_00185D60(p[1], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        int a = p[3] == 1;
        int b = p[4] == 1;
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC0C0(&D_004E5BE0.grp[u->f10], (s16)p[2], a, b);
        } else {
            func_001F6A10(u, (s16)p[2], a, b);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001898D0);

//@ func_001899E0 0x1899e0
void func_001899E0(u16 *p) {
    int i = func_00185E40(p[0]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (!(u->flags & 1)) {
            return;
        }
        if (u->flags & 0x30) {
            return;
        }
        if (u->f10 < 0x70) {
            func_001DC4C0(&D_004E5BE0.grp[u->f10], (u8)p[1]);
        } else {
            func_001F5F00(u, p[1]);
        }
    }
}

//@ func_00189AA0 0x189aa0
void func_00189AA0(u16 *p) {
    int i = func_00185E40(p[0]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (!(u->flags & 1)) {
            return;
        }
        if (u->flags & 0x30) {
            return;
        }
        if (u->f10 < 0x70) {
            func_001DC520(&D_004E5BE0.grp[u->f10], (u8)p[1]);
        } else {
            func_001F5FA0(u, p[1]);
        }
    }
}

//@ func_00189B60 0x189b60
void func_00189B60(u16 *p) {
    Sc4C7954 *const s = &D_004C7954;
    u8 *q = s->buf + *(u32 *)(s->buf + (p[0] + s->f8) * 4 + 0xC);
    *q &= ~3;
}

//@ func_00189BA0 0x189ba0
void func_00189BA0(u16 *p) {
    u32 i = func_00185D60(p[2], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (p[0] == 0 && u->f10 < 0x70) {
            Rec6C *g = &D_004E5BE0.grp[u->f10];
            if (p[1] == 0) {
                func_001DC5F0(g, (s16)p[3]);
            } else {
                func_001DC5A0(g, (s16)p[3]);
            }
            return;
        }
        if (p[1] == 0) {
            u->f58 = 0.01f * (s16)p[3];
        } else {
            u->f5C = 0.01f * (s16)p[3];
        }
    }
}

//@ func_00189CB0 0x189cb0
void func_00189CB0(u16 *p) {
    u8 b[2];
    b[0] = p[0];
    b[1] = p[1];
    func_0018AF20(b);
}

//@ func_00189CE0 0x189ce0
void func_00189CE0(u16 *p, u8 x) {
    int i = func_00185E40(p[0]);
    if (func_00185E20(i)) {
        i = func_00186880(x);
    } else {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (!sc_unit_ok(u)) {
            return;
        }
    }
    func_0018AFB0(i);
}

//@ func_00189D90 0x189d90
void func_00189D90(u16 *p) {
    ScPt8 pt;
    int a = (u8)p[0];
    int b = (u8)p[1];
    pt.x = 1000.0f * a + 500.0f;
    pt.y = 1000.0f * b + 500.0f;
    func_00182810(&pt);
    *(u64 *)D_004CA8B0 = *(u64 *)&pt;
}

//@ func_00189E10 0x189e10
void func_00189E10(u16 *p, u8 x) {
    ScPt8 pt;
    Unit88 *u;
    int i = func_00185E40(p[0]);
    if (func_00185E20(i)) {
        u = &D_004E5BE0.unit[func_00186880(x)];
    } else {
        u = &D_004E5BE0.unit[i];
        if (p[1] == 1) {
            if (!(u->flags & 1)) {
                return;
            }
            if ((u->flags & 0xC40002) && !(u->flags & 2)) {
                return;
            }
        } else if (!sc_unit_ok(u)) {
            return;
        }
    }
    if (u->f84 & 0x8000) {
        pt.x = -1.0f;
        pt.y = -1.0f;
    } else {
        *(u64 *)&pt = *(u64 *)((u->flags & 0x20000) ? u->f30 : u->f28);
        func_00182810(&pt);
    }
    *(u64 *)D_004CA8B0 = *(u64 *)&pt;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189F80);

//@ func_0018A120 0x18a120
void func_0018A120(u16 *p, u8 x) {
    u32 i = func_00185D60(p[1], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        Unit88 *t;
        int j = func_00185E40(p[2]);
        if (func_00185E20(j)) {
            t = &D_004E5BE0.unit[func_00186880(x)];
        } else {
            /* w tested, t = its copy (a1): the call argument stays in a0 */
            Unit88 *w = &D_004E5BE0.unit[j];
            t = w;
            if (!sc_unit_ok(w)) {
                return;
            }
            if (w->flags & 0x30) {
                t = func_001F57C0(w);
            }
        }
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC370(&D_004E5BE0.grp[u->f10], t);
            return;
        }
        u->f1C = t;
        u->f84 |= 0x10;
    }
}

//@ func_0018A2A0 0x18a2a0
void func_0018A2A0(u16 *p) {
    u32 i = func_00185D60(p[1], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC640(&D_004E5BE0.grp[u->f10], (u8)p[2]);
        } else {
            func_001F6240(u, p[2]);
        }
    }
}

//@ func_0018A340 0x18a340
void func_0018A340(u16 *p) {
    u32 i = func_00185D60(p[0], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->f10 < 0x70) {
            func_001DBA80(&D_004E5BE0.grp[u->f10], (s16)p[1], 1);
        }
    }
}

//@ func_0018A3D0 0x18a3d0
void func_0018A3D0(u16 *p) {
    func_001DB920(p[0], (s16)p[1], 0);
}

//@ func_0018A400 0x18a400
void func_0018A400(u16 *p) {
    u8 b[2];
    u16 k = p[3];
    int j = p[2] * 2;
    b[0] = p[0];
    b[1] = p[1];
    if (k < 4) {
        func_0018FB90(b, j, k);
    } else {
        switch (k) {
        case 4:
            func_0018FF00(b, j, 0);
            break;
        case 5:
            func_0018FF00(b, j, 1);
            break;
        }
    }
}

//@ func_0018A490 0x18a490
void func_0018A490(u16 *p) {
    u8 c = D_004CA8AC[0][p[0] + 0x2C];
    if (c != 0xFF) {
        func_002BB340(c, (u8)p[1]);
    }
}

//@ func_0018A4D0 0x18a4d0
void func_0018A4D0(u16 *p) {
    switch (p[2]) {
    case 0:
        ((ScBlk *)&D_004C7840)->f1BA8[p[0]] = (s16)p[1];
        break;
    case 1:
        ((ScBlk *)&D_004C7840)->f1BA8[p[0]] += (s16)p[1];
        break;
    }
}

//@ func_0018A540 0x18a540
void func_0018A540(u16 *p) {
    ScFlag *f = &((ScBlk *)&D_004C7840)->f1AE8[p[0]];
    switch (p[1]) {
    case 0:
        f->a = 1;
        break;
    case 1:
        f->a = 0;
        break;
    case 2:
        f->b = 0;
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A5A0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AAF0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AC90);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018ADD0);

//@ func_0018AE30 0x18ae30
u32 func_0018AE30(ScEnts *d) {
    u32 c = d->f1724;
    u32 n = d->f1700;
    u32 j;
    for (j = 1; j <= n; j++) {
        u32 k = (c + j) % n;
        if (!d->e[k].f3) {
            return k;
        }
    }
    return 16;
}

/* static: func_0018AF20 keeps a2 live across the call */
//@ func_0018AEA0 0x18aea0
static ScEnt *func_0018AEA0(void) {
    ScEnts *const d = &D_004C7970;
    u32 i = d->f1700;
    if (i < 16) {
        return &d->e[i];
    }
    return NULL;
}

//@ func_0018AEE0 0x18aee0
ScEnt *func_0018AEE0(int id) {
    u32 i;
    ScEnt *e = D_004C7970.e;
    for (i = 0; i < 16; i++, e++) {
        if (id == e->id) {
            return e;
        }
    }
    return 0;
}

//@ func_0018AF20 0x18af20
void func_0018AF20(u8 *b) {
    ScEnt *e = func_0018AEA0();
    ScPt *pt = &e->pt[e->n];
    pt->x = 500.0f + 1000.0f * (int)b[0];
    pt->y = 500.0f + 1000.0f * (int)b[1];
    if (e->n < 8) {
        e->n++;
    }
}

//@ func_0018AFB0 0x18afb0
void func_0018AFB0(int i) {
    if (!(((Big4E5BE0 *)&D_004E5BE0)->unit[i].f84 & 0x4000)) {
        ScEnt *e = func_0018AEA0();
        e->f50[e->m] = i;
        if (e->m < 8) {
            e->m++;
        }
    }
}

//@ func_0018B020 0x18b020
void func_0018B020(u8 id, int c) {
    ScEnt *e = func_0018AEE0(id);
    if (e) {
        if (c) {
            e->f3 = 1;
            if (!(D_004E2F70[0] & 4)) {
                int v;
                switch (e->f2) {
                case 0:
                    v = 200;
                    break;
                case 1:
                    v = 500;
                    break;
                case 2:
                    v = 2000;
                    break;
                default:
                    v = 0;
                    break;
                }
                func_0019D730(0, func_00182B50(v));
            }
        } else {
            e->f3 = 2;
        }
        e->f8 = D_004E2FAC[0];
    }
}

//@ func_0018B0F0 0x18b0f0
void func_0018B0F0(u8 id, u8 *arg) {
    ScEnt *e = func_0018AEE0(id);
    if (e) {
        func_00120C98(e->f70, arg);
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018B130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018B1B0);

//@ func_0018BA90 0x18ba90
u8 *func_0018BA90(u8 *p) {
    func_00118E30(&D_004C7970, p, sizeof(ScEnts));
    return p + sizeof(ScEnts);
}

//@ func_0018BAD0 0x18bad0
u8 *func_0018BAD0(u8 *p) {
    func_00118E30(p, &D_004C7970, sizeof(ScEnts));
    return p + sizeof(ScEnts);
}

//@ func_0018BB10 0x18bb10
void func_0018BB10(void) {
}

//@ func_0018BB20 0x18bb20
void func_0018BB20(void) {
    ScEnts *const d = &D_004C7970;
    u32 i;      /* declared before e: i in a2, d / e in a1 (e first swaps them) */
    ScEnt *e;
    d->f1724 = 0x10;
    d->f1700 = 0;
    d->f1728 = 0;
    for (i = 0; i < 8; i++) {
        d->f1704[i] = -1;
    }
    for (i = 0, e = d->e; i < 16; i++, e++) {
        e->f0 = 0;
        e->id = 0;
        e->f2 = 0;
        e->f3 = 3;
        e->f4 = 0;
        e->f8 = 0;
        e->m = 0;
        e->n = 0;
    }
}
