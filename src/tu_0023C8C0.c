/* tu_0023C8C0: 0x23C8C0-0x240BA0 (23 functions). An in-battle menu state, a sibling of
   StatePreBattle.c (the same pad / sound / camera-focus code): func_0023C8F0 sets the page,
   the page handlers take the player p (pad 0 or 4). func_002406C0 since batch 75; the twelve
   small functions since batch 125 (docs/notes/batch125.md); the ten larger ones (0x3F0-0xD00)
   are still asm. */

#include "common.h"
#include "types.h"          /* func_0034C130 (batch 75), SpbCam D_005F3BB0 / SpbObj D_005F3C70 / func_0034CC10 (batch 125), Mode39C894, Big4E5BE0 D_004E5BE0, pads, D_0039C4C0, func_001914B0 / func_001BF590 / func_00120820 / func_001B5390 / func_001B6660 */
#include "tu_0023C8C0.h"    /* this unit's functions other units call (batch 75) */
#include "tu_0017BFE0.h"    /* func_0017C020 / func_0017C150 */
#include "SeManager.h"      /* func_00244890, func_00244F10 */
#include "StateBattle.h"    /* func_001D9150 / func_001DA950 */
#include "Stage.h"          /* func_00194670 */
#include "vu0.h"

/* ---- types ---- */

/* a record of sc_ctrl.c's 0x4C7970 block (ScEnt, 0x170) as this unit reads it */
typedef struct {
    u8 pad00[0xC];
    u8 n;           /* 0x0C point count */
    u8 m;           /* 0x0D unit count */
    u8 pad0E[2];
    f32 pt[8][2];   /* 0x10 points */
    int f50[8];     /* 0x50 unit indices */
    u8 pad70[0x100];
} T23Ent; /* 0x170 */

/* sc_ctrl.c's ScEnts (D_004C7970) */
typedef struct {
    T23Ent e[16];   /* 0x0000 */
    u32 f1700;      /* 0x1700 */
} T23Ents;

/* the 0x110-byte records of the 0x4C9730 block (tu_0030B0B0, asm): a ring of 16 */
typedef struct {
    u8 pad00[8];
    f32 pt[2];      /* 0x08 */
    u8 pad10[0x100];
} T23Hist; /* 0x110 */

typedef struct {
    T23Hist r[16];  /* 0x0000 */
    u32 f1100;      /* 0x1100 */
    u32 f1104;      /* 0x1104 the newest record */
} T23Hists;

/* the two block pointers at 0x59AA44 */
typedef struct {
    T23Ents *ents;  /* 0x59AA44 = &D_004C7970 */
    T23Hists *hist; /* 0x59AA48 = &D_004C9730 */
} T23Ptrs;

/* ---- data ---- */

/* the unit's .bss (0x59A420-0x59AA90; separate objects, each reached with its own lui) */
extern T23Ptrs D_0059AA44[];
extern u8 D_0059AA4C[];         /* how many records back */
extern int D_0059AA54[];        /* page */
extern int D_0059AA58[];        /* page sub-state (2 / 4) */
extern int D_0059AA5C[];
extern u8 D_0059AA73[];         /* cursor 0 / 1 */
extern u8 D_0059AA7A[];         /* which block: 0 = history, 1 = sc_ctrl's records */
extern int D_0059AA7C[];
extern int D_0059AA84[];        /* [2] per player */
extern void *D_0039C6A0;        /* .sbss: the camera to restore */

/* other units */
extern T23Ents D_004C7970;      /* sc_ctrl.c (ScEnts) */
extern T23Hists D_004C9730;     /* tu_0030B0B0 (asm) */
extern char *const D_003890B8;  /* .rodata message pointers */
extern char *const D_003890D8;

/* ---- functions ---- */

void func_0023C8F0(int k);
void func_0023F180(void);

/* ---- helpers ---- */

/* request mode m unless one is pending (StateBattle.c's mode_req) */
static inline void t23_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

//@ func_0023C8C0 0x23c8c0
void func_0023C8C0(void) {
    T23Ptrs *const p = &D_0059AA44[0];
    p->hist = &D_004C9730;
    p->ents = &D_004C7970;
}

//@ func_0023C8F0 0x23c8f0
void func_0023C8F0(int k) {
    if (k == 0xB) {
        D_0059AA54[0] = k;
        D_0059AA58[0] = 4;
        func_001BF590(0, 6, 0x80);
    }
    if (k == 0xC) {
        func_001BF590(0, 6, 8);
        if (func_0017C020()) {
            func_0017C150();
        }
        D_0059AA54[0] = k;
        D_0059AA58[0] = 4;
    } else {
        D_0059AA54[0] = k;
        D_0059AA58[0] = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023C9A0);

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023D6A0);

//@ func_0023DCA0 0x23dca0
void func_0023DCA0(int k) {
    if (D_004E2F70[0] & 2) {
        if (D_0059AA84[(k + 1) % 2]) {
            t23_mode_req(7);
            func_0023C8F0(0xB);
            if (func_0017C020()) {
                func_0017C150();
            }
        } else if (!D_0059AA84[k]) {
            D_0059AA84[k] = 1;
        }
    } else {
        t23_mode_req(7);
        func_0023C8F0(0xB);
        if (func_0017C020()) {
            func_0017C150();
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023DDD0);

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023E200);

//@ func_0023E660 0x23e660
void func_0023E660(int p) {
    int trig;
    int rep;

    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    } else if (trig & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(8);
    }
}

//@ func_0023E790 0x23e790
void func_0023E790(int p) {
    char buf[0x100];
    int k;
    int trig;
    int rep;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (trig & 0x40) {
        if (D_0059AA73[0] == 0) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820((u8 *)buf, D_003890B8);
            func_001B5390(1, (u8 *)buf, 1);
            func_001B6660(1, k);
            D_0059AA5C[0] = 1;
        } else if (D_0059AA73[0] == 1) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820((u8 *)buf, D_003890D8);
            func_001B5390(1, (u8 *)buf, 1);
            func_001B6660(1, k);
            D_0059AA5C[0] = 2;
        }
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA73[0] = (D_0059AA73[0] + 1) % 2;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA73[0] = (D_0059AA73[0] + 1) % 2;
    }
}

//@ func_0023EA10 0x23ea10
void func_0023EA10(int p) {
    int k;
    int t;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    t = padn_trig(k);
    if (!(t & 0x40) && (t & 0x10)) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    }
    func_0034CC10(k);
}

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023EB00);

//@ func_0023EF90 0x23ef90
void func_0023EF90(int p) {
    int trig;
    int rep;

    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
    }
    if (!(trig & 0x40) && (trig & 0x10)) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    }
}

//@ func_0023F090 0x23f090
void func_0023F090(int p) {
    int trig;

    if (p == 0) {
        trig = pad_trig();
    } else if (p == 1) {
        trig = pad1_trig();
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    }
}

//@ func_0023F180 0x23f180
void func_0023F180(void) {
    QVec w;
    QVec v;
    u8 *p = func_00194670();
    SpbObj *const o = &D_005F3C70;
    SpbCam *const s = &D_005F3BB0;

    vu0AddVector(&v, p, p + 0x10);
    vu0ScaleVector(&v, &v, 0.5f);
    vu0CopyVector(&w, &v);
    s->f38 = 0xF;
    s->f34 = 0;
    s->f00 = o->f1D0;
    D_0059AA7C[0] = 1;
    s->f10 = w;
}

//@ func_0023F220 0x23f220
void func_0023F220(void) {
    SpbObj *const o = &D_005F3C70;
    SpbCam *const s = &D_005F3BB0;
    QVec v;
    f32 *pt;
    int found = 1;

    switch (D_0059AA7A[0]) {
    case 1: {
        T23Ent *e = &D_004C7970.e[D_0059AA44[0].ents->f1700 - D_0059AA4C[0] - 1];
        if (e->n > 0) {
            pt = e->pt[e->n - 1];
        } else if (e->m > 0) {
            int i = e->m - 1;   /* an index local: the -1 stays its own addiu */
            Unit88 *u = &D_004E5BE0.unit[e->f50[i]];
            pt = (u->flags & 0x20000) ? u->f30 : u->f28;
        } else {
            found = 0;
        }
        break;
    }
    case 0: {
        T23Hists *h = D_0059AA44[0].hist;
        pt = h->r[(h->f1104 - D_0059AA4C[0] + 0xF) & 0xF].pt;
        break;
    }
    }
    if (found) {
        if (pt[0] <= 0.0f && pt[1] <= 0.0f) {
            func_0023F180();
        } else {
            func_001914B0(&v, pt);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_0059AA7C[0] = 1;
            s->f10 = v;
        }
    } else {
        func_0023F180();
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023F3F0);

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023F910);

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_0023FD00);

//@ func_002401F0 0x2401f0
void func_002401F0(void) {
    D_0039C4C0 = D_0039C6A0;
    D_004E2F70[0] &= ~0x20000;
    func_00244F10(1);
}

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_00240230);

//@ func_002406C0 0x2406c0
void func_002406C0(void) {
    func_0034C130();
}

INCLUDE_ASM("asm/nonmatchings/tu_0023C8C0", func_002406E0);

//@ func_00240B70 0x240b70
void func_00240B70(void) {
    func_001D9150();
    func_001DA950();
}
