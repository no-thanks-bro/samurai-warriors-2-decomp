/* tu_0027B5C0: written from scratch as a staging file (batch 220). The file map's rows
   tu_0027B5C0 (0x27B5C0-0x27C0C0, 20 functions) and tu_0027C0C0 (0x27C0C0-0x27C110, one
   function) as one unit 0x27B5C0-0x27C110: func_0027C0C0 is the only user of the command
   table D_0036C990, and the table holds the eight command handlers 0x27B910 .. 0x27BE90 of
   this row (docs/notes/batch220.md, "Unit boundary - tu_0027B5C0").

   The sound commands of the battle's event scripts (tu_001DEA00.c's TdeScr; the side index
   D_0039C5C0 = 0 / 1): per side a list of 16 sound slots (T27BSnd, 0x20) and one record
   (T27BCtl, 0x20) of the point the event's listener follows, both allocated from the event
   heap (func_0027B5C0, by func_0027C040 at the event's start). func_0027C0C0 is the class
   handler (tu_001DEA00's class table D_00368FD0) that runs opcode f08[5] of the command
   through D_0036C990: a sound at a script point (0x27B910) or at a model's bone (0x27BAC0),
   the listener mode (0x27BC30), SeManager's func_00244F10(0) (0x27BCA0), a sound without
   a position (0x27BDE0), and end / stop a sound by id (0x27BCC0 / 0x27BD50 / 0x27BE90).
   tu_001DEA00 also calls func_0027B860 (the script's sound word f4C), the per-frame steps
   (func_0027C020: time down; func_0027BF20: the listener on the camera's eye / at, then
   free the slots whose time is up) and the end (func_0027BFC0).

   Data (all extern):
     .data  0x36C820 D_0036C820[92]   the sound ids of the script's sound numbers (words)
            0x36C990 D_0036C990[8]    the command table (this unit's handlers)
     .sbss  0x39C700 D_0039C700[2]    the listener record of each side
            0x39C708 D_0039C708[2]    the sound slots of each side */

#include "common.h"
#include "types.h"          /* QVec, Chara, D_0039C5C0, func_002EACD0 */
#include "vu0.h"
#include "SeManager.h"      /* func_00244140, func_00244840, func_00244890, func_002445C0, func_00244F10 */
#include "tu_002E9440.h"    /* func_002E9ED0 */

/* ---- types ---- */

/* the script state of a side (tu_001DEA00.c's TdeScr, 0x60) as this unit reads it */
typedef struct {
    u32 f00;            /* 0x00 flags: 0x10 = replay (func_0027B860) */
    u8 *f04;            /* 0x04 the event block */
    u8 *f08;            /* 0x08 the current command (f08[5] = opcode) */
    u8 *f0C;            /* 0x0C argument values */
    u8 *f10;            /* 0x10 argument kinds, stream a */
    u8 *f14;            /* 0x14 stream b */
    u8 pad18[0x14];
    f32 f2C;            /* 0x2C the script angle */
    QVec f30;           /* 0x30 the script position */
    u8 pad40[0xC];
    u32 f4C;            /* 0x4C a sound word (func_0027B860) */
    u8 pad50[0x10];
} T27BScr;

/* a sound slot (D_0039C708[side][16]) */
typedef struct {
    QVec pos;           /* 0x00 where it sounds */
    f32 t;              /* 0x10 time left */
    u32 h;              /* 0x14 the handle (0x107 = none; 0xF3 .. 0x106 a 3D object) */
    u32 se;             /* 0x18 the sound id */
    u8 used;            /* 0x1C */
    u8 pad1D[3];
} T27BSnd;

/* the listener record of a side (D_0039C700[side]) */
typedef struct {
    QVec save;          /* 0x00 the followed point before the event */
    QVec *dst;          /* 0x10 the followed point (the player's position) */
    u16 mode;           /* 0x14 0 = it follows the camera's eye, 1 = its target */
    u8 pad16[0xA];
} T27BCtl;

/* a side's camera (tu_001DEA00.c's TdeCam, 0x240) */
typedef struct {
    u8 pad000[0x1C0];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x60];
} T27BCam;

/* an event's play record (tu_001DEA00.c's TdeEv, 0x174) */
typedef struct {
    u32 f00[8];         /* 0x00 */
    int f20;            /* 0x20 */
    u32 f24[16];        /* 0x24 the f4C values recorded at the start (func_001E21E0) */
    int f64;            /* 0x64 the next one */
    u8 pad68[0x174 - 0x68];
} T27BEv;

typedef void (*T27BCmd)(T27BScr *s);

/* ---- data (all extern) ---- */

extern T27BCtl *D_0039C700[2];      /* .sbss the listener record of each side */
extern T27BSnd *D_0039C708[2];      /* .sbss the sound slots of each side */
extern int D_0036C820[];            /* .data the sound ids of the script's sound numbers */
extern T27BCmd D_0036C990[8];       /* .data the command table */
extern T27BCam D_00581E90[2];       /* .bss tu_001DEA00's side cameras */
extern T27BEv D_00582340[2];        /* .bss tu_001DEA00's event play records */
extern int D_0058D678[];            /* .bss ev_config.c: the second event (0xB0 = none) */
extern Chara *D_004F5954[];         /* .bss D_004E5BE0.e[0].f14: the first side's player */
extern Chara *D_004F5A14[];         /* .bss D_004E5BE0.e[1].f14 */

/* ---- functions of other units ---- */

u8 *func_001DE8F0(void *dst, u8 *p, u8 a, u8 b);  /* tu_001DE8B0.c: read one argument (u8 kind / size: batch 259) */
u8 *func_00217780(u32 size);                        /* ev_config.c: allocate from the event heap */
int func_002EA880(int se);                          /* tu_002E9440.c: the bank remap */
void *func_001E89A0(u16 k);                         /* tu_001E2F60.c: model k (E2Mi *) */
void *func_0014FBE0(void *mdl, u8 k);               /* tu_00147B30 (asm): bone matrix k */

/* ---- helpers ---- */

/* read one argument of the current command into dst (tu_001DEA00.c's tde_arg) */
static inline void t27b_arg(T27BScr *s, void *dst) {
    u8 *a = s->f10++;
    u8 *b = s->f14++;
    s->f0C = func_001DE8F0(dst, s->f0C, *a, *b);
}

/* ---- functions ---- */

/* allocate the side's sound slots and listener record */
//@ func_0027B5C0 0x27B5C0
static void func_0027B5C0(void) {
    D_0039C708[D_0039C5C0] = (T27BSnd *)func_00217780(0x200);
    D_0039C700[D_0039C5C0] = (T27BCtl *)func_00217780(0x20);
}

/* a free sound slot of the side, or NULL */
//@ func_0027B610 0x27B610
static T27BSnd *func_0027B610(void) {
    int i;
    T27BSnd *p = D_0039C708[D_0039C5C0];
    T27BSnd *r;
    for (i = 0; i < 16; i++, p++) {
        r = p;
        if (p->used == 0) {
            break;
        }
        r = NULL;
    }
    return r;
}

/* the side's sound slot that plays sound se, or NULL */
//@ func_0027B650 0x27B650
static T27BSnd *func_0027B650(int se) {
    int i;
    T27BSnd *p = D_0039C708[D_0039C5C0];
    T27BSnd *r;
    for (i = 0; i < 16; i++, p++) {
        r = p;
        if (p->used && p->se == se) {
            break;
        }
        r = NULL;
    }
    return r;
}

/* start sound se at the slot's position for 60 time units */
//@ func_0027B6A0 0x27B6A0
static void func_0027B6A0(T27BSnd *p, u16 se) {
    p->se = se;
    p->se = func_002EA880(se);
    p->h = func_002EACD0(p->se, 0, p);
    if (p->h == 0x107) {
        p->used = 0;
    } else {
        p->used = 1;
        p->t = 60.0f;
    }
}

/* free the slots whose time is up */
//@ func_0027B710 0x27B710
static void func_0027B710(void) {
    int i;
    for (i = 0; i < 16; i++) {
        T27BSnd *p = &D_0039C708[D_0039C5C0][i];
        if (p->used && p->t <= 0.0f) {
            p->used = 0;
        }
    }
}

/* count the slots' time down */
//@ func_0027B770 0x27B770
static void func_0027B770(f32 dt) {
    int i;
    for (i = 0; i < 16; i++) {
        T27BSnd *p = &D_0039C708[D_0039C5C0][i];
        if (p->used) {
            p->t -= dt;
        }
    }
}

/* stop every sound of the side */
//@ func_0027B7C0 0x27B7C0
static void func_0027B7C0(void) {
    int i;
    for (i = 0; i < 16; i++) {
        T27BSnd *p = &D_0039C708[D_0039C5C0][i];
        if (p->used) {
            if (p->h >= 0xF3 && p->h < 0x107) {
                func_002E9ED0(p->h);
            } else {
                func_00244840(p->se, p->h);
            }
        }
    }
}

/* the script's sound word k (tu_001DEA00.c's func_001E26E0); with flag 0x10, in the second
   event (D_0058D678 == 0xB0), the next value its play record kept, checked by
   func_00244140 (0x5AA when it fails) */
//@ func_0027B860 0x27B860
void func_0027B860(T27BScr *s, u16 k) {
    if (!(s->f00 & 0x10)) {
        s->f4C = k;
    } else if (D_0058D678[0] == 0xB0 && s->f4C == k) {
        T27BEv *e = &D_00582340[D_0039C5C0];
        s->f4C = e->f24[e->f64++];
        if (func_00244140(k, s->f4C) == 0) {
            s->f4C = 0x5AA;
        }
    }
}

/* command 0: sound n at a script point (turned by the script angle, moved to its position) */
//@ func_0027B910 0x27B910
void func_0027B910(T27BScr *s) {
    QVec m[4];
    u16 id;
    T27BSnd *p = func_0027B610();
    if (p != NULL) {
        t27b_arg(s, &id);
        t27b_arg(s, &p->pos.x);
        t27b_arg(s, &p->pos.y);
        t27b_arg(s, &p->pos.z);
        vu0UnitMatrix(m);
        vu0Micro70(m, m, s->f2C);
        vu0ApplyMatrix(p, m, p);
        vu0AddVector(p, p, &s->f30);
        func_0027B6A0(p, D_0036C820[id]);
    }
}

/* command 1: sound n at bone `bone` of model mi */
//@ func_0027BAC0 0x27BAC0
void func_0027BAC0(T27BScr *s) {
    u16 mi;
    u16 id;
    u16 bone;
    void *m;
    void *b;
    T27BSnd *p = func_0027B610();
    if (p != NULL) {
        t27b_arg(s, &mi);
        t27b_arg(s, &id);
        t27b_arg(s, &bone);
        m = func_001E89A0(mi);
        if (m != NULL) {
            b = func_0014FBE0(m, bone);
            p->pos.x = 0.0f;
            p->pos.y = 0.0f;
            p->pos.z = 0.0f;
            p->pos.w = 1.0f;
            vu0ApplyMatrix(p, b, p);
            vu0ScaleVector(p, p, 1.0f / p->pos.w);
            func_0027B6A0(p, D_0036C820[id]);
        }
    }
}

/* command 2: the listener mode */
/* matched in batch 259 with no change of its own: parked by batch 220 at 92.0% (the record in
   a3, not a2) until func_001DE8F0's prototype took its kind / size as u8 */
//@ func_0027BC30 0x27bc30
void func_0027BC30(T27BScr *s) {
    T27BCtl *q = D_0039C700[D_0039C5C0];
    t27b_arg(s, &q->mode);
}

/* command 3: SeManager's func_00244F10(0) (func_0027BFC0 calls it with 1) */
//@ func_0027BCA0 0x27BCA0
void func_0027BCA0(T27BScr *s) {
    func_00244F10(0);
}

/* command 4: let sound n run out (a long time) */
//@ func_0027BCC0 0x27BCC0
void func_0027BCC0(T27BScr *s) {
    u16 id;
    T27BSnd *p;
    t27b_arg(s, &id);
    p = func_0027B650(func_002EA880(D_0036C820[id]));
    if (p != NULL) {
        p->t = 6000.0f;
    }
}

/* command 5: stop the 3D sound n */
//@ func_0027BD50 0x27BD50
void func_0027BD50(T27BScr *s) {
    u16 id;
    T27BSnd *p;
    t27b_arg(s, &id);
    p = func_0027B650(func_002EA880(D_0036C820[id]));
    if (p != NULL) {
        func_002E9ED0(p->h);
        p->used = 0;
    }
}

/* command 6: sound n through SeManager's func_00244890 (no position; the slot keeps
   handle 0x107) */
//@ func_0027BDE0 0x27BDE0
void func_0027BDE0(T27BScr *s) {
    u16 id;
    T27BSnd *p;
    t27b_arg(s, &id);
    p = func_0027B610();
    if (p != NULL) {
        p->se = D_0036C820[id];
        p->se = func_002EA880(p->se);
        p->h = 0x107;
        p->used = 1;
        p->t = 60.0f;
        func_00244890(p->se, 0x107, 0x2CDC, 0x2CDC, 0x1000);
    }
}

/* command 7: stop sound n */
//@ func_0027BE90 0x27BE90
void func_0027BE90(T27BScr *s) {
    u16 id;
    T27BSnd *p;
    t27b_arg(s, &id);
    p = func_0027B650(func_002EA880(D_0036C820[id]));
    if (p != NULL) {
        func_00244840(p->se, p->h);
        p->used = 0;
    }
}

/* per frame: the listener on the camera's eye / target, then the slots whose time is up */
//@ func_0027BF20 0x27BF20
void func_0027BF20(T27BScr *s) {
    T27BCtl *q = D_0039C700[D_0039C5C0];
    if (q->mode == 0) {
        vu0CopyVector(q->dst, &D_00581E90[D_0039C5C0].eye);
    } else if (q->mode == 1) {
        vu0CopyVector(q->dst, &D_00581E90[D_0039C5C0].at);
    }
    func_0027B710();
}

/* the event's end: the listener back, every sound stopped, func_002445C0, func_00244F10(1) */
//@ func_0027BFC0 0x27BFC0
void func_0027BFC0(T27BScr *s) {
    T27BCtl *q = D_0039C700[D_0039C5C0];
    if (q->dst != NULL) {
        vu0CopyVector(q->dst, &q->save);
        q->dst = NULL;
    }
    func_0027B7C0();
    func_002445C0();
    func_00244F10(1);
}

//@ func_0027C020 0x27C020
void func_0027C020(T27BScr *s, f32 dt) {
    func_0027B770(dt);
}

/* the event's start: the slots, and the listener on the side's player */
//@ func_0027C040 0x27C040
void func_0027C040(T27BScr *s) {
    T27BCtl *q;
    func_0027B5C0();
    q = D_0039C700[D_0039C5C0];
    q->mode = 0;
    if (q->dst == NULL) {
        if (D_0039C5C0 == 0) {
            q->dst = &D_004F5954[0]->f40;
        } else {
            q->dst = &D_004F5A14[0]->f40;
        }
        vu0CopyVector(&q->save, q->dst);
    }
}

/* the class handler (tu_001DEA00's D_00368FD0): run opcode f08[5] of D_0036C990 */
//@ func_0027C0C0 0x27C0C0
void func_0027C0C0(T27BScr *s) {
    int op = s->f08[5];
    if (op < 8) {
        T27BCmd f = D_0036C990[op];
        if (f) {
            f(s);
        }
    }
}
