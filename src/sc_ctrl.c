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
#include "tu_001DB650.h" /* the group functions func_001DB920 ... func_001DC640 (batch 113) */
#include "tu_00197AB0.h" /* func_0019A470 (the script conditions; batch 133) */
#include "tu_001F2180.h" /* func_001F57C0, func_001F5A90, func_001F5D00 (the battle-map units; batch 152) */
#include "tu_00343F40.h" /* func_00346750 (the mode rules; batch 173) */
#include "tu_00258A10.h" /* func_0025C870 (batch 221) */
#include "vu0.h"         /* wrap_h (batch 221) */
#include "tu_003524F0.h"    /* func_003525B0 (batch 229) */
#include "tu_0031DDD0.h"    /* func_0031E100 / E9A0 / EB40 / EB60 (batch 245) */
#include "tu_0023BAE0.h"    /* the message window func_0023BAE0 ... func_0023C8A0 (batch 253) */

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
    u32 f1BE8[0x40];            /* 0x1BE8 (0x4C9428) = the request queue D_004C9428, saved / loaded
                                   word by word (func_00184CF0 / func_00184B30) */
} ScBlk;
extern ScBlk D_004C7840;
/* D_004C7844 (types.h, Info64 *) = buf + 4 */
extern u32 D_004C7848[];        /* = *(u32 *)buf (count) */
extern int D_004C7854[];        /* zeroed by func_00185D00 */
extern int D_004C7858[];
extern int D_004C785C[];
extern int D_004C7860[];
extern int D_004C7864[];

/* D_004C794C (Sc4C794C), D_004CA8C0, D_004E2F94, func_002484A0 and the unit setters func_001F42B0 ...
   func_001F6A10: types.h (batch 113) */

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
extern int D_004CA8C4[];        /* .bss, = p[0] in func_00189450 */
extern u8 D_004CA8CB[];         /* .bss flag byte (func_00182770) */
/* D_004E186E: types.h (batch 77) */
/* D_004E2FAC (int; was u32 here: only stored to a u32 field), D_004E2F80: types.h (batch 60) */
extern char D_00377220[];       /* "sc_ctrl.c", also used by the asm 0x183A20 / 0x185AC0 */

int func_002481A0(u8 *p);
static void func_00182270(void);
static void func_00182380(void);
static void func_001833B0(UnitInfo *info);
static void func_00185080(void);
static void func_001851C0(void);
static void func_00186C50(u16 *p);
static void func_00186F00(u16 *p);
static void func_0018AF20(u8 *b);
static void func_0018A5A0(u16 *p, u8 a1, int a2);
int func_00185E40(u32 id);
static void func_0018AC90(ScEnts *d, ScEnt *e);
void func_0018C560(void);
void func_0018C3F0(void);
void func_0030B1C0(void);
void func_0018C220(void);
static void func_0018BB10(void);
static void func_00186420(void);
void func_0019CCE0(void);
void func_001C3D80(void);
static void func_00186E20(u16 *p);
static void func_00186B80(u16 *p);
static void func_00183D70(void);
void func_001C3350(int a);
static void func_00183F40(void);
static void func_00182BE0(int a);
int func_0017C260(void);
void func_0017C0D0(int a);
void func_00182810(ScPt8 *p);
void func_001F8580(ScPt8 *p, f32 *x, f32 *y);  /* tu_001F6F20 (T1F6XZ * there) */
void func_00219AA0(int k, int on);      /* map k on / off (MiniMap.h) */
static void func_0018ADD0(ScEnts *d, u32 n);
/* func_002A8900 / 8980 / 8A20 / 8AA0: SceneTitle.h (batch 54; types.h before) */
static void func_0018AFB0(int i);
void func_0018BDE0(u32 a, int *b);     /* tu_0018BC80.c (the range tests are sltiu: u32 at the definition) */
void func_0018C2C0(void);
static void func_00186000(void);
static void func_0018B1B0(void);
static void func_00182500(int a);
int func_00182550(int a, u32 b, int c, u8 d, int e);  /* d: u8 (masked at each use, `daddiu` constant; batch 40) */
static void func_00183440(void);
static void func_00183550(void);
static void func_001836C0(void);
/* func_002A8790 / func_002A8CB0: SceneTitle.h (batch 60) */
int func_001F80E0(int a);
extern u8 D_004CA8C8[];         /* .bss flag bytes set by func_00187540 */
extern u8 D_004CA8C9[];
extern u8 D_004CA8CA[];
extern u8 D_004CA8CC[];
extern u8 D_004E2FB9[];
extern u8 D_004E2FBA[];
void func_0019CCF0(u8 *a);
static void func_00186470(int a, int b, int *c);
void func_001C3DB0(void);
static void func_00184B30(void);
static void func_0018B130(int id, int a1, int a2, u8 *s);
static void func_0018B020(u8 id, int c);
static void func_0018B0F0(u8 id, u8 *arg);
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
/* D_004E2F98, D_004E2FC8: types.h (batch 77) */
/* D_004E18C5, D_004E0BF8 (money): types.h (batch 60) */
/* func_00183090: sc_ctrl.h (batch 71; two parameters - func_00183200 passes its k on in a1) */

/* the save / load chain (func_00184CF0 / func_00184B30, batch 221): each copies its block
   to / from p and returns the end */
u8 *func_0019CBE0(u8 *p);       /* tu_0019CBE0 */
u8 *func_0019CC60(u8 *p);
u8 *func_0019A630(u8 *p);       /* sc_ubase.c */
u8 *func_0019A6A0(u8 *p);
u8 *func_0018C1A0(u8 *p);       /* tu_0018C1A0 */
u8 *func_0018C1E0(u8 *p);
u8 *func_0018C310(u8 *p);       /* tu_0018C2C0 */
u8 *func_0018C380(u8 *p);
u8 *func_0018C480(u8 *p);       /* tu_0018C480.c */
u8 *func_0018C4F0(u8 *p);
u8 *func_00248590(u8 *p);       /* tu_00248460 */
u8 *func_00248600(u8 *p);
u8 *func_0030B140(u8 *p);       /* tu_0030B0B0 */
u8 *func_0030B180(u8 *p);
static u8 *func_00186220(u8 *src);
static u8 *func_00186320(u8 *dst);
static u8 *func_0018BA90(u8 *p);
static u8 *func_0018BAD0(u8 *p);
extern int D_004CA8B8[];        /* .bss, saved / loaded with the words around it */
extern int D_004CA8BC[];
void func_001C19E0(Unit88 *u, Obj4F5940 *e);    /* tu_001BF8E0.c */
void func_001C1C00(Unit88 *u, Obj4F5940 *e);
void func_001F9230(u8 k, f32 *out);             /* tu_001F6F20.c */
void func_001F9970(u8 *c, UnitCell *out);       /* tu_001F6F20.c */

/* a battle entry D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0) as func_00189590 reads it
   (tu_001D5740.c's T57E / T57Life) */
typedef struct {
    s16 f0;                     /* 0x80 */
    u8 pad02[8];
    s16 fA;                     /* 0x8A */
    s16 fC;                     /* 0x8C */
    u8 padE[6];
} ScLife;
typedef struct {
    u8 pad00[0x14];
    Chara *f14;                 /* 0x14 its character */
    u8 pad18[0x80 - 0x18];
    ScLife f80;                 /* 0x80 */
    u8 pad94[0xB8 - 0x94];
    u32 fB8;                    /* 0xB8 flags */
    u32 fBC;
} ScBat;
#define SC_LIM1000(v) ((v) > 1000 ? 1000 : (v))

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

/* SPR(T, ofs) (scratchpad word) comes from macros.h */

//@ func_00181EC0 0x181ec0
static void func_00181EC0(void) {
    D_004E2F70[0] |= 0x4000000;
    D_004E2F80[0] = 3;
    func_001F5D00(1);
}

//@ func_00181F00 0x181f00
static void func_00181F00(void) {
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
static int func_00182040(u8 *p) {
    if (!func_002481A0(p)) {
        return 0;
    }
    *p &= ~3;
    return 1;
}

//@ func_00182090 0x182090
static void func_00182090(u8 *p) {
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
static void func_00182190(u8 *p) {
    Sc4C7954 *const s = &D_004C7954;
    u32 k = p[2];
    u8 *e = s->buf + *(u32 *)(s->buf + k * 4 + 0xC);
    u8 *t = s->f10[k];
    if (p[3] < 7) {
        func_0019A470((T197Node *)t, 2);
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
static void func_00182270(void) {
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
static void func_00182380(void) {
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
static void func_00182500(int a) {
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
static void func_001826E0(void) {
    D_004C952C[0] = 0;
}

//@ func_001826F0 0x1826f0
static void func_001826F0(void) {
    D_004C9528[0] = 0;
}

//@ func_00182700 0x182700
static void func_00182700(void) {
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

//@ func_00182810 0x182810
void func_00182810(ScPt8 *p) {
    f32 x;
    f32 y;
    func_001F8580(p, &x, &y);
    {
        ScMap *map = SC_MAP0;
        ScMapEnt *e = SC_MAP0->pt;
        f32 fx;
        f32 fy;
        ScMapEnt *best = NULL;
        int i;
        int m = 0xF0;
        fy = y;
        fx = x;
        for (i = 0; i < 12; i++, e++) {
            if (e->f0 == 0) {
                best = e;
                break;
            }
            if ((int)e->f0 < m) {
                m = e->f0;
                best = e;
            }
        }
        if (best != NULL) {
            best->f0 = 0xF0;
            best->f10 = fx;
            best->f14 = fy;
            best->f4 = 0;
            best->f8 = 0;
            best->fC = 0;
            if (D_0058DE23.b0) {
                map->f280 = 0xF0;
                func_00219AA0(0, 0);
            } else if (map->f280 > 0) {
                map->f280 = 0xF0;
            }
        }
    }
    {
        ScMap *const map = &D_0058DE30;
        ScMapEnt *e;
        f32 fx;
        f32 fy;
        ScMapEnt *best;
        int i;
        int m;
        e = map->pt;
        fy = y;
        best = NULL;
        m = 0xF0;
        fx = x;
        if (D_004E2F70[0] & 2) {
            for (i = 0; i < 12; i++, e++) {
                if (e->f0 == 0) {
                    best = e;
                    break;
                }
                if ((int)e->f0 < m) {
                    m = e->f0;
                    best = e;
                }
            }
            if (best != NULL) {
                best->f0 = 0xF0;
                best->f10 = fx;
                best->f14 = fy;
                best->f4 = 0;
                best->f8 = 0;
                best->fC = 0;
                if (D_0058E0B3.b0) {
                    map->f280 = 0xF0;
                    func_00219AA0(1, 0);
                } else if (map->f280 > 0) {
                    map->f280 = 0xF0;
                }
            }
        }
    }
}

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
static int func_00182B50(int x) {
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

/* unit usable: active and none of 0xC40002 (func_00182BE0, func_00185D60, func_00189CE0; moved up in batch 231) */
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

/* func_001F9030 (tu_001F6F20, C): the leader's weight 0..10. The definition returns u8 on the
   unit's own view; an int return here (the caller uses v0 without an andi) */
int func_001F9030(Unit88 *u); /* keeps its view: the definition (tu_001F6F20) returns u8; with it func_00182BE0 falls to 97.7% (batch 261) */
void func_00203690(int reset);  /* tu_001FEBA0.c: the score counters; gets this function's a */
#define SCX ((GsX *)&D_004DEAB0)
/* GsX.f44D8[0..2] by their own labels: the original stores 0x44E0 before 0x44DC in the
   mode-4 arm (through one base MWCC sorts the two stores by offset). The two stores of one
   value come out in reverse source order; mwcc_try masks the labels and says MATCH either
   way - only the build's sha1 told (batch 231) */
extern int D_004E2F88[];
extern int D_004E2F8C[];
extern int D_004E2F90[];
/* the countdown D_004CA8BC: 1 when it runs out this frame */
static inline int sc_tick(void) {
    if (D_004CA8BC[0] != 0 && --D_004CA8BC[0] == 0) {
        return 1;
    }
    return 0;
}

/* every 0x168 frames each used group whose leader is usable, not 0x1180 and not side 0 gains
   1 on its value f48 (1..1000); while D_004CA8C0 is set: the groups' sums per side s[] and in
   all, the side shares into GsX.f44D8[] (fixed 100 / 450 / 450 in mode 4, 200 / 800 in mode 8,
   else s * 1000 / sum), func_00203690(a), then each group's f4C = its weighted mix of f48 and its
   side's share (func_001F9030 = the weight of f48 in tenths).
   Batch 231 (12 runs): the loop-2 for-init `g = .., n = 0, i = 0` places n's daddu (n = 0 out of
   the block before it); loop 1 written `for (g = .., i = 0; ...)` and loop 2 reusing i / g (later
   webs: i in the lower register, below the list IV); `sum +=` before `s[side] +=`; the mix as
   `v = k * f48; v = (v + (10 - k) * s) / 10;` (a two-definition local: the mult on k * f48). */
//@ func_00182BE0 0x182be0
static void func_00182BE0(int a) {
    Rec6C *list[0x70];
    int s[3];
    u32 i;
    Rec6C *g;
    u32 n;
    int sum;
    if (sc_tick()) {
        for (g = D_004E5BE0.grp, i = 0; i < 0x70; i++, g++) {
            if (g->flags & 1) {
                Unit88 *u = g->u[0];
                if (sc_unit_ok(u) && !(u->flags & 0x1180) && u->f79 != 0) {
                    int v = g->f48 + 1;
                    g->f48 = MAX(SC_LIM1000(v), 1);
                }
            }
        }
        D_004CA8C0[0] = 1;
        D_004CA8BC[0] = 0x168;
    }
    if (D_004CA8C0[0] != 0) {
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        sum = 0;
        for (g = D_004E5BE0.grp, n = 0, i = 0; i < 0x70; i++, g++) {
            if (g->flags & 1) {
                Unit88 *u = g->u[0];
                u32 fl = u->flags;
                if (!(fl & 0x40002)) {
                    list[n++] = g;
                    if (!(fl & 0xC01180)) {
                        sum += g->f48;
                        s[u->f79] += g->f48;
                    }
                }
            }
        }
        if (D_004E2F70[0] & 4) {
            D_004E2F88[0] = 100;
            D_004E2F8C[0] = 450;   /* MWCC emits these two stores in the other order */
            D_004E2F90[0] = 450;
            for (i = 0; i < D_004E2F84[0]; i++) {
                s[i] = i >= D_004E2F84[0] ? 0 : SCX->f44D8[i];
            }
        } else if (D_004E2F70[0] & 8) {
            SCX->f44D8[0] = 200;
            SCX->f44D8[1] = 800;
            for (i = 0; i < D_004E2F84[0]; i++) {
                s[i] = i >= D_004E2F84[0] ? 0 : SCX->f44D8[i];
            }
        } else {
            for (i = 0; i < 3; i++) {
                if (!SCX->f4508[i]) {
                    int v = s[i] * 1000 / sum;
                    v = MAX(SC_LIM1000(v), 1);
                    if (v > 0 || v < 1001) {   /* always true: the original's test */
                        SCX->f44D8[i] = v;
                    }
                    s[i] = v;
                }
            }
        }
        func_00203690(a);
        for (i = 0; i < n; i++) {
            Rec6C *g2 = list[i];
            Unit88 *l = g2->u[0];
            int k = func_001F9030(l);
            int v = k * g2->f48;
            v = (v + (10 - k) * s[l->f79]) / 10;
            g2->f4C = MAX(SC_LIM1000(v), 1);
        }
        D_004CA8C0[0] = 0;
    }
}

//@ func_00183090 0x183090
int func_00183090(int c, int id) {
        u8 *t = D_00378680 + c * 14 + 0x1400;
        u32 i;
        int r = 7;
        u32 n = 0;
    for (i = 0; i < 7; i++) {
        if (t[i] < 0x54) {
            n++;
            if (id == t[i]) {
                r = i;
            }
        }
    }
    if (n < 7) {
        if (r == 4 || r == 6) {
            r++;
        }
    } else if (r >= 5) {
        r++;
    }
    return r;
}

//@ func_00183130 0x183130
static void func_00183130(int m) {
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
static void func_00183200(int m, int k) {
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
static void func_001833B0(UnitInfo *info) {
    UBaseRec *r = &D_004C7850[0][info->f20];
    func_002A8900(info->f06);
    func_002A8900(r->f06);
    func_002A8980(info->f07, 0);
    func_002A8980(r->f07, 0);
    func_002A8A20(info->f09);
    func_002A8A20(r->f09);
}

//@ func_00183440 0x183440
static void func_00183440(void) {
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
static void func_00183550(void) {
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

//@ func_001836C0 0x1836c0
static void func_001836C0(void) {
        int m;
        if (D_004E2DC0[0] != 2) {
            m = D_004E2DDC[0];
        } else {
            m = D_004E2DDC[D_004E2FA8[0] % 5];
        }
    switch (m) {
    case 7:
    case 0x13:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EC]);
        break;
    case 0x12:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EE]);
        break;
    case 0xF:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EC]);
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EE]);
        break;
    case 0x11:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EC]);
        func_001833B0((UnitInfo *)&D_004C7850[0][0x217]);
        break;
    case 0:
    case 0xC:
    case 0xE:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EE]);
        func_001833B0((UnitInfo *)&D_004C7850[0][0x217]);
        break;
    case 0x10:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EC]);
        func_001833B0((UnitInfo *)&D_004C7850[0][0x1EE]);
        func_001833B0((UnitInfo *)&D_004C7850[0][0x217]);
        break;
    case 9:
        func_001833B0((UnitInfo *)&D_004C7850[0][0x201]);
        break;
    }
}

//@ func_00183890 0x183890
static void func_00183890(void) {
    u32 i;
    Unit88 *u;
    for (i = 4, u = &D_004E5BE0.unit[4]; i < 0x184; i++, u++) {
        if (u->flags & 1) {
            func_001833B0(u->info);
        }
    }
}

//@ func_001838F0 0x1838f0
static void func_001838F0(int m) {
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

/* the game's LCG on the scratchpad seed (0x7000015C), upper 16 bits */
static inline u32 sc_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}
/* a unit that is active and not down / away (moved up in batch 221) */
static inline int sc_live(u32 fl) {
    return (fl & 1) && !(fl & 0xC40002);
}

/* batch 221: the 0x20-byte records of a stage's set-up block (func_00185AC0 -> func_00183A20) */
typedef struct {
    s16 f0;                     /* 0x00 = func_0019BD90(record) */
    s16 f2, f4;                 /* 0x02 / 0x04 copied clamped to 0..0x63F */
    u8 pad6[8];
    u8 fE;                      /* 0x0E copied */
    u8 padF[9];
    u8 f18;                     /* 0x18 set to 1 */
    u8 pad19[7];
} ScRec20;
s16 func_0019BD90(ScRec20 *r);  /* tu_0019BD90 */
#define SC_LIM63F(v) ((v) > 0x63F ? 0x63F : (v))
/* the three digits at D_004DEAB0 + 0x450B (= D_004E2FBB..D_004E2FBD), past GameState's known end */
typedef struct {
    u8 pad[0x450B];
    u8 f450B[3];
} ScGsDigits;

/* prepares the set-up records of a stage (two values and a byte taken from the stage's own
   table, clamped), then sets the three digits of the stage: fixed for five stages, else random
   and all different */
//@ func_00183A20 0x183a20
static void func_00183A20(int k, u8 *p) {
    u32 i;
    u32 m;
    ScRec20 *r;
    u8 *b;
    ScRec20 *s;
    u32 n;
    int c;
    c = D_004E2DDC[k];
    n = *(u32 *)p;
    r = (ScRec20 *)(p + 0x10);
    if (c < 0x66) {
        b = NULL;
        s = NULL;
        m = 0;
    } else {
        b = func_001026A0(1, c + 0x7EA, 0, 1, 0, 0, D_00377220, 0x3D8);
        m = *(int *)b;
        s = (ScRec20 *)(b + 0x10);
    }
    for (i = 0; i < n; i++, r++) {
        r->f0 = func_0019BD90(r);
        if (m) {
            ScRec20 *q;
            if (i < n - 4) {
                if (i < m - 4) {
                    q = &s[i];
                } else {
                    r->f18 = 1;
                    continue;
                }
            } else {
                q = &s[m - (n - i)];
            }
            r->f2 = MAX(SC_LIM63F(q->f2), 0);
            r->f4 = MAX(SC_LIM63F(q->f4), 0);
            r->fE = q->fE;
        }
    }
    if (b) {
        func_00102E90(b);
    }
    if (D_004E2FC4[0] == 0x13) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 2;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x1D) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 1;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x20) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 6;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x21) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x22) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 1;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 9;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else {
        u8 v;
        u32 x;
        u8 *w;
        w = (u8 *)&D_004DEAB0;
        for (i = 0; i < 3;) {
            v = sc_rand() % 10;
            for (x = 0; x < i; x++) {
                if (v == ((ScGsDigits *)&D_004DEAB0)->f450B[x]) {
                    break;
                }
            }
            if (x >= i) {
                w[0x450B] = v;
                i++;
                w++;
            }
        }
    }
}

//@ func_00183D70 0x183d70
static void func_00183D70(void) {
        int f[2];
        int i;
        int two = D_004E2F70[0] & 2;
        int n = two ? 2 : 1;
    func_002A8790();
    for (i = 0; i < n; i++) {
        f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
        func_002A8A20(D_004C7850[0][(u32)(i + 0x24E)].f09);
        if (f[i]) {
            UBaseRec *r = &D_004C7850[0][(u32)(i + 0x250)];
            func_002A8900(r->f06);
            func_002A8980(r->f07, 0);
            func_002A8A20(r->f09);
        }
    }
    func_002A8B20(two);
    for (i = 0; i < n; i++) {
        func_001C1C00(&D_004E5BE0.unit[(u32)i], &D_004E5BE0.e[(u32)i]);
        if (f[i]) {
            func_001C19E0(&D_004E5BE0.unit[(u32)(i + 2)], &D_004E5BE0.e[(u32)(i + 2)]);
        }
    }
}

void func_0019C590(int i);      /* tu_0019BA20 */
extern s16 D_004E2FD0[];
/* a base record (UBaseRec) seen with the stat fields */
typedef struct {
    u8 pad00[8];
    u8 f08;                     /* 0x08 the l2E12 mark */
    u8 f09;                     /* 0x09 kind */
    u8 pad0A[2];
    s16 fC;                     /* 0x0C -> Unit88 f4C..f52 */
    u8 pad0E[2];
    s16 f10;                    /* 0x10 -> f54 */
    s16 f12;                    /* 0x12 -> f56 */
    u8 pad14[0x28 - 0x14];
    u32 f28;                    /* 0x28 bit 31 = f08 may be written */
} ScUb;
/* a Unit88 seen with its stats */
typedef struct {
    u8 pad00[0x4C];
    s16 f4C, f4E, f50, f52, f54, f56;
    u8 pad58[0x7D - 0x58];
    u8 f7D;
    u8 pad7E[2];
    u32 flags;                  /* 0x80 */
    u8 pad84[4];
} ScU88;
/* record k; read as ScUb *, not as UBaseRec *: the load is not shared with the other type's */
#define SC_UB(k) (&((ScUb **)D_004C7850)[0][(u32)(k)])
#define SC_LIM10000(v) ((v) > 10000 ? 10000 : (v))
/* the s16 min the original inlined; MAX (macros.h) evaluates it twice */
static inline s16 sc_lt16(s16 a, s16 b) {
    return a < b ? a : b;
}
static inline void sc_stats(ScU88 *u, ScUb *r) {
    s16 c = r->fC;
    u->f4C = MAX(SC_LIM1000(c), 0);
    u->f4E = MAX(sc_lt16(u->f4C, c), 0);
    u->f50 = MAX(SC_LIM10000(c), 0);
    u->f52 = MAX(sc_lt16(u->f50, c), 0);
    u->f54 = MAX(SC_LIM1000(r->f10), 1);
    u->f56 = MAX(SC_LIM1000(r->f12), 1);
}
static inline u8 sc_f7D(ScUb *r) {
    switch (r->f09) {
    case 0x7D:
        return 2;
    case 0x7E:
        return 3;
    default:
        return 4;
    }
}

/* sets up the players' units for a battle: the stats of each unit (and of its partner i + 2 when
   the player has an own item) from its base record, the partner's kind byte, the l2E12 mark into
   the record; then has their models and motions loaded */
//@ func_00183F40 0x183f40
static void func_00183F40(void) {
    int f[2];                   /* player i has an own item */
    int show;
    int nb;
    int i;
    int two;
    int n;
    int fl = D_004E2F70[0];
    two = fl & 2;
    n = two ? 2 : 1;
    if (fl & 4) {
        show = D_004E2FA8[0] % 5 == 0;
    } else if (fl & 8) {
        show = 0;
    } else {
        show = 1;
    }
    nb = !(fl & 0xC);
    for (i = 0; i < n; i++) {
        ScUb *r;
        ScU88 *u;
        if (D_004E2F70[0] & 8) {
            f[i] = 0;
        } else if (D_004E2F70[0] & 4) {
            f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
            if (f[i] && D_004E2FA8[0] % 5 > 0 && D_004E2FD0[0] == 0) {
                f[i] = 0;
            }
        } else {
            f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
        }
        r = SC_UB(i + 0x24E);
        u = (ScU88 *)&D_004E5BE0.unit[(u32)i];
        sc_stats(u, r);
        if (f[i]) {
            ScUb *r2 = SC_UB(i + 0x250);
            ScU88 *u2 = (ScU88 *)&D_004E5BE0.unit[(u32)(i + 2)];
            func_0019C590(i);
            sc_stats(u2, r2);
            u2->f7D = sc_f7D(r2);
        }
        if (nb) {
            int k;
            u8 v = 0x10;
            for (k = 0; k < 3; k++) {
                int t;
                if (i == 1) {
                    t = (D_004DEAB0.l2E12[k] & 0x40) != 0;
                } else {
                    t = (D_004DEAB0.l2E12[k] & 0x80) != 0;
                }
                if (t) {
                    v = ((u8 *)&D_004DEAB0)[0x2E12 + k] & ~0xC0;
                    break;
                }
            }
            if (v < 0x10) {
                r->f28 |= 0x80000000;
                if (r->f28 & 0x80000000) {
                    r->f08 = v;
                }
                r->f28 &= 0x7FFFFFFF;
                u->flags |= 0x80000;
            }
        }
    }
    if (show) {
        func_002A8790();
        for (i = 0; i < n; i++) {
            func_002A8A20(D_004C7850[0][(u32)(i + 0x24E)].f09);
            if (f[i]) {
                UBaseRec *q = &D_004C7850[0][(u32)(i + 0x250)];
                func_002A8900(q->f06);
                func_002A8980(q->f07, 0);
                func_002A8A20(q->f09);
            }
        }
        func_002A8B20(two);
    }
    for (i = 0; i < n; i++) {
        func_001C1C00(&D_004E5BE0.unit[(u32)i], &D_004E5BE0.e[(u32)i]);
        if (f[i]) {
            func_001C19E0(&D_004E5BE0.unit[(u32)(i + 2)], &D_004E5BE0.e[(u32)(i + 2)]);
        }
    }
}

//@ func_00184750 0x184750
static void func_00184750(void) {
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

//@ func_00184840 0x184840
/* int, not u8: func_001851C0 stores the result unmasked (the same code here) */
static int func_00184840(u8 *p, int k, int id) {
        if (k != 2) {
            return p[1];
        } else {
        switch (id) {
        case 0xA: case 0x20: case 0x4D: case 0x57: case 0x75: case 0x87:
            return 0x17;
        case 0x1C: case 0x1D: case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x7E:
        case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91: case 0xE1: case 0xE2: case 0xE3:
        case 0xE4: case 0xE5: case 0xEC:
            return 0x12;
        case 0x1F: case 0x4C: case 0x6B: case 0x84:
            return 0x15;
        case 0x28: case 0x29: case 0x2A: case 0x73: case 0x74: case 0x92: case 0x93:
            return 0x13;
        case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x80: case 0x81: case 0x82:
        case 0x83:
            return 0x11;
        case 0x67: case 0x68: case 0x69: case 0x6A: case 0x7F:
            return 0x14;
        case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A:
            return 0xB;
        
        }
    }
    return p[1];
}

//@ func_00184B30 0x184b30
static void func_00184B30(void) {
    u32 i;
    u8 *p = func_003525B0(1);
    p = func_0019CBE0(p);
    p = func_00186220(p);
    p = func_0019A630(p);
    p = func_0018BA90(p);
    p = func_0018C1A0(p);
    p = func_0018C310(p);
    p = func_0018C480(p);
    for (i = 0; i < 0x40; i++) {
        func_00118E30(&D_004C7840.f1BE8[i], p, 4);
        p += 4;
    }
    func_00118E30(D_004C9528, p, 4);
    func_00118E30(D_004C952C, p + 4, 4);
    p = func_00248590(p + 8);
    p = func_0030B140(p);
    func_00118E30(D_004CA8B0, p, 8);
    func_00118E30(D_004CA8B8, p + 8, 4);
    func_00118E30(D_004CA8BC, p + 0xC, 4);
    func_00118E30(D_004CA8C0, p + 0x10, 4);
    func_00118E30(D_004CA8C4, p + 0x14, 4);
    D_004CA8C8[0] = p[0x18];
    D_004CA8C9[0] = p[0x19];
    D_004CA8CA[0] = p[0x1A];
    D_004CA8CB[0] = p[0x1B];
    D_0058DE23.b2 = p[0x1C] != 0;
    D_0058E0B3.b2 = p[0x1D] != 0;
}

//@ func_00184CF0 0x184cf0
u8 *func_00184CF0(u8 *p) {
    u32 i;
    p = func_0019CC60(p);
    p = func_00186320(p);
    p = func_0019A6A0(p);
    p = func_0018BAD0(p);
    p = func_0018C1E0(p);
    p = func_0018C380(p);
    p = func_0018C4F0(p);
    for (i = 0; i < 0x40; i++) {
        func_00118E30(p, &D_004C7840.f1BE8[i], 4);
        p += 4;
    }
        ((u8 *)&D_004C7840)[0x1CE8] &= 0xC7;
        func_00118E30(p, (u8 *)&D_004C7840 + 0x1CE8, 4);
        ((u8 *)&D_004C7840)[0x1CEC] &= 0xF7;
        func_00118E30(p + 4, (u8 *)&D_004C7840 + 0x1CEC, 4);
    p = func_00248600(p + 8);
    p = func_0030B180(p);
    func_00118E30(p, D_004CA8B0, 8);
    func_00118E30(p + 8, D_004CA8B8, 4);
    func_00118E30(p + 0xC, D_004CA8BC, 4);
    func_00118E30(p + 0x10, D_004CA8C0, 4);
    func_00118E30(p + 0x14, D_004CA8C4, 4);
    p[0x18] = D_004CA8C8[0];
    p[0x19] = D_004CA8C9[0];
    p[0x1A] = D_004CA8CA[0];
    p[0x1B] = D_004CA8CB[0];
    p[0x1C] = D_0058DE23.b2 != 0;
    p[0x1D] = D_0058E0B3.b2 != 0;
    return p + 0x1E;
}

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
static void func_00185080(void) {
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

/* func_001851C0's view of the game state (batch 233): the three entry bytes at 0x4508 / 0x450E
   (past GameState's known end; the digits ScGsDigits sit between) */
typedef struct {
    u8 pad0[0x4508];
    u8 f4508[3];                /* 0x4508 */
    u8 f450B[3];
    u8 f450E[3];                /* 0x450E */
} Sc1851Gs;
#define SC1851 ((Sc1851Gs *)&D_004DEAB0)
int func_001A3A70(void);        /* tu_001A1EB0: the unlock tests */
int func_001A3A90(void);
int func_001A3AB0(void);
int func_001A3AD0(void);
int func_001A3AF0(void);
int func_001A3B60(void);
int func_001A3BD0(void);
void func_0018C400(void);
void func_0018C570(void);       /* tu_0018C480 */
void func_00248670(void);
void func_0030B1D0(void);
void func_0018C280(void);
void func_0019CB90(int m);
static void func_00186130(void);
static void func_0018BB20(void);
extern int D_004CA8B4[];        /* .bss */
extern u8 D_004CA8CD[];         /* .bss byte counter (ItemModel.c) */
extern f32 D_004E2F9C[];        /* game-state words read as floats (tu_001F2180.c) */
extern f32 D_004E2FA0[];
extern f32 D_004E2FA4[];
extern u8 D_004E187D[];         /* GameState + 0x2DCD: the unlock bits */
extern u8 D_004E0BF5[];         /* GameState flags[1] (0x2145) */
static inline int sc_nob(u8 f) {
    return !(f & 0x10);
}
/* clear bit n of D_004E186E through the direct GameState member (the unrolled loop's remainder
   then folds 0x2DBE into the address: D_004E186E; a cast view keeps it in the offset) */
static inline void sc_bclr(int n) {
    D_004DEAB0.pad2648[0x2DBE - 0x2648 + (n >> 3)] &= (u8)~(u8)(1 << (n % 8));
}

//@ func_001851C0 0x1851c0
static void func_001851C0(void) {
    int st;
    int m;
    u8 *b;
    int k;
    int id;
    u32 i;
    u32 n;
    st = stg_cur();
    id = st;
    m = D_004E2DC0[0];
    k = m == 2 ? D_004E2FA8[0] % 5 : 0;
    b = (u8 *)D_004C7854[k];
    func_0019CCF0(b + *(int *)(b + 4));
    func_00186470(m, k, D_004C7854);
    func_0023C870(b + *(int *)(b + 0xC), b + *(int *)(b + 0x10));
    {
        int s = D_004E2DC0[0];
        if (s == 2) {
            id = 0x54;
        } else if (s == 3) {
            id = 0x55;
        }
    }
    b = (u8 *)&D_004C7844[0][id];
    D_004CA8AC[0] = b;
    n = b[7];
    D_004E2F84[0] = n;
    for (i = 0; i < n; i++) {
        SC1851->f4508[i] = 0;
        SC1851->f450E[i] = (b + i)[8];
    }
    for (; i < 3; i++) {
        SC1851->f4508[i] = 1;
    }
    D_004CA8BC[0] = 0x168;
    func_00183200(m, st);
    func_00183130(m);
    {
        f32 t = D_004E2F98[0] + 0x1A;
        D_004E2F9C[0] = t * t / 1000.0f;
    }
    D_004E2FA4[0] = D_004E2FA0[0] = func_001829C0();
    D_004CA8B4[0] = 0;
    D_004CA8B0[0].x = 0;
    D_004CA8C8[0] = 0;
    D_004CA8C9[0] = 0;
    D_004CA8CA[0] = 0;
    D_004CA8CB[0] = 0;
    D_004CA8CC[0] = 0;
    D_004CA8CD[0] = 0;
    D_004E2FC1[0] = 0;
    D_004E2FC2[0] = 0;
    D_004E2FC3[0] = 0;
    D_0058DE23.b2 = 0;
    D_0058E0B3.b2 = 0;
    if (k == 0) {
        for (i = 0; i < 0x81; i++) {
            sc_bclr(i);
        }
    }
    if (m == 2 && k % 5 == 0) {
        if (sc_nob(D_004E0BF5[0])) D_004E187D[0] |= 1; else D_004E187D[0] &= 0xFE;
        if (func_001A3A70()) D_004E187D[0] |= 2; else D_004E187D[0] &= 0xFD;
        if (func_001A3A90()) D_004E187D[0] |= 4; else D_004E187D[0] &= 0xFB;
        if (func_001A3AB0()) D_004E187D[0] |= 8; else D_004E187D[0] &= 0xF7;
        if (func_001A3AD0()) D_004E187D[0] |= 0x10; else D_004E187D[0] &= 0xEF;
        if (func_001A3AF0()) D_004E187D[0] |= 0x20; else D_004E187D[0] &= 0xDF;
        if (func_001A3B60()) D_004E187D[0] |= 0x40; else D_004E187D[0] &= 0xBF;
        if (func_001A3BD0()) D_004E187D[0] |= 0x80; else D_004E187D[0] &= 0x7F;
    }
    func_0018C400();
    func_0018C570();
    func_0018BB20();
    func_0023C8A0();
    func_00248670();
    func_0030B1D0();
    func_0018C280();
    D_004E2FAC[0] = 0;
    {
        int tm;
        if (m == 3) {
            tm = 0x708;
        } else if (D_004E2F70[0] & 0x10) {
            tm = 0xE10;
        } else {
            tm = b[0x28] * 0xE10;
        }
        D_004E2FB0[0] = tm;
    }
    D_004CA8C4[0] = func_00184840(b, m, st);
    func_001C3DB0();
    func_00184750();
    func_0019CB90(m);
    func_00186130();
    if (D_004E2F70[0] & 8) {
        func_00346750(1);
    }
    D_004CA8C0[0] = 1;
    func_00182BE0(1);
    if (k == 0) {
        if (m != 3) {
            func_001838F0(m);
        }
        func_0031EB60(m, st);
    }
}


//@ func_00185A80 0x185a80
void func_00185A80(void) {
    if (D_004E2F7C[0] == 1) {
        func_00185080();
    } else {
        func_001851C0();
    }
}

static void func_00183A20(int k, u8 *p);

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
static void func_00185C50(void) {
    func_00102E90(D_004C7840.buf);
}

//@ func_00185C70 0x185c70
static void func_00185C70(void) {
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
static void func_00185EE0(u8 *e, u8 *p, u16 *c, int x) {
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
static int func_00185F60(u8 *e, u8 *t, int c) {
    if (e[4] > 0) {
        if (c) {
            func_0019A470((T197Node *)t, 1);
            if (!(t[1] & 3)) {
                return 0;
            }
        }
        func_0019A470((T197Node *)t, 0);
        if (!(t[1] & 3)) {
            return 0;
        }
    }
    e[0] |= 1;
    return 1;
}

//@ func_00186000 0x186000
static void func_00186000(void) {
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
static void func_00186130(void) {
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
static u8 *func_00186220(u8 *src) {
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
static u8 *func_00186320(u8 *dst) {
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
static void func_00186420(void) {
    Sc4C7954 *const s = &D_004C7954;
    if (s->f10) {
        func_00102E90(s->f10);
    }
    if (s->f14) {
        func_00102E90(s->f14);
    }
}

/* sets D_004C7954 up from table b of c (a == 2: pointer tables sized for the largest of the
   five, a == 3: none); sz declared before n (n = s1, sz = s2) */
//@ func_00186470 0x186470
static void func_00186470(int a, int b, int *c) {
    Sc4C7954 *const s = &D_004C7954;
    u8 *t = (u8 *)c[b];
    u32 sz;
    u32 n;
    u32 i;
    t = t + *(u32 *)(t + 8);
    s->buf = t;
    s->f4 = n = *(u32 *)t;
    s->f8 = *(u32 *)(t + 4);
    s->fC = *(u32 *)(t + 8);
    if (a == 2) {
        if (b == 0) {
            u32 m = 0;
            for (i = 0; i < 5; i++) {
                u8 *q = (u8 *)c[i];
                u32 v = *(u32 *)(q + *(u32 *)(q + 8));
                if (m < v) {
                    m = v;
                }
            }
            sz = m * 4;
        } else {
            sz = 0;
        }
        n = s->f4;
    } else if (a == 3) {
        n = 0;
    } else {
        sz = n * 4;
    }
    if (n == 0) {
        s->f14 = NULL;
        s->f10 = NULL;
        return;
    }
    if (sz != 0) {
        s->f10 = func_00102D80(0x10, sz);
        s->f14 = func_00102D80(0x10, sz);
    }
    for (i = 0; i < n; i++) {
        u8 *e = s->buf + *(u32 *)(s->buf + i * 4 + 0xC);
        u8 *d;
        e[0] &= 0xFC;
        s->f10[i] = d = e + 6;
        s->f14[i] = d + e[4] * 0x12;
    }
}

#pragma push
#pragma opt_rebuildconditionals off
//@ func_00186880 0x186880
static int func_00186880(u8 x) {
    if (x & 1) {
        return 0;
    } else {
        return 1;
    }
}
#pragma pop

/* a battle entry D_004E5BE0.e[k] seen from sc_ctrl.c (tu_0020A1F0.c's T20AE; batch 221) */
typedef struct ScBe {
    u8 pad00[4];
    struct ScBe *f04;          /* 0x04 next */
    u8 pad08[4];
    struct ScBe *f0C;          /* 0x0C grab partner */
    u8 pad10[4];
    Chara *f14;                 /* 0x14 its character */
    u8 pad18[8];
    QVec f20;                   /* 0x20 goal position */
    u8 pad30[0xB8 - 0x30];
    u32 fB8;                    /* 0xB8 flags */
    u32 fBC;
} ScBe;                         /* 0xC0 */
void func_00181A00(ScBe *e);    /* tu_00181970.c */
void func_001F9EC0(Unit88 *u);                          /* tu_001F6F20.c */
void func_001F9FC0(Unit88 *u);
void func_0020FB70(ScBe *e, ScPt8 *p);                 /* tu_0020A1F0.c */
void func_0020FE90(ScBe *e, QVec *p, int k, f32 dir);
void func_001659F0(Chara *o, QVec *p);                  /* tu_001652F0.c */

/* batch 221: place unit u at pt facing a (its cells, the direction, its entries' characters) */
//@ func_001868B0 0x1868b0
static void func_001868B0(Unit88 *u, ScPt8 *pt, int k, f32 a) {
    UnitCell c1;
    UnitCell c5;
    int x;
    int z;
    QVec v;
    ScBe *e;
    if (k) {
        func_001F9EC0(u);
    } else if (u->flags & 2) {
        func_001F5A90(u);
    } else {
        if (u->flags & 0x40000) {
            func_001F6470(u);
        }
        func_001F9EC0(u);
    }
    x = pt->x;
    c5.x = x / 5000;
    z = pt->y;
    c5.z = z / 5000;
    c1.x = x / 1000;
    c1.z = z / 1000;
    *(u64 *)u->f28 = *(u64 *)pt;
    *(u64 *)u->f30 = *(u64 *)pt;
    u->f40.w = c5.w;
    u->f46.w = c1.w;    u->f20 = wrap_h(a);
    func_001F6240(u, u->f7B);
    if ((u8)(u->f18 != NULL)) {
        func_001F4880(u, u->f18, 0);
        u->f18 = NULL;
        u->f84 |= 0x10;
    }
    u->f1C = NULL;
    u->f84 |= 0x10;
    u->f42 = 0;
    u->f43 = 0;
    u->f7A = 0;
    if (u->flags & 0x20000) {
        for (e = (ScBe *)&D_004E5BE0.e[u->f14]; e != NULL; e = e->f04) {
            Chara *c;
            func_0020FB70(e, pt);
            c = e->f14;
            c->m.f58 = a;
            c->m.b9C_0 = 0;
            c->f50.y = a;
            vu0CopyVector(&v, &e->f20);
            func_0020FE90(e, &v, 0, a);
            func_001659F0(c, &v);
            if ((u8)(e->f0C != NULL)) {
                func_001659F0(e->f0C->f14, &v);
            }
        }
    }
    func_001F9FC0(u);
}

//@ func_00186B80 0x186b80
static void func_00186B80(u16 *p) {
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

//@ func_00186C50 0x186c50
static void func_00186C50(u16 *p) {
    u8 x0 = p[1];
    u8 z0 = p[2];
    u8 x1 = p[3];
    u8 z1 = p[4];
    u32 i;
    Rec6C *g;
    Unit88 *u;
    for (i = 4, g = &D_004E5BE0.grp[4]; i < 0x70; i++, g++) {
        if (g->flags & 1) {
            Unit88 *l = g->u[0];
            if (sc_unit_ok(l) && p[0] == l->f79) {
                UnitCell c;
                c.w = l->f40.w;
                if (x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1) {
                    func_001DC3B0(g);
                }
            }
        }
    }
    for (i = 4, u = &D_004E5BE0.unit[4]; i < 0x184; i++, u++) {
        if (sc_unit_ok(u) && p[0] == u->f79) {
            UnitCell c;
            c.w = u->f40.w;
            if (x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1) {
                func_001F5C10(u);
            }
        }
    }
}

//@ func_00186E20 0x186e20
static void func_00186E20(u16 *p) {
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

//@ func_00186F00 0x186f00
static void func_00186F00(u16 *p) {
    u8 x0 = p[1];
    u8 z0 = p[2];
    u8 x1 = p[3];
    u8 z1 = p[4];
    u32 i;
    Rec6C *g;
    Unit88 *u;
    for (i = 4, g = &D_004E5BE0.grp[4]; i < 0x70; i++, g++) {
        if (g->flags & 1) {
            Unit88 *l = g->u[0];
            if (sc_unit_ok(l) && p[0] == l->f79 && !(l->flags & 0x8000)) {
                UnitCell c;
                c.w = l->f40.w;
                if (x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1) {
                    func_001DC460(g);
                }
            }
        }
    }
    for (i = 4, u = &D_004E5BE0.unit[4]; i < 0x184; i++, u++) {
        if (sc_unit_ok(u) && p[0] == u->f79 && !(u->flags & 0x8000)) {
            UnitCell c;
            c.w = u->f40.w;
            if (x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1) {
                func_001F5DC0(u);
            }
        }
    }
}

//@ func_001870F0 0x1870f0
static void func_001870F0(u16 *p) {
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

//@ func_001871C0 0x1871c0
static void func_001871C0(u16 *p) {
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
static void func_00187290(u16 *p) {
    int n = p[0];
    if (p[1]) {
        D_004E186E[n >> 3] |= (u8)(1 << (n % 8));
    } else {
        D_004E186E[n >> 3] &= (u8)~(u8)(1 << (n % 8));
    }
}

//@ func_00187330 0x187330
static void func_00187330(u16 *p) {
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
static void func_00187490(u16 *p, u8 x) {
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
static void func_00187540(u16 *p) {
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
static void func_00187670(u16 *p) {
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

/* the record func_0019A780 fills: the place of member k of a group around a point (batch 221) */
typedef struct {
    u8 pad0[2];
    s16 f2;                     /* 0x02 x, in 100 units */
    s16 f4;                     /* 0x04 z */
    u8 pad6[8];
    u8 fE;                      /* 0x0E the leader's level (set by the caller) */
    u8 padF[0x11];
} ScSlot;
int func_0019A780(ScSlot *o, u32 k, int x, int z);      /* sc_ubase.c */
extern f32 D_003772D0[];        /* .rodata: directions (sc_ctrl.c 0x1876E0, 0x188660) */

/* batch 221: move unit p[1] to cell (p[2], p[3]) facing D_003772D0[p[4]]; with p[0] == 0 its
   group follows; with k a player unit also moves a player beside it. Matched with the
   rebuildconditionals pragma (the branchy w and the value form of live), the cell bytes read
   into int locals first and the slot record 0x20 bytes (the frame) */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001876E0 0x1876e0
static void func_001876E0(u16 *p, int k) {
    ScPt8 pt;
    ScSlot o;
    Unit88 *u;
    f32 a;
    u32 i = func_00185E40(p[1]);
    if (func_00185E20(i)) {
        return;
    }
    u = &D_004E5BE0.unit[i];
    if (!(u->flags & 1)) {
        return;
    }
    if (!k && (u->flags & 0x30)) {
        return;
    }
    {
        int cx = (u8)p[2];
        int cz = (u8)p[3];
        pt.x = 500.0f + 1000.0f * cx;
        pt.y = 500.0f + 1000.0f * cz;
    }
    a = D_003772D0[p[4]];
    func_001868B0(u, &pt, 0, a);
    if (p[0] == 0 && u->f10 < 0x70) {
        Rec6C *g = &D_004E5BE0.grp[u->f10];
        u32 j;
        int x;
        int z;
        o.fE = ((u8 *)u->f04)[0xE];
        x = pt.x / 100.0f;
        z = pt.y / 100.0f;
        for (j = 0; j < 12; j++) {
            Unit88 *m = g->u[j + 1];
            if (m) {
                if (func_0019A780(&o, j, x, z)) {
                    pt.x = 100.0f * o.f2;
                    pt.y = 100.0f * o.f4;
                    func_001868B0(m, &pt, 0, a);
                } else {
                    func_001DBC10(m);
                    func_001F5C10(m);
                }
            }
        }
    }
    if (k && (u->flags & 0x30)) {
        int w;
        int live;
        Unit88 *t;
        if (u->flags & 0x10) {
            w = 0;
        } else {
            w = 1;
        }
        t = &D_004E5BE0.unit[w + 2];
        live = (t->flags & 1) && !(t->flags & 0xC40002);
        if (live) {
            pt.x += (sc_rand() & 1) ? -200.0f : 200.0f;
            pt.y += (sc_rand() & 1) ? -200.0f : 200.0f;
            func_001868B0(t, &pt, 0, a);
        }
    }
}
#pragma pop

//@ func_00187A60 0x187a60
static void func_00187A60(u16 *p) {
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
static void func_00187B30(u16 *p, u8 x) {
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
        func_0031E9A0((TddRec *)inf, (u->flags & 0x20000) ? (u8 *)u + 0x30 : (u8 *)u + 0x28, p[0] + 1);
    }
    D_004C9528[0] |= 0x10;
}

/* the unit info's first two halves: the name parts (func_0019D020, batch 221) */
typedef struct {
    u16 a, b;
} ScNameId;

/* batch 221: message p[2] formatted with the name of unit p[3] and the word f1BA8[p[4]] in the
   order p[5] says, then shown like func_00187E20's */
//@ func_00187C30 0x187c30
static void func_00187C30(u16 *p) {
    u8 name[0x100];
    u8 fmt[0x100];
    Sc4C90A0 *const s = &D_004C90A0;
    u8 *q;
    int v;
    u32 i;
    ScNameId *n;
    int k;
    func_0023BE00(fmt, p[2]);
    s->f14C = 2;
    q = s->f8;
    v = ((ScBlk *)&D_004C7840)->f1BA8[p[4]];
    i = func_00185E40(p[3]);
    if (func_00185E20(i)) {
        i = 0;
    }
    {
        Unit88 *u = &D_004E5BE0.unit[i];
        n = (ScNameId *)u->info;
    }
    func_0019D020((char *)name, n->a, n->b);
    switch (p[5]) {
    case 0:
        func_00120C98(q, fmt);
        break;
    case 1:
        func_00120820(q, (char *)fmt, name);
        break;
    case 2:
        func_00120820(q, (char *)fmt, v);
        break;
    case 3:
        func_00120820(q, (char *)fmt, name, v);
        break;
    case 4:
        func_00120820(q, (char *)fmt, v, name);
        break;
    default:
        func_00120C98(q, fmt);
        break;
    }
    if (p[1] == 0) {
        func_0018B130((u8)p[0], 0, 2, q);
        k = 5;
    } else {
        func_0018B020(p[0], p[1] == 1);
        k = p[1] == 1 ? 6 : 2;
    }
    func_0023BAE0(D_004C9528, k, 2);
}

//@ func_00187E20 0x187e20
static void func_00187E20(u16 *p) {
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
typedef struct {
    u8 pad[0x108];
    int f108, f10C;             /* 0x108 passed to func_0023BAE0 (func_00188120) */
    int f110, f114, f118, f11C, f120, f124;
    u8 pad128[0xC];
    int f134;                   /* 0x134 cleared by func_00188120 */
    u8 pad138[0x14];
    int f14C;
} ScMsgW;

/* batch 97: message for unit-base record p[0] (15 instead of 0x25 when a player is 0xD); returns
   early when the unit of that record is active but not live. Matched by: the cast view
   ((UBaseRec *)D_004C7850[0])[k] at the tail (the plain index loads the table pointer before the
   index math), the loop pointer initialised before the counter (`u = ..., j = 0`: the order of
   the two inits decides where `daddu t2, zero, zero` goes), s set after the loop (a `const s`
   at the top is set in the prologue), and the 1 of f14C reused for f118 (`one = 1; ... if
   (p[2] == 0) one = 0;` - the original's `bnez; daddu a0, zero, zero`) */
//@ func_00187F60 0x187f60
static void func_00187F60(u16 *p) {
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

void func_0030B0B0(ScPt8 *p, u8 *s);         /* tu_0030B0B0 */

/* batch 221: message p[0] (+1 when a player is 0xD, as in func_00187E20) formatted with the
   name of unit p[1] (or of player func_00186880(m)) and the word f1BA8[p[2]] in the order p[3]
   says; the point D_004CA8B0 is set from it and cleared */
//@ func_00188120 0x188120
static void func_00188120(u16 *p, u8 m) {
    u8 name[0x100];
    u8 fmt[0x100];
    ScMsgW *const s = (ScMsgW *)&D_004C90A0;
    u16 n = p[0];
    u8 *q;
    u32 i;
    ScNameId *nm;
    if (p[4] == 1) {
        u8 z = D_004CA8AC[0][5] != 0;
        if (z && (D_004E2DF0[0] == 0xD || D_004E2E38[0] == 0xD)) {
            n++;
        }
    }
    func_0023BE00(fmt, n);
    i = func_00185E40(p[1]);
    if (func_00185E20(i)) {
        i = func_00186880(m);
    }
    q = (u8 *)s + 8;
    {
        Unit88 *u = &D_004E5BE0.unit[i];
        nm = (ScNameId *)u->info;
    }
    if (nm) {
        int v;
        func_0019D020((char *)name, nm->a, nm->b);
        v = ((ScBlk *)&D_004C7840)->f1BA8[p[2]];
        switch (p[3]) {
        case 0:
            func_00120C98(q, fmt);
            break;
        case 1:
            func_00120820(q, (char *)fmt, name);
            break;
        case 2:
            func_00120820(q, (char *)fmt, v);
            break;
        case 3:
            func_00120820(q, (char *)fmt, name, v);
            break;
        case 4:
            func_00120820(q, (char *)fmt, v, name);
            break;
        default:
            func_00120C98(q, fmt);
            break;
        }
        s->f14C = 0;
        s->f134 = 0;
        func_0030B0B0(D_004CA8B0, q);
        D_004CA8B0[0].y = 0;
        D_004CA8B0[0].x = 0;
        func_0023BAE0(D_004C9528, s->f108, 0);
    }
}

//@ func_00188340 0x188340
static void func_00188340(u16 *p) {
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
static void func_00188420(u16 *p) {
    ScPt v;
    u8 out[0x18];
    v.x = 100.0f * (u32)p[0];
    v.y = 100.0f * (u32)p[1];
    func_001914B0(out, &v);
    func_00255E90(p[2], (QVec *)out);
}

//@ func_001884E0 0x1884e0
static void func_001884E0(u16 *p) {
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

typedef enum { SCB_FALSE, SCB_TRUE } ScBool;

/* Sends every active unit, and every battle entry, that stands inside the cell rectangle
   p[0]..p[3] on its way */
//@ func_00188660 0x188660
static void func_00188660(u16 *p) {
    ScPt8 pt;
    UnitCell d;
    UnitCell c;
    u32 x0;
    u32 z0;
    u32 x1;
    u32 z1;
    ScBe *e;
    Unit88 *u;
    u32 n;
    x0 = p[0];
    z0 = p[1];
    x1 = p[2];
    z1 = p[3];
    for (n = 2, u = &D_004E5BE0.unit[2]; n < 0x184; n++, u++) {
        int live = (u->flags & 1) && !(u->flags & 0xC40002);
        if (live && (u->flags & 0x20000)) {
            int found = 0;
            for (e = (ScBe *)&D_004E5BE0.e[u->f14]; e != NULL; e = e->f04) {
                func_00191510(&pt, &e->f14->f40);
                c.x = (int)pt.x / 1000;
                c.z = (int)pt.y / 1000;
                if (x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                d.x = c.x / 5;
                d.z = c.z / 5;
                func_001F9970((u8 *)&d, &c);
                pt.x = 500.0f + 1000.0f * (int)c.x;
                pt.y = 500.0f + 1000.0f * (int)c.z;
                func_001868B0(u, &pt, 1, u->f20);
            }
        }
    }
    for (n = 0, e = (ScBe *)&D_004E5BE0.e[0x7A]; n < 15; n++, e++) {
        if (e->fB8 & 1) {
            ScBool held = e->f0C != NULL;
            if (!held) {
                func_00191510(&pt, &e->f14->f40);
                c.x = (int)pt.x / 1000;
                c.z = (int)pt.y / 1000;
                if (c.x >= x0 && x1 >= c.x && c.z >= z0 && z1 >= c.z) {
                    if (e->fB8 & 0x60000) {
                        ScBool w = (e->fB8 & 0x20000) ? SCB_FALSE : SCB_TRUE;
                        func_001659F0(e->f14, &D_00484350[w].f40);
                    } else {
                        func_00181A00(e);
                    }
                }
            }
        }
    }
}

/* Sends the units and battle entries that stand on the 5000-unit cell (p[0], p[1]) to the cell
   (p[2], p[3]) */
//@ func_00188A20 0x188a20
static void func_00188A20(u16 *p) {
    UnitCell t;
    UnitCell d;
    UnitCell c;
    UnitCell o;
    ScPt8 pt;
    int key;
    ScBe *e;
    int found;
    u32 n;
    Unit88 *u;
    u = &D_004E5BE0.unit[2];
    n = 2;
    t.x = p[0];
    t.z = p[1];
    d.x = p[2];
    d.z = p[3];
    key = t.w;
    for (; n < 0x184; n++, u++) {
        int live = (u->flags & 1) && !(u->flags & 0xC40002);
        if (live) {
            if (u->flags & 0x20000) {
                found = 0;
                for (e = (ScBe *)&D_004E5BE0.e[u->f14]; e != NULL; e = e->f04) {
                    func_00191510(&pt, &e->f14->f90);
                    c.x = (int)pt.x / 5000;
                    c.z = (int)pt.y / 5000;
                    if (key == c.w) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    continue;
                }
            } else if (key != u->f40.w) {
                int hit = 0;
                if (key == *(u16 *)&u->f42) {
                    hit = 1;
                }
                c.x = u->pad48[0] / 5;
                c.z = u->pad48[1] / 5;
                if (key == c.w) {
                    hit = 1;
                }
                c.x = (int)u->f30[0] / 5000;
                c.z = (int)u->f30[1] / 5000;
                if (key == c.w) {
                    hit = 1;
                }
                if (hit) {
                    *(u64 *)u->f30 = *(u64 *)((u->flags & 0x20000) ? u->f30 : u->f28);
                    u->f84 |= 0x10;
                }
                continue;
            }
            func_001F9970((u8 *)&d, &o);
            pt.x = 500.0f + 1000.0f * (int)o.x;
            pt.y = 500.0f + 1000.0f * (int)o.z;
            func_001868B0(u, &pt, 1, u->f20);
        }
    }
    for (n = 0, e = (ScBe *)&D_004E5BE0.e[0x7A]; n < 15; n++, e++) {
        if (e->fB8 & 1) {
            ScBool held = e->f0C != NULL;
            if (!held) {
                func_00191510(&pt, &e->f14->f90);
                c.x = (int)pt.x / 5000;
                c.z = (int)pt.y / 5000;
                if (key == c.w) {
                    if (e->fB8 & 0x60000) {
                        ScBool w = (e->fB8 & 0x20000) ? SCB_FALSE : SCB_TRUE;
                        func_001659F0(e->f14, &D_00484350[w].f40);
                    } else {
                        func_00181A00(e);
                    }
                }
            }
        }
    }
}

//@ func_00188E60 0x188e60
static void func_00188E60(u16 *p) {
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

void func_001F61B0(u8 side, int a);     /* tu_001F5F00 */
void func_00220AA0(int k);              /* StgAmbient */
void func_002BA400(int a0, int a1);     /* ObjAction */
void func_002BB430(int i, int a1);      /* ObjAction */
void func_0018F430(void);               /* Field */
u32 func_00190F40(void);                /* tu_00190780.c */
void *func_001975B0(int i);             /* tu_00196E60: point i's position (a QVec) */
extern u8 D_004E2FBE[];                 /* .bss: the name id of each kind (ScenePreBattle.c) */
typedef struct { f32 x, z; } ScXZ;      /* func_00191510's world x / z pair */

/* command 0x1B's handler (p = the command + 1): p[0] picks the action. Case 6 drops a map point at
   each of the func_00190F40() - 2 positions func_001975B0(i), the same two map blocks as
   func_00182810. Batch 231: the original does not hoist the loop's invariant map addresses -
   opt_loop_invariants off - but keeps &D_0058E0B3 in s0 from the loop's guard on, so that address
   is a local set inside the guard (`i = 0; if (n != 0) { fl = ..; do {...} while (i < n); }`);
   the clamp `k > 2 ? k - 2 : 0` (branch form; `>= 3` gives the value form); the position copy
   is vu0CopyVector (lq / sq through a1 = &pos); case 0's second byte `(u8)p[2]` (lbu);
   `default: return;` (case 0's `b; ld ra`). */
#pragma push
#pragma opt_loop_invariants off
//@ func_00188EC0 0x188ec0
static void func_00188EC0(u16 *p) {
    switch (p[0]) {
    case 0:
        func_001F61B0(p[1], (u8)p[2]);
        break;
    case 1:
        D_004E2FBE[(s16)p[1]] = (s16)p[2];
        break;
    case 2:
        func_00220AA0(1);
        break;
    case 3: {
        int m;
        if (D_004E2DC0[0] != 2) {
            m = D_004E2DDC[0];
        } else {
            m = D_004E2DDC[D_004E2FA8[0] % 5];
        }
        switch (m) {
        case 0x14:
        case 3:
        case 6:
        case 0x10:
            func_002BA400(1, (s16)p[1]);
            break;
        case 0xE:
            func_002BA400(0, (s16)p[1]);
            break;
        }
        break;
    }
    case 4: {
        int m;
        if (D_004E2DC0[0] != 2) {
            m = D_004E2DDC[0];
        } else {
            m = D_004E2DDC[D_004E2FA8[0] % 5];
        }
        switch (m) {
        case 0x14: {
            int k = (s16)p[1];
            if (k > 0 && k < 3) {
                func_002BB430(D_004CA8AC[0][k + 0x2C], (s16)p[2]);
            }
            break;
        }
        case 0xC: {
            int k = (s16)p[1];
            if (k > 0 && k < 5) {
                func_002BB430(D_004CA8AC[0][k + 0x2C], (s16)p[2]);
            }
            break;
        }
        }
        break;
    }
    case 5:
        func_0018F430();
        break;
    case 6: {
        u32 k = func_00190F40();
        u32 n = k > 2 ? k - 2 : 0;
        u32 i;
        Flags16 *fl;
        i = 0;
        if (n != 0) {
            fl = &D_0058E0B3;
            do {
                QVec pos;
                ScXZ xz;
                vu0CopyVector(&pos, func_001975B0(i));
                func_00191510(&xz, &pos);
                {
                    ScMap *map = SC_MAP0;
                    ScMapEnt *e = SC_MAP0->pt;
                    f32 fx;
                    f32 fy;
                    ScMapEnt *best = NULL;
                    int j;
                    int m = 0xF0;
                    fy = xz.z;
                    fx = xz.x;
                    for (j = 0; j < 12; j++, e++) {
                        if (e->f0 == 0) {
                            best = e;
                            break;
                        }
                        if ((int)e->f0 < m) {
                            m = e->f0;
                            best = e;
                        }
                    }
                    if (best != NULL) {
                        best->f0 = 0xF0;
                        best->f10 = fx;
                        best->f14 = fy;
                        best->f4 = 0;
                        best->f8 = 0;
                        best->fC = 0;
                        if (D_0058DE23.b0) {
                            map->f280 = 0xF0;
                            func_00219AA0(0, 0);
                        } else if (map->f280 > 0) {
                            map->f280 = 0xF0;
                        }
                    }
                }
                {
                    ScMap *const map = &D_0058DE30;
                    ScMapEnt *e = map->pt;
                    f32 fx;
                    f32 fy;
                    ScMapEnt *best = NULL;
                    int j;
                    int m = 0xF0;
                    fy = xz.z;
                    fx = xz.x;
                    if (D_004E2F70[0] & 2) {
                        for (j = 0; j < 12; j++, e++) {
                            if (e->f0 == 0) {
                                best = e;
                                break;
                            }
                            if ((int)e->f0 < m) {
                                m = e->f0;
                                best = e;
                            }
                        }
                        if (best != NULL) {
                            best->f0 = 0xF0;
                            best->f10 = fx;
                            best->f14 = fy;
                            best->f4 = 0;
                            best->f8 = 0;
                            best->fC = 0;
                            if (fl->b0) {
                                map->f280 = 0xF0;
                                func_00219AA0(1, 0);
                            } else if (map->f280 > 0) {
                                map->f280 = 0xF0;
                            }
                        }
                    }
                }
                i++;
            } while (i < n);
        }
        break;
    }
    default:
        return;
    }
}
#pragma pop

//@ func_001892F0 0x1892f0
static void func_001892F0(u16 *p) {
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

//@ func_00189370 0x189370
static void func_00189370(u16 *p) {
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
static void func_00189410(u16 *p) {
    ((ScBlk *)&D_004C7840)->f1BA8[p[0]] = ((GameState *)&D_004DEAB0)->pl[p[1]].f04;
}

//@ func_00189450 0x189450
static void func_00189450(u16 *p) {
    if (D_004E2F70[0] & 0x4000000) {
        return;
    }
    if (func_0017C250() != 0x16 && func_0017C260() != 0x16) {
        func_0017C0C0();
        func_0017C0D0(p[0]);
    }
    D_004CA8C4[0] = p[0];
}

void func_001909B0(u8 *a, u8 *b, u32 mask, int on);             /* tu_00190780.c */
void func_00190B60(u8 *a, u8 *b, u8 k, int bits, int on);       /* tu_00190780.c */

/* sets or clears a flag in the stage cells of the rectangle p[3], p[4] */
//@ func_001894D0 0x1894d0
static void func_001894D0(u16 *p) {
    u8 a[2];
    u8 b[2];
    int on;
    int k;
    a[0] = p[3];
    a[1] = p[4];
    b[0] = p[5];
    b[1] = p[6];
    on = p[2] == 1;
    k = p[0];
    switch (k) {
    case 0:
        func_001909B0(a, b, 0x8000, on);
        break;
    case 1:
    case 2:
    case 3: {
        u8 c = p[1];
        if (k < 0 || k >= 8) {
            k = 8;
        }
        func_00190B60(a, b, c, 1 << k, on);
        break;
    }
    }
}

//@ func_00189590 0x189590
static void func_00189590(u16 *p) {
    f32 b;
    f32 a;
    u32 i = func_00185D60(p[0], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        u8 old = u->f7E;
        u8 k;
        u->f7E = p[1];
        k = u->f7E;
        if (u->flags & 0x20000) {
            ScBat *e;
            func_001F9230(old, &a);
            func_001F9230(k, &b);
            e = (ScBat *)&D_004E5BE0.e[u->f14];
            if (e->fB8 & 0x80) {
                ScLife *l = &e->f80;
                s16 c = b * (l->fC / a);
                s16 d = b * (l->fA / a);
                l->fA = MAX(SC_LIM1000(d), 1);
                l->fC = MAX(SC_LIM1000(c), 1);
                func_0025C870(e->f14, k);
            }
        }
    }
}

//@ func_00189740 0x189740
static void func_00189740(u16 *p) {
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
static void func_00189810(u16 *p) {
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

/* applies a value to an active officer, through the officer's group when p[3] is 0 and it has
   one, else directly */
//@ func_001898D0 0x1898d0
static void func_001898D0(u16 *p) {
    int i = func_00185E40(p[0]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (!(u->flags & 1) || (u->flags & 2) || (u->flags & 4)) {
            return;
        }
        if (u->flags & 0x30) {
            return;
        }
        if (p[3] == 0 && u->f10 < 0x70) {
            func_001DC140(&D_004E5BE0.grp[u->f10], p[1], p[2] == 1);
        } else {
            func_001F42B0(u, p[1], p[2] == 1);
        }
        return;
    }
}

//@ func_001899E0 0x1899e0
static void func_001899E0(u16 *p) {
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
            func_001F5F00(u, (u8)p[1]);
        }
    }
}

//@ func_00189AA0 0x189aa0
static void func_00189AA0(u16 *p) {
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
            func_001F5FA0(u, (u8)p[1]);
        }
    }
}

//@ func_00189B60 0x189b60
static void func_00189B60(u16 *p) {
    Sc4C7954 *const s = &D_004C7954;
    u8 *q = s->buf + *(u32 *)(s->buf + (p[0] + s->f8) * 4 + 0xC);
    *q &= ~3;
}

//@ func_00189BA0 0x189ba0
static void func_00189BA0(u16 *p) {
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
static void func_00189CB0(u16 *p) {
    u8 b[2];
    b[0] = p[0];
    b[1] = p[1];
    func_0018AF20(b);
}

//@ func_00189CE0 0x189ce0
static void func_00189CE0(u16 *p, u8 x) {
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
static void func_00189D90(u16 *p) {
    ScPt8 pt;
    int a = (u8)p[0];
    int b = (u8)p[1];
    pt.x = 1000.0f * a + 500.0f;
    pt.y = 1000.0f * b + 500.0f;
    func_00182810(&pt);
    *(u64 *)D_004CA8B0 = *(u64 *)&pt;
}

//@ func_00189E10 0x189e10
static void func_00189E10(u16 *p, u8 x) {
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

//@ func_00189F80 0x189f80
static void func_00189F80(u16 *p, int m) {
    ScPt8 pt;
    UnitCell d;
    UnitCell c;
    u32 i = func_00185D60(p[1], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (m) {
            d.x = p[2];
            d.z = p[3];
            c.x = d.x / 5;
            c.z = d.z / 5;
        } else {
            c.x = p[2];
            c.z = p[3];
            func_001F9970((u8 *)&c, &d);
        }
        pt.x = 500.0f + 1000.0f * (int)d.x;
        pt.y = 500.0f + 1000.0f * (int)d.z;
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC320(&D_004E5BE0.grp[u->f10], (u64 *)&pt, &c.w);
            return;
        }
        u->f38 = *(u64 *)&pt;
        u->f84 |= 0x10;
        u->f44 = c.w;
    }
}

//@ func_0018A120 0x18a120
static void func_0018A120(u16 *p, u8 x) {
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
static void func_0018A2A0(u16 *p) {
    u32 i = func_00185D60(p[1], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (p[0] == 0 && u->f10 < 0x70) {
            func_001DC640(&D_004E5BE0.grp[u->f10], (u8)p[2]);
        } else {
            func_001F6240(u, (u8)p[2]);
        }
    }
}

//@ func_0018A340 0x18a340
static void func_0018A340(u16 *p) {
    u32 i = func_00185D60(p[0], 1);
    if (i < 0x184) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (u->f10 < 0x70) {
            func_001DBA80(&D_004E5BE0.grp[u->f10], (s16)p[1], 1);
        }
    }
}

//@ func_0018A3D0 0x18a3d0
static void func_0018A3D0(u16 *p) {
    func_001DB920(p[0], (s16)p[1], 0);
}

//@ func_0018A400 0x18a400
static void func_0018A400(u16 *p) {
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
static void func_0018A490(u16 *p) {
    u8 c = D_004CA8AC[0][p[0] + 0x2C];
    if (c != 0xFF) {
        func_002BB340(c, (u8)p[1]);
    }
}

//@ func_0018A4D0 0x18a4d0
static void func_0018A4D0(u16 *p) {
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
static void func_0018A540(u16 *p) {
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

/* two command handlers (C above) */
static void func_00188660(u16 *p);
static void func_00188A20(u16 *p);
/* the command handlers still in asm */
static void func_001894D0(u16 *p);
static void func_001898D0(u16 *p);

/* runs one 0x10-byte u16 command: p[0] = the kind, the handler gets p + 1. The original
   tests the labels as a chain from the last one up (0xFF first): the cases in source order
   0 .. 0x2E, then the empty 0xFF (without it the compiler makes a jump table) */
//@ func_0018A5A0 0x18a5a0
static void func_0018A5A0(u16 *p, u8 a1, int a2) {
    switch (p[0]) {
    
    case 0x0:
        func_0018A540(p + 1);
        break;
    case 0x1:
        func_0018A4D0(p + 1);
        break;
    case 0x2:
        func_0018A490(p + 1);
        break;
    case 0x3:
        func_0018A400(p + 1);
        break;
    case 0x4:
        func_0018A3D0(p + 1);
        break;
    case 0x5:
        func_0018A340(p + 1);
        break;
    case 0x6:
        func_0018A2A0(p + 1);
        break;
    case 0x7:
        func_0018A120(p + 1, a1);
        break;
    case 0x8:
        func_00189F80(p + 1, 0);
        break;
    case 0x9:
        func_00189F80(p + 1, 1);
        break;
    case 0xA:
        func_00189E10(p + 1, a1);
        break;
    case 0xB:
        func_00189D90(p + 1);
        break;
    case 0xC:
        func_00189CE0(p + 1, a1);
        break;
    case 0xD:
        func_00189CB0(p + 1);
        break;
    case 0xE:
        func_00189BA0(p + 1);
        break;
    case 0xF:
        func_00189B60(p + 1);
        break;
    case 0x10:
        func_00189AA0(p + 1);
        break;
    case 0x11:
        func_001899E0(p + 1);
        break;
    case 0x12:
        func_001898D0(p + 1);
        break;
    case 0x13:
        func_00189810(p + 1);
        break;
    case 0x14:
        func_00189740(p + 1);
        break;
    case 0x15:
        func_00189590(p + 1);
        break;
    case 0x16:
        func_001894D0(p + 1);
        break;
    case 0x17:
        func_00189450(p + 1);
        break;
    case 0x18:
        func_00189410(p + 1);
        break;
    case 0x19:
        func_00189370(p + 1);
        break;
    case 0x1A:
        func_001892F0(p + 1);
        break;
    case 0x1B:
        func_00188EC0(p + 1);
        break;
    case 0x1C:
        func_00188E60(p + 1);
        break;
    case 0x1D:
        func_00188A20(p + 1);
        break;
    case 0x1E:
        func_00188660(p + 1);
        break;
    case 0x1F:
        func_001884E0(p + 1);
        break;
    case 0x20:
        func_00188420(p + 1);
        break;
    case 0x21:
        func_00188340(p + 1);
        break;
    case 0x22:
        func_00188120(p + 1, a1);
        break;
    case 0x23:
        func_00187F60(p + 1);
        break;
    case 0x24:
        func_00187E20(p + 1);
        break;
    case 0x25:
        func_00187C30(p + 1);
        break;
    case 0x26:
        func_00187B30(p + 1, a1);
        break;
    case 0x27:
        func_00187A60(p + 1);
        break;
    case 0x28:
        func_001876E0(p + 1, a2);
        break;
    case 0x29:
        func_00187670(p + 1);
        break;
    case 0x2A:
        func_00187540(p + 1);
        break;
    case 0x2B:
        func_00187490(p + 1, a1);
        break;
    case 0x2C:
        func_00187330(p + 1);
        break;
    case 0x2D:
        func_00187290(p + 1);
        break;
    case 0x2E:
        func_001871C0(p + 1);
        break;
    case 0xFF:
        break;
    }
}

/* func_0018AAF0..func_0018B130: batch 285 (study 294 Part D). The flag D_004E2F70 is read as the
 * member D_004DEAB0.f44C0 (re-read every pass after the map stores); the map pointers are locals
 * set before each clear; the -1 / < 16 tests as stored u8 compares; xyz0 / xyz1 through two u64 *. */
static inline void sc_map_clr(ScMap *m, u32 k) {
    int s;
    u64 *pa;
    u64 *pb;
    m->ent[k].f0 = 0;
    m->ent[k].f4 = 0;
    m->ent[k].f8 = 0;
    m->ent[k].fC = 0;
    m->ent[k].f10 = -1.0f;
    m->ent[k].f14 = -1.0f;
    m->ent[k].f18 = 0;
    pa = &m->buf[0]->r[k].s[0].a;
    pb = &m->buf[0]->r[k].s[0].b;
    for (s = 0; s < 3; s++) {
        *pa = 0;
        *pb = 0;
        pa += 10;
        pb += 10;
    }
    pa = &m->buf[1]->r[k].s[0].a;
    pb = &m->buf[1]->r[k].s[0].b;
    for (s = 0; s < 3; s++) {
        *pa = 0;
        *pb = 0;
        pa += 10;
        pb += 10;
    }
}

//@ func_0018AAF0 0x18aaf0
static void func_0018AAF0(ScEnts *d) {
    u32 j;
    ScMap *m0;
    ScMap *m1;
    u32 k;
    for (j = 0; j < 8; j++) {
        u8 ok = ~d->f1704[j] != 0;
        if (ok) {
            m0 = SC_MAP0;
            sc_map_clr(m0, d->f1704[j]);
            m1 = &D_0058DE30;
            k = d->f1704[j];
            if (D_004DEAB0.f44C0 & 2) {
                sc_map_clr(m1, k);
            }
            d->f1704[j] = -1;
        }
    }
}

//@ func_0018AC90 0x18ac90
static void func_0018AC90(ScEnts *d, ScEnt *e) {
    u32 i;
    u32 n = e->m;
    ScMap *m1;
    ScMap *m0;
    i = 0;
    if (n == 0) return;
    m1 = &D_0058DE30;
    m0 = SC_MAP0;
    for (; i < n; i++) {
        int k;
        ScMapEnt *q;
        int j;
        int m;
        ScMapEnt *q2;
        int j2;
        q = m1->ent;
        m = 0;
        if (!(D_004DEAB0.f44C0 & 2)) {
            k = 8;
        } else {
            k = 8;
            for (j = 0; j < 8; j++, q++) {
                int v = q->f0;
                if (v == 0) {
                    k = j;
                    break;
                }
                if (m < v) {
                    m = v;
                    k = j;
                }
            }
            m1->ent[k].f0 = 1;
        }
        d->f1704[i] = k;
        q2 = (ScMapEnt *)(D_0058DBA0 + 0x160);
        m = 0;
        k = 8;
        for (j2 = 0; j2 < 8; j2++, q2++) {
            int v = q2->f0;
            if (v == 0) {
                k = j2;
                break;
            }
            if (m < v) {
                m = v;
                k = j2;
            }
        }
        m0->ent[k].f0 = 1;
        d->f1704[i] = k;
    }
}

//@ func_0018ADD0 0x18add0
static void func_0018ADD0(ScEnts *d, u32 n) {
    u8 ok = d->f1724 < 16;
    if (ok) {
        func_0018AAF0(d);
    }
    d->f1724 = n;
    d->f1728 = 0;
    func_0018AC90(d, &d->e[n]);
}

//@ func_0018AE30 0x18ae30
static u32 func_0018AE30(ScEnts *d) {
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
static void func_0018AF20(u8 *b) {
    ScEnt *e = func_0018AEA0();
    ScPt *pt = &e->pt[e->n];
    pt->x = 500.0f + 1000.0f * (int)b[0];
    pt->y = 500.0f + 1000.0f * (int)b[1];
    if (e->n < 8) {
        e->n++;
    }
}

//@ func_0018AFB0 0x18afb0
static void func_0018AFB0(int i) {
    if (!(((Big4E5BE0 *)&D_004E5BE0)->unit[i].f84 & 0x4000)) {
        ScEnt *e = func_0018AEA0();
        e->f50[e->m] = i;
        if (e->m < 8) {
            e->m++;
        }
    }
}

//@ func_0018B020 0x18b020
static void func_0018B020(u8 id, int c) {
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
static void func_0018B0F0(u8 id, u8 *arg) {
    ScEnt *e = func_0018AEE0(id);
    if (e) {
        func_00120C98(e->f70, arg);
    }
}

//@ func_0018B130 0x18b130
static void func_0018B130(int id, int a1, int a2, u8 *a3) {
    ScEnt *e = func_0018AEA0();
    if (e) {
        e->f0 = 1;
        e->id = id;
        e->f2 = a1;
        e->fE = a2;
        e->f3 = 0;
        e->f4 = D_004E2FAC[0];
        func_00120C98(e->f70, a3);
        {
            ScEnts *const d = &D_004C7970;
            u32 n = d->f1700;
            if (n < 16) {
                d->f1700 = n + 1;
            }
            func_0018ADD0(d, n);
        }
    }
}

typedef struct {
    u64 hdr[4];                 /* 0x00 */
    u64 rgbaq;                  /* 0x20 */
    u64 uv0;                    /* 0x28 */
    u64 xyz0;                   /* 0x30 0 = free */
    u64 uv1;                    /* 0x38 */
    u64 xyz1;                   /* 0x40 */
    u64 pad48;
} ScQuad;                       /* 0x50 */
typedef struct {
    u8 pad[0xA630];
    ScQuad q[8];                /* 0xA630 (MiniMap.c MnBuf.fA630) */
} ScMapBufQ;
/* the map object with the fields of MiniMap.c MnMap this function reads */
typedef struct {
    u8 pad000[8];
    ScMapBufQ *buf[2];          /* 0x008 */
    ScMapEnt pt[12];            /* 0x010 */
    ScMapEnt ent[8];            /* 0x160 */
    f32 f240;                   /* 0x240 zoom */
    f32 f244;                   /* 0x244 = f240 / 500 */
    f32 f248, f24C;
    f32 f250;                   /* 0x250 screen x */
    f32 f254;                   /* 0x254 screen y */
    f32 f258, f25C;
    f32 f260;                   /* 0x260 player position */
    f32 f264;                   /* 0x264 */
    u8 pad268[0x283 - 0x268];
    u8 f283;                    /* 0x283 bit 0: on */
    u8 pad284[0x290 - 0x284];
} ScMapV;                       /* 0x290 */

static inline f32 sc_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* a blinking marker (15 x 15) at the map's screen point of (px, py) in the first free quad */
static inline void sc_spr(ScMapV *map, int j, f32 px, f32 py) {
    ScQuad *q = map->buf[SPR(int, 0x150)]->q;
    if ((D_004E2F70[0] & 2) || j != 1) {
        int k;
        f32 sx;
        f32 sy;
        f32 a;
        for (k = 0; k < 8; k++, q++) {
            if (q->xyz0 == 0) {
                break;
            }
        }
        if (map->f283 & 1) {
            f32 dx = px - map->f260;
            f32 dy = py - map->f264;
            f32 r = 50.0f / map->f244;
            if (r * r <= dx * dx + dy * dy) {
                return;
            }
        }
        sx = 0.0f + map->f250 + px * map->f244;
        sy = 0.0f + map->f254 - py * map->f244;
        a = 84.0f * sc_fabs(2.0f * (f32)(int)((u32)func_00102090() % 90) / 90.0f - 1.0f);
        q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 7.5f) * 16 + 0x7000, (int)(1.1666666f * ((f32)sy - 7.5f)) * 8 + 0x7900, 0xFFFB);
        q->xyz1 = SCE_GS_SET_XYZ((int)(7.5f + sx) * 16 + 0x7000, (int)(1.1666666f * (7.5f + (f32)sy)) * 8 + 0x7900, 0xFFFB);
        q->rgbaq = SCE_GS_SET_RGBAQ(0xDD, 0xDD, 0xDD, (u8)a, 0x3F800000);
    }
}

static inline void sc_markA(ScMapV *map, int j, u32 k, f32 px, f32 py, u32 side) {
    if ((D_004DEAB0.f44C0 & 2) || j != 1) {
        ScMapEnt *t = (ScMapEnt *)((u8 *)map + k * 0x1C + 0x160);
        if ((int)t->f0 > 0) {
            t->f10 = px;
            t->f14 = py;
            t->f18 = side;
        }
    }
}

static inline void sc_markB(ScMapV *map, int j, u32 k, f32 px, f32 py, u32 side) {
    if ((D_004DEAB0.f44C0 & 2) || j != 1) {
        ScMapEnt *t = (ScMapEnt *)((u8 *)map + k * 0x1C + 0x160);
        if ((int)t->f0 > 0) {
            t->f10 = px;
            t->f14 = py;
            t->f18 = side;
        }
    }
}

/* the per-frame update of the current record e of D_004C7970 (the 16 ScEnt records): its points
   pt[0..n) become blinking markers in the free quads of each mini map's packet buffer, its units
   f50[0..m) move the map's ent[k] markers or clear them when the unit is gone; the record is
   switched when e->f3 is set or after 120 frames */
//@ func_0018B1B0 0x18b1b0
static void func_0018B1B0(void) {
    ScEnts *d = (ScEnts *)&D_004C7970;
    ScEnt *e;
    ScMapV *map;
    int j;
    f32 x;
    f32 y;
    u8 ok = d->f1724 < 16;
    if (ok) {
        e = &d->e[d->f1724];
        if (e->f3 || (++d->f1728 >= 120 ? 1 : 0)) {
            u32 c = func_0018AE30(d);
            u8 ok2 = c < 16;
            if (!ok2) {
                func_0018AAF0(d);
                d->f1724 = 16;
                return;
            }
            func_0018ADD0(d, c);
            e = &d->e[c];
        }
        {
            u32 n = e->n;
            ScPt *pt = e->pt;
            u32 i;
            for (i = 0; i < n; i++, pt++) {
                func_001F8580((ScPt8 *)pt, &x, &y);
                map = (ScMapV *)D_0058DBA0;
                for (j = 0; j < 2; j++, map++) {
                    if (map->f283 & 1) {
                        sc_spr(map, j, pt->x, pt->y);
                    } else {
                        sc_spr(map, j, x, y);
                    }
                }
            }
        }
        {
            u32 n = e->m;
            u32 i;
            for (i = 0; i < n; i++) {
                u32 k = d->f1704[i];
                Unit88 *u = &D_004E5BE0.unit[e->f50[i]];
                if (sc_unit_ok(u) && !(u->flags & 4)) {
                    u32 side = u->f79;
                    ScPt8 *p = (u->flags & 0x20000) ? (ScPt8 *)u->f30 : (ScPt8 *)u->f28;
                    func_001F8580(p, &x, &y);
                    for (j = 0, map = (ScMapV *)D_0058DBA0; j < 2; j++, map++) {
                        if (map->f283 & 1) {
                            sc_markA(map, j, k, p->x, p->y, side);
                        } else {
                            sc_markB(map, j, k, x, y, side);
                        }
                    }
                } else {
                    u8 ok3 = ~k != 0;
                    if (ok3) {
                        ScMap *m0;
                        ScMap *m1;
                        m0 = SC_MAP0;
                        sc_map_clr(m0, k);
                        m1 = &D_0058DE30;
                        if (D_004E2F70[0] & 2) {
                            sc_map_clr(m1, k);
                        }
                        d->f1704[i] = -1;
                    }
                }
            }
        }
    }
}

//@ func_0018BA90 0x18ba90
static u8 *func_0018BA90(u8 *p) {
    func_00118E30(&D_004C7970, p, sizeof(ScEnts));
    return p + sizeof(ScEnts);
}

//@ func_0018BAD0 0x18bad0
static u8 *func_0018BAD0(u8 *p) {
    func_00118E30(p, &D_004C7970, sizeof(ScEnts));
    return p + sizeof(ScEnts);
}

//@ func_0018BB10 0x18bb10
static void func_0018BB10(void) {
}

//@ func_0018BB20 0x18bb20
static void func_0018BB20(void) {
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
