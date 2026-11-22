#include "common.h"
#include "linkdata.h"   /* func_00102E90, func_001026A0 */
#include "types.h"      /* D_004E2F70, D_004E2F7C, GameState D_004DEAB0, Big4E5BE0 D_004E5BE0, func_00118E30 */
#include "sc_ubase.h"   /* func_0019A710, func_0019A730 */
#include "sc_sysmsg.h"  /* func_002486C0, func_002486E0 */
#include "ObjAction.h"  /* func_002BB340 */

/* sc_ctrl.c - 0x181EC0-0x18BC80 (130 functions). Batch 31: the first C functions; see
 * docs/notes/batch31.md. Script command handlers take a u16 argument array. */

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
    int pad[7];
} Sc4C794C;
extern Sc4C794C D_004C794C;

/* 0x4C7954 (.bss): a loaded table; buf + 0xC is an offset table */
typedef struct {
    u8 *buf;                    /* 0x00 */
    int f4;                     /* 0x04 */
    int f8;                     /* 0x08 base index into the offset table */
    int fC;                     /* 0x0C */
    void *f10;                  /* 0x10 buffer (freed by func_00186420) */
    void *f14;                  /* 0x14 buffer (freed by func_00186420) */
    u8 pad18[4];
} Sc4C7954;                     /* up to D_004C7970 */
extern Sc4C7954 D_004C7954;

/* 0x4C7970 (.bss): 16 records of 0x170 + a count / index word; saved / loaded as one
 * block (func_0018BA90 / func_0018BAD0). func_0018ADD0 / func_0018AE30 take a pointer to
 * a block of this layout. */
typedef struct {
    f32 x, y;
} ScPt;
typedef struct {
    u8 f0;                      /* 0x00 */
    u8 id;                      /* 0x01 */
    u8 f2;                      /* 0x02 */
    u8 f3;                      /* 0x03 0 = free (func_0018AE30) */
    u8 pad04[8];
    u8 n;                       /* 0x0C pt count, at most 8 */
    u8 m;                       /* 0x0D f50 count, at most 8 */
    u8 pad0E[2];
    ScPt pt[8];                 /* 0x10 */
    int f50[8];                 /* 0x50 unit indices (func_0018AFB0) */
    u8 f70[0x100];              /* 0x70 passed to func_00120C98 */
} ScEnt;                        /* 0x170 */
typedef struct {
    ScEnt e[16];                /* 0x0000 */
    u32 f1700;                  /* 0x1700 index of the current record (func_0018AEA0) /
                                   record count (func_0018AE30) */
    u8 pad1704[0x20];
    u32 f1724;                  /* 0x1724 */
    u32 f1728;                  /* 0x1728 */
    u8 pad172C[4];
} ScEnts;                       /* 0x1730 */
extern ScEnts D_004C7970;

/* 0x4C9428 (.bss): 64 colours; 0x4C9528 / 0x4C952C: two more (3 bytes + 0) */
typedef struct {
    u8 r, g, b, a;
} ScCol;
extern ScCol D_004C9428[64];
extern u8 D_004C9528[];
extern u8 D_004C952C[];
extern u8 *D_004CA8AC[];        /* .bss pointer, byte table at +0x2C (7 units) */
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

//@ func_00181EC0 0x181ec0
void func_00181EC0(void) {
    D_004E2F70[0] |= 0x4000000;
    D_004E2F80[0] = 3;
    func_001F5D00(1);
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00181F00);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00181F90);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182190);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182270);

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
        D_004C9428[i].r = 0;
        D_004C9428[i].a = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182770);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001833B0);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184EA0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184F10);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185000);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185E40);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185EE0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185F60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186000);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186220);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186320);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001870F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001871C0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187290);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187330);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187490);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187540);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187670);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001892F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189370);

//@ func_00189410 0x189410
void func_00189410(u16 *p) {
    ((ScBlk *)&D_004C7840)->f1BA8[p[0]] = ((GameState *)&D_004DEAB0)->pl[p[1]].f04;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189450);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001894D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189590);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189740);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189810);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001898D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001899E0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189AA0);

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

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189D90);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189E10);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189F80);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A120);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A2A0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A340);

//@ func_0018A3D0 0x18a3d0
void func_0018A3D0(u16 *p) {
    func_001DB920(p[0], (s16)p[1], 0);
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A400);

//@ func_0018A490 0x18a490
void func_0018A490(u16 *p) {
    u8 c = D_004CA8AC[0][p[0] + 0x2C];
    if (c != 0xFF) {
        func_002BB340(c, (u8)p[1]);
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A4D0);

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
