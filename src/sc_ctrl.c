#include "common.h"
#include "linkdata.h"   /* func_00102E90, func_001026A0 */
#include "types.h"      /* D_004E2F70, D_004E2F7C, GameState D_004DEAB0, Big4E5BE0 D_004E5BE0, func_00118E30 */
#include "sc_ubase.h"   /* func_0019A710, func_0019A730 */
#include "sc_sysmsg.h"  /* func_002486C0, func_002486E0 */
#include "ObjAction.h"  /* func_002BB340 */
#include "macros.h"     /* MAX */
#include "tu_0017BFE0.h" /* func_0017C0C0, func_0017C150, func_0017C250 */
#include "Field.h"      /* func_0018FB90, func_0018FF00 */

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
    u8 pad0004[0x1AE8 - 0x4];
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
    u8 pad08[4];
    u8 n;                       /* 0x0C pt count, at most 8 */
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
    u8 pad010[0x160 - 0x10];
    ScMapEnt ent[8];            /* 0x160 */
    u8 pad240[0x290 - 0x240];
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
extern u8 D_004E186E[];         /* .bss bit array (func_00187290) */
extern u32 D_004E2FAC[];        /* game state word (func_0018B130) */
extern int D_004E2F80[];        /* game state word next to D_004E2F70 (9 units) */
extern char D_00377220[];       /* "sc_ctrl.c", also used by the asm 0x183A20 / 0x185AC0 */

int func_002481A0(u8 *p);
void func_00120C98(void *dst, int arg);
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
void func_0018A5A0(u16 *p, int a1, int a2);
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
void func_002A8900(int a);
void func_002A8980(int a, int b);
void func_002A8A20(int a);
u32 func_00185D60(u32 id, int a);
void func_001DBA80(Rec6C *g, int a, int b);
void func_001DC640(Rec6C *g, int a);
void func_001F6240(Unit88 *u, u8 a);

/* scratchpad word (defined locally, as in Bullet.c / Field.c / MotionManager.c) */
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182090);

//@ func_00182130 0x182130
static void func_00182130(u8 *d, u8 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = 0;
}

//@ func_00182150 0x182150
void func_00182150(u8 *c, int sel) {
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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182380);

//@ func_00182500 0x182500
void func_00182500(int a) {
    if (a && (D_004E2F80[0] == 1 || D_004E2F80[0] == 2)) {
        return;
    }
    func_0023BE50();
    func_00182380();
    func_00182270();
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182550);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001829C0);

//@ func_00182B50 0x182b50
int func_00182B50(int x) {
    if (D_004E2F70[0] & 2) {
        x <<= 1;
    }
    return x;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182B70);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182BE0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183090);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183200);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001832F0);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183440);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183550);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001838F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183A20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183D70);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183F40);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184750);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184F10);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185080);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001851C0);

//@ func_00185A80 0x185a80
void func_00185A80(void) {
    if (D_004E2F7C[0] == 1) {
        func_00185080();
    } else {
        func_001851C0();
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185AC0);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185D60);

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
        u32 a = p[1];
        for (i = 0; i < n; i++, c += 8) {
            func_0018A5A0(c, a, x);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185F60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186000);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186130);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186B80);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186C50);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186E20);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187330);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187490);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187540);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187A60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187B30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187C30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187E20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187F60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188120);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188340);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188420);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001884E0);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189740);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189810);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189BA0);

//@ func_00189CB0 0x189cb0
void func_00189CB0(u16 *p) {
    u8 b[2];
    b[0] = p[0];
    b[1] = p[1];
    func_0018AF20(b);
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189CE0);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189E10);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189F80);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A120);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018B020);

//@ func_0018B0F0 0x18b0f0
void func_0018B0F0(u8 id, int arg) {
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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018BB20);
