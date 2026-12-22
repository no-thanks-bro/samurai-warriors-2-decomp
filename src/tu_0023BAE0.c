/* tu_0023BAE0: written from scratch as a staging file (batch 258). The file map's row
   tu_0023BAE0_gs (0x23BAE0-0x23C8C0, 10 functions), between src/DistantView.c and
   src/tu_0023C8C0.c. Boundary: docs/notes/batch258.md, "Unit boundary: tu_0023BAE0".

   Not GS code and not DistantView.c's tail: the scenario message window of the battle
   map. sc_ctrl.c (and tu_00245B90's event commands, tu_00343F40) fill the message block
   D_004C90A0 (the text, its voice, the speaker) and call func_0023BAE0, which starts the
   voice (SeManager.c) and opens the window (func_0023C070: tu_001B5390's window slots 2 / 3
   / 4 laid out by the message kind); func_0023BE50 closes it per frame. func_0023BC70
   copies one message out of the two message tables (func_0023C870 sets them): two digits
   (kind, layout), then Shift-JIS text with '\' = new line and '@' + a number = the voice.

   Data used (all extern):
     .bss  D_004C90A0 the message block (T23BMsg; the file map puts it in sc_ctrl.c's .bss
           row 0x4C7848-0x4CA8D0), its flag bytes D_004C9528 / D_004C952C (block + 0x488 /
           + 0x48C, sc_ctrl.c's labels)
           tu_001B5390's window block D_004E3090: the slots E3090(k) (types.h), the
           sub-records of slot 2 (D_004E5600), slot 3 (D_004E4D30) and slot 4 (D_004E5030,
           D_004E55F8, D_004E55FC), the layout flag D_004E5BD8 - declared here by their
           splat labels (tu_001B5390.c reads them as members of its T1B5Work)
           the volume bytes D_004E18F2 / D_004E18F3, the unit-base table D_004C7850 */

#include "common.h"
#include "types.h"          /* E3090 (D_004E3090), D_004E18F3, func_00120C98 (string copy) */
#include "linkdata.h"       /* func_00102930 (read status) */
#include "font.h"           /* func_001475B0 (lay out a text) */
#include "SeManager.h"      /* func_00245070 (u8 volume) */
#include "tu_0017BFE0.h"    /* func_0017C2C0 (u8 volume) */
#include "sc_ubase.h"       /* D_004C7850 */
#include "tu_0023BAE0.h"     /* the nine prototypes other units call (batch 253) */

/* ---- types ---- */

/* a message table: a count, then the offset of each message from the table's start */
typedef struct {
    u32 n;                  /* 0x0 */
    u32 off[1];             /* 0x4 */
} T23BTbl;

/* the message block D_004C90A0 (sc_ctrl.c's Sc4C90A0 / ScMsgW, tu_00343F40.c's T343Msg) */
typedef struct {
    T23BTbl *f0;            /* 0x000 table of func_0023BE00 */
    T23BTbl *f4;            /* 0x004 table of func_0023BDB0 */
    u8 text[0x100];         /* 0x008 */
    int f108;               /* 0x108 first digit of the message */
    int f10C;               /* 0x10C second digit: the frame of kind 0 */
    int f110;               /* 0x110 voice (-1 = none) */
    int f114;               /* 0x114 unit-base record of the speaker */
    int f118;               /* 0x118 side of the portrait */
    int f11C;               /* 0x11C portrait */
    int f120;               /* 0x120 portrait bank */
    int f124;               /* 0x124 */
    int f128;               /* 0x128 */
    u16 f12C;               /* 0x12C */
    u16 f12E;               /* 0x12E */
    int f130;               /* 0x130 */
    int f134;               /* 0x134 */
    f32 f138;               /* 0x138 */
    f32 f13C;               /* 0x13C */
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    int f148;               /* 0x148 the window slot shown */
    int f14C;               /* 0x14C kind: 0 plain, 1 portrait, 2 event, 3 slot 3 */
} T23BMsg;

/* slot 2's sub-record (tu_001B5390.c's T1B5Sub) */
typedef struct {
    u8 f0;                  /* 0x0 frame */
    u8 f1;                  /* 0x1 layout */
    u8 f2;
    u8 f3;
} T23BS2;

/* slot 3's sub-record (tu_001B5390.c's T1B5Sub3) */
typedef struct {
    u8 pad000[0x2E0];
    f32 f2E0;               /* 0x2E0 */
    f32 f2E4;               /* 0x2E4 */
    u16 f2E8;               /* 0x2E8 */
    u16 f2EA;               /* 0x2EA */
    u8 f2EC;                /* 0x2EC */
    u8 f2ED;                /* 0x2ED */
    u8 f2EE;                /* 0x2EE */
    u8 f2EF;                /* 0x2EF */
    u8 f2F0;                /* 0x2F0 */
} T23BS3;

/* slot 4's sub-record (tu_001B5390.c's T1B5Sub4) up to its glyph pair D_004E55F8 */
typedef struct {
    u8 pad000[0x5C0];
    u16 f5C0;               /* 0x5C0 name, left */
    u16 f5C2;
    u16 f5C4;               /* 0x5C4 name, right */
    u16 f5C6;
} T23BS4;

/* a unit-base record (sc_ubase.h's UBaseRec) as read here */
typedef struct {
    u16 f0;                 /* 0x0 name id */
    u16 f2;                 /* 0x2 */
    u8 pad04[0x2C - 4];
} T23BUb;

typedef enum { T23B_FALSE, T23B_TRUE } T23BBool;

extern T23BMsg D_004C90A0;
extern u8 D_004C9528[];         /* the flags of the message (sc_ctrl.c) */
extern u8 D_004C952C[];         /* the flags of slot 3 (sc_ctrl.c) */
extern T23BS2 D_004E5600[];       /* (incomplete: not $gp) */
extern T23BS3 D_004E4D30;
extern T23BS4 D_004E5030;
extern u16 D_004E55F8[];       /* slot 4's portraits (bit 15 = none) */
extern u8 D_004E55FC[];         /* slot 4's side */
extern u8 D_004E5BD8[];         /* the layout flag (tu_001B5390.c) */

/* ---- other units' functions ---- */

int func_0011BAC8(const char *s);           /* atoi (libgraph_0011BA98 row, gcc) */
int func_0019CDF0(int a);                   /* tu_0019CBE0.c */
void func_001B5390(int i, u8 *s, int lay);  /* tu_001B5390.c */
void func_001B5750(int i, int x, int y, int z);
void func_001B5780(int i, int w, int h);
void func_001B57B0(int i, int t, int b, int l, int r);
void func_001B6640(int i);
void func_001B6810(int i);
void func_001B68B0(int i);
int func_00244360(int id);                  /* SeManager.c */
int func_002443C0(int id);
int func_00244430(int id);
int func_00244490(int id);

/* ---- prototypes ---- */

/* the others: include/tu_0023BAE0.h (batch 253); this one takes the unit's view of the
   message block, so each caller keeps its own copy */
void func_0023BC70(T23BMsg *m, u8 *out, u8 *src);

/* ---- functions ---- */

/* start voice id of kind mode and open the window (flags bit 3), or mark it waiting for
   the voice (bit 5) */
//@ func_0023BAE0 0x23BAE0
void func_0023BAE0(u8 *flags, int id, int mode)
{
    int ok;

    switch (mode) {
    case 1:
        if (id >= 0) {
            ok = func_002443C0(id);
            D_004C90A0.f110 = id;
            func_0017C2C0(D_004E18F2[0] * 3 / 4);
            func_00245070(D_004E18F3[0] * 4 / 5);
        } else {
            ok = 0;
        }
        break;
    case 0:
        switch (id) {
        case 0:
            id = 3;
            break;
        case 1:
            id = 0;
            break;
        case 2:
            id = 1;
            break;
        case 3:
            id = 2;
            break;
        default:
            id = 3;
            break;
        }
        ok = func_00244490(id);
        D_004C90A0.f110 = id;
        break;
    case 2:
        ok = func_00244490(id);
        D_004C90A0.f110 = id;
        break;
    case 3:
        ok = 0;
        break;
    default:
        ok = 0;
        break;
    }
    if (ok) {
        *flags |= 0x20;
    } else {
        func_0023C070(0);
        *flags |= 8;
    }
}

/* copy message src into out: kind / layout digits, '\' = new line, '@' = the voice */
//@ func_0023BC70 0x23BC70
void func_0023BC70(T23BMsg *m, u8 *out, u8 *src)
{
    u8 buf[0x100];
    u8 *p;
    int c;

    if (src[0] == 0) {
        *out = 0;
        return;
    }
    m->f108 = src[0] - '0';
    m->f10C = src[1] - '0';
    m->f110 = -1;
    func_00120C98(buf, src + 2);
    for (p = buf; (c = *p) != 0;) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || (c >= 0xFA && c <= 0xFC)) {
            out[0] = c;
            out[1] = p[1];
            p += 2;
            out += 2;
        } else if (c == '\\') {
            *out = '\n';
            p += 2;
            out += 1;
        } else if (c == '@') {
            *p = 0;
            m->f110 = func_0011BAC8((char *)p + 1) - 1;
            break;
        } else {
            *out = c;
            p += 1;
            out += 1;
        }
    }
    *out = 0;
}

//@ func_0023BDB0 0x23BDB0
void func_0023BDB0(u8 *out, int k)
{
    T23BMsg *const m = &D_004C90A0;
    T23BTbl *t = m->f4;
    u32 *o = t->off;

    if (k < t->n) {
        func_0023BC70(m, out, (u8 *)t + o[k]);
    }
}

//@ func_0023BE00 0x23BE00
void func_0023BE00(u8 *out, int k)
{
    T23BMsg *const m = &D_004C90A0;
    T23BTbl *t = m->f0;
    u32 *o = t->off;

    if (k < t->n) {
        func_0023BC70(m, out, (u8 *)t + o[k]);
    }
}

/* per frame: open the window once the voice is loaded, close it when its slot is done */
//@ func_0023BE50 0x23BE50
void func_0023BE50(void)
{
    u8 *const f = D_004C9528;

    if (f[0] & 0x20) {
        if (func_00102930(0)) {
            f[0] &= ~0x20;
            func_0023C070(1);
            f[0] |= 8;
        }
    } else if (f[0] & 8) {
        T23BMsg *const m = &D_004C90A0;
        int k = m->f148;

        if (k == 2) {
            if (E3090(k).f11F == 3) {
                func_001B6810(k);
                f[0] &= ~8;
            } else if (E3090(k).f11F == 0) {
                f[0] &= ~8;
            }
        } else if (m->f124 == 0) {
            if (E3090(k).f11F == 0) {
                f[0] &= ~8;
                D_004E55F8[1] |= 0x8000;
                D_004E55F8[0] |= 0x8000;
                func_0017C2C0(D_004E18F2[0]);
                func_00245070(D_004E18F3[0]);
            }
        } else {
            int st = E3090(k).f11F;
            T23BBool busy;

            if (st == 0 || st == 1 || st == 8 || st == 3) {
                busy = T23B_FALSE;
            } else {
                busy = T23B_TRUE;
            }
            if (!busy) {
                f[0] &= ~8;
            }
        }
    }
    {
        u8 *const g = D_004C952C;

        if ((g[0] & 8) && E3090(3).f11F == 3) {
            func_001B6810(3);
            g[0] &= ~8;
        }
    }
}

/* set slot 2's layout (0 one frame, 1 / 2 the event frames) and place it (two: the text has
   two lines) */
static inline void t23b_open(int lay, int two)
{
    T23BS2 *const s = D_004E5600;

    s->f1 = lay;
    if (s->f1 == 0) {
        func_001B57B0(2, 6, 2, 16, 16);
        if (D_004E5BD8[0] == 1) {
            func_001B5750(2, 0, 0xCC, 0);
        } else {
            func_001B5750(2, 0, 0x120, 0);
        }
        func_001B5780(2, 0x200, -1);
    } else if (s->f1 == 1 || s->f1 == 2) {
        int h;

        func_001B57B0(2, 4, 4, 10, 10);
        h = 0x1C;
        if (D_004E5BD8[0] == 1) {
            int y = 0xB4;

            if (two) {
                y -= 0x1A;
                h += 0x18;
            }
            func_001B5750(2, -14, y, 0);
        } else {
            int y = 0x100;

            if (two) {
                y -= 0x1A;
                h += 0x18;
            }
            func_001B5750(2, -14, y, 0);
        }
        func_001B5780(2, 0x21C, h);
    } else {
        func_001B57B0(2, 6, 2, 16, 16);
        if (D_004E5BD8[0] == 1) {
            func_001B5750(2, 0, 0xCC, 0);
        } else {
            func_001B5750(2, 0, 0x120, 0);
        }
        func_001B5780(2, 0x200, -1);
    }
}

/* opens the message window of D_004C90A0's kind (0 plain, 1 portrait, 2 event, 3 slot 3), lays
   its text out and shows its slot; play = start its voice */
//@ func_0023C070 0x23c070
void func_0023C070(int play)
{
    u8 buf[0x100];
    int id;
    T23BMsg *const m = &D_004C90A0;
    int skip = 0;
    int slot = 3;

    switch (m->f14C) {
    case 0:
        switch (m->f10C) {
        case 0:
            D_004E5600[0].f0 = 3;
            break;
        case 1:
            D_004E5600[0].f0 = 0;
            break;
        case 2:
            D_004E5600[0].f0 = 1;
            break;
        case 3:
            D_004E5600[0].f0 = 2;
            break;
        default:
            D_004E5600[0].f0 = 3;
            break;
        }
        t23b_open(0, 0);
        D_004E5600[0].f3 = m->f134;
        slot = 2;
        if (play) {
            id = m->f110;
            func_00244430(id);
        }
        break;
    case 2: {
        int two;
        int i;

        id = m->f110;
        func_001475B0(m->text, buf, 0x154, NULL, NULL);
        two = 0;
        for (i = 0; buf[i] != 0; i++) {
            if (buf[i] == '\n') {
                two = 1;
                break;
            }
        }
        if (id == 6) {
            t23b_open(2, two);
        } else {
            t23b_open(1, two);
        }
        slot = 2;
        if (play) {
            func_00244430(id);
        }
        break;
    }
    case 1: {
        int side = m->f118;
        T23BUb *u;
        u16 name;
        u16 w;

        D_004E55FC[0] = side;
        u = &((T23BUb *)D_004C7850[0])[m->f114];
        name = func_0019CDF0(u->f0);
        w = u->f2;
        if (side == 0) {
            T23BS4 *const s4 = &D_004E5030;
            u16 *const pf = &D_004E55F8[0];

            s4->f5C0 = w;
            s4->f5C2 = name;
            *pf = m->f11C + (m->f120 << 8);
            *pf &= 0x7FFF;
        } else {
            T23BS4 *const s4 = &D_004E5030;
            u16 *const pf = &D_004E55F8[1];

            s4->f5C4 = w;
            s4->f5C6 = name;
            *pf = m->f11C + (m->f120 << 8);
            *pf &= 0x7FFF;
        }
        slot = 4;
        if (play) {
            id = m->f110;
            if (id >= 0) {
                func_00244360(id);
            }
        }
        break;
    }
    case 3: {
        T23BS3 *const s3 = &D_004E4D30;

        s3->f2EA = m->f12E;
        s3->f2E8 = m->f12C;
        D_004E4D30.f2EC = m->f11C;
        s3->f2EE = m->f130;
        s3->f2ED = m->f128;
        D_004E4D30.f2F0 = m->f140;
        D_004E4D30.f2EF = m->f144 / 50;
        s3->f2E4 = m->f13C;
        s3->f2E0 = m->f138;
        skip = 1;
        break;
    }
    default:
        return;
    }
    if (skip) {
        func_001B6640(slot);
        func_001B68B0(slot);
    } else {
        if (m->f14C != 2) {
            func_001475B0(m->text, buf, 0x154, NULL, NULL);
        }
        func_001B5390(slot, buf, 0);
        func_001B6640(slot);
        func_001B68B0(slot);
        m->f148 = slot;
    }
}

//@ func_0023C860 0x23C860
void func_0023C860(void)
{
}

//@ func_0023C870 0x23C870
void func_0023C870(u8 *a, u8 *b)
{
    T23BMsg *const m = &D_004C90A0;

    m->f0 = (T23BTbl *)a;
    m->f4 = (T23BTbl *)b;
}

//@ func_0023C890 0x23C890
void func_0023C890(void)
{
}

//@ func_0023C8A0 0x23C8A0
void func_0023C8A0(void)
{
    T23BMsg *const m = &D_004C90A0;

    m->f12C = 0;
    m->f12E = 0;
    m->f140 = 0;
    m->f144 = 0;
}
