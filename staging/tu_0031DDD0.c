/* tu_0031DDD0: written from scratch as a staging file (batch 246). The file map's rows
   tu_0031DDD0 (0x31DDD0-0x31DFC0, 5 functions), tu_0031DFC0 (0x31DFC0-0x31E250, 2),
   tu_0031E250 (0x31E250-0x31E600, 2) and tu_0031E7F0 (0x31E7F0-0x31EF00, 5) as one source
   file (0x31DDD0-0x31EF00, 14 functions) - the evidence is in docs/notes/batch246.md
   ("Unit boundary: tu_0031DDD0"); each row is marked below, so the file splits at a row
   border if the main session decides so.

   The battle's sound / event glue between the battle code and ev_config.c:
   - the stage's sound sources (row tu_0031DDD0): per map cell (Field.h's FldCell) the
     u16 source ids at FldInfo + 0x20 (0xFFFF ends the list, at most 2), and the stage
     header's source list (StageHdr + 0x68 count, + 0x6C records of 8 bytes: cell x / z,
     id) - read by tu_002E9440 (3D sound) and SeManager.c;
   - starting a battle event (ev_config.c's events, LINKDATA BNS 0x892 + i): the side's
     person (func_00216C50 of the officer's record byte 6) and position go into ev_config's
     side slots (EvConfig f323[side] / pos[side], side index f325: tdd_set / tdd_side), then
     func_00216E30 / func_00216FB0 start it, and the BGM volume goes down to 3/4
     (func_0017C2C0); func_0031DF80 puts the volume back. func_0031E250 picks the stage
     specific message set for a unit (stg_cur(): the stage id), func_0031EB60 marks the event
     sets of the battle (func_00217690) from the stage record D_004C7844 and the units.

   Data used (all extern; the rows own no data): .rodata 0x398BA0-0x398BC0 (the jump table
   of func_0031EB60 - jtbl from C, the unit's only .rodata), ev_config.c's .bss block
   (D_0058D360 ...), sc_ctrl.c's .bss words D_004CA838 (two event ids, only used here),
   D_004CA8AC, D_004CA8C9, D_004C9528, the game state words (types.h). */

#include "common.h"
#include "types.h"          /* StageHdr / D_0039C4E8, Unit88 / D_004E5BE0, Info64 / D_004C7844,
                               D_004DEAB0, D_004E18F0, D_004E2DC0 / 2DC4 / 2DF0 / 2E38 / 2F70 /
                               2F80, stg_cur(), func_001914B0 */
#include "Field.h"          /* FldCell / FldInfo, fld_cell() */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "linkdata.h"       /* func_00102930 */
#include "tu_0017BFE0.h"    /* func_0017C150, func_0017C2C0 (the BGM volume) */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* a sound source of the stage header (StageHdr + 0x6C, 8 bytes) */
typedef struct {
    u16 x;              /* 0x0 cell x */
    u16 z;              /* 0x2 cell z */
    u16 id;             /* 0x4 */
    u16 pad6;
} TddSrc; /* 0x8 */

/* the stage header (types.h StageHdr) as these functions read it */
typedef struct {
    u8 pad00[0x68];
    int f68;            /* 0x68 number of sources */
    TddSrc *f6C;        /* 0x6C the sources */
} TddHdr;
#define TDD_HDR ((TddHdr *)D_0039C4E8)

/* a cell's FldInfo (Field.h) with the u16 source ids in its pad20 */
typedef struct {
    u8 pad00[0x20];
    u16 ids[4];         /* 0x20 0xFFFF = end */
} TddFI;
#define TDD_IDS(r) (((TddFI *)(r)->f0)->ids)

/* an x / z pair on the stack (func_001914B0's second argument) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) TddXZ;

/* a sc_ubase record (sc_ubase.h UBaseRec, 0x2C) with its first two halfwords */
typedef struct {
    u16 f00;            /* 0x00 */
    u16 f02;            /* 0x02 */
    u8 pad04[2];
    u8 f06;             /* 0x06 the person */
    u8 pad07[0x2C - 7];
} TddRec; /* 0x2C */

/* a battle entry (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct {
    u8 pad00[0x14];
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x68 - 0x18];
    TddRec *f68;        /* 0x68 its sc_ubase record */
    u8 pad6C[0xC0 - 0x6C];
} TddE; /* 0xC0 */

/* ev_config.c's EvConfig (0x330 at D_0058D360) as these functions use it; one object: a
   store to f323[] makes the original read f325 again */
typedef struct {
    QVec pos[2];        /* 0x000 the side's position (EvConfig pad000) */
    u8 pad020[0x31C - 0x20];
    u16 f31C;           /* 0x31C */
    u16 f31E;           /* 0x31E */
    u8 pad320[3];
    u8 f323[2];         /* 0x323 the side's person */
    u8 f325;            /* 0x325 the side index */
    u8 pad326[2];
    u8 f328;            /* 0x328 */
    u8 pad329;
    u8 f32A;            /* 0x32A */
    u8 pad32B[2];
    u8 f32D;            /* 0x32D */
    u8 pad32E[2];
} TddEv; /* 0x330 */

/* the stage record (types.h Info64) with its two event-set bytes */
typedef struct {
    u8 pad00[0x62];
    u8 f62;             /* 0x62 (0..7) */
    u8 f63;             /* 0x63 (0..3) */
} TddInfo;

/* ---- data (all extern) ---- */

extern u8 D_004E18F2[];         /* .bss the BGM volume byte (StateConfig.c, tu_001A1EB0.c) */
extern u8 D_004C9528[];         /* .bss sc_ctrl.c's flag byte */
extern int D_004CA838[];        /* .bss sc_ctrl.c's row: two event ids [2] (only used here) */
extern u8 *D_004CA8AC[];        /* .bss sc_ctrl.c's pointer, byte table at +0x42 (7 units) */
extern u8 D_004CA8C9[];         /* .bss sc_ctrl.c's flag byte */
extern TddEv D_0058D360;         /* .bss ev_config.c's EvConfig (0x330) */
#define TDD_RECS ((TddRec *)D_004C7850[0])     /* the sc_ubase records (sc_ubase.h) */
extern TddE D_004F5940[];       /* .bss = D_004E5BE0.e (types.h Obj4F5940; tu_0020A1F0.c T20AE) */

/* ---- prototypes (ev_config.c, the definitions' types) ---- */

int func_00216C50(u8 x);
void func_00216CF0(int which);
void func_00216DB0(void);
void func_00216E10(int x);
void func_00216E30(int on, int ev, u32 sub);
void func_00216FB0(int on, int ev, u32 sub, int ev2, u32 sub2);
void func_00217020(void);
void func_00217230(void);
void func_00217490(int wait, int alt);
void func_00217670(void);
void func_00217690(int i, int reset, int mark);
void func_00217810(void);
void func_00217980(void);
void func_00182770(int a);      /* sc_ctrl.c */

/* side k's person and position for the next event (pos on the stack: no NULL test) */
static inline void tdd_set(int k, int v, QVec *pos)
{
    D_0058D360.f325 = k;
    D_0058D360.f323[D_0058D360.f325] = v;
    vu0CopyVector(&D_0058D360.pos[D_0058D360.f325], pos);
}

/* the same with a position that may be missing */
static inline void tdd_side(int k, int v, QVec *pos)
{
    D_0058D360.f325 = k;
    D_0058D360.f323[D_0058D360.f325] = v;
    if (pos != NULL) {
        vu0CopyVector(&D_0058D360.pos[D_0058D360.f325], pos);
    }
}

/* ======== row tu_0031DDD0 (0x31DDD0-0x31DFC0) ======== */

/* the number of sound sources of cell c (0..2) */
//@ func_0031DDD0 0x31DDD0
u32 func_0031DDD0(u8 *c) {
    FldCell *r = fld_cell(D_0039C4E8, c);
    u32 n;
    if (r == NULL) {
        return 0;
    }
    for (n = 0; n < 2; n++) {
        if (TDD_IDS(r)[n] == 0xFFFF) {
            break;
        }
    }
    return n;
}

/* source k of cell c */
//@ func_0031DE70 0x31DE70
u16 func_0031DE70(u8 *c, int k) {
    FldCell *r = fld_cell(D_0039C4E8, c);
    TddFI *f = (TddFI *)r->f0;
    return f->ids[k];
}

/* the number of the stage's sound sources */
//@ func_0031DEE0 0x31DEE0
int func_0031DEE0(void) {
    return TDD_HDR->f68;
}

/* source k of the stage: its position into out, its id into *id */
//@ func_0031DEF0 0x31DEF0
void func_0031DEF0(int k, void *out, int *id) {
    TddSrc *s = &TDD_HDR->f6C[k];
    TddXZ xz;
    xz.x = s->x * 500 + 250;
    xz.z = s->z * 500 + 250;
    *id = s->id;
    func_001914B0(out, &xz);
}

/* after an event: the BGM volume back, sc_ctrl's bit 4 off */
//@ func_0031DF80 0x31DF80
void func_0031DF80(void) {
    func_0017C2C0(D_004E18F2[0]);
    D_004C9528[0] &= ~0x10;
}

/* ======== row tu_0031DFC0 (0x31DFC0-0x31E250) ======== */

/* side k's person and position from battle entry e (its record's person, its character's
   position) */
static inline void tdd_eside(int k)
{
    TddE *const e = &D_004F5940[k];
    TddRec *r = e->f68;
    QVec *pos = &e->f14->f40;
    tdd_side(k, func_00216C50(r->f06), pos);
}

/* the battle's opening event: player 1's (and in a two-player battle player 2's) */
//@ func_0031DFC0 0x31DFC0
void func_0031DFC0(int on) {
    int *ev = D_004CA838;
    tdd_eside(0);
    if (D_004E2F70[0] & 2) {
        tdd_eside(1);
        func_00216FB0(on, ev[0], 0, ev[1], 0);
    } else {
        func_00216E30(on, ev[0], 0);
    }
}

/* once per battle (flag 0x8000000): the opening event ids by the battle kind D_004E2F80
   (0x28 / 0x42 + the player's person), marked and loaded */
//@ func_0031E100 0x31E100
void func_0031E100(void) {
    int two;
    int a;
    int b;
    if (D_004E2F70[0] & 0x8000000) {
        return;
    }
    D_004E2F70[0] |= 0x8000000;
    two = D_004E2F70[0] & 2;
    a = D_004F5940[0].f68->f06;
    if (two) {
        b = D_004F5940[1].f68->f06;
    } else {
        b = 0;
    }
    {
        int *const ev = D_004CA838;
        func_00217980();
        func_00217670();
        if (D_004E2F80[0] == 0) {
            ev[0] = ev[1] = 0x28;
            func_0017C150();
        } else if (D_004E2F80[0] == 3) {
            ev[0] = ev[1] = 0x42;
            func_0017C150();
        } else if (D_004E2F80[0] == 4) {
            ev[0] = ev[1] = 0x42;
            func_0017C150();
        } else {
            return;
        }
        ev[0] += a;
        ev[1] += b;
        func_00217690(ev[0], 1, 1);
        if (two) {
            func_00217690(ev[1], 0, 1);
        }
        func_00217490(0, 1);
        func_00102930(0);
    }
}

//@ func_0031E250 0x31E250
static int func_0031E250(Unit88 *u, u32 k) {
    int r = 0;
    switch (stg_cur()) {
    case 8:
    case 0xA:
    case 0x20:
    case 0x22:
    case 0x2B:
    case 0x3E:
        if (D_004CA8C9[0]) {
            r = 1;
        }
        break;
    case 0:
    case 4:
    case 6:
    case 0x12:
    case 0x14:
    case 0x1C:
    case 0x1F:
    case 0x25:
    case 0x27:
    case 0x39:
    case 0x3B:
    case 0x49:
    case 0x4D:
        if (D_004CA8C9[0]) {
            r = 2;
        }
        break;
    case 5:
        if (u->flags & 0x200) {
            if (u->f79 == 0) {
                r = 1;
            } else {
                r = 2;
            }
        } else if (D_004CA8C9[0]) {
            r = 2;
        }
        break;
    case 0xB:
        if (k == 7) {
            if (D_004E2DF0[0] != 9 && (!(D_004E2F70[0] & 2) || D_004E2E38[0] != 9)) {
                r = 2;
            }
        } else if (k == 0) {
            if (D_004CA8C9[0]) {
                r = 1;
            }
        }
        break;
    case 0xC:
        if (D_004E2DF0[0] != 0 && (!(D_004E2F70[0] & 2) || D_004E2E38[0] != 0)) {
            r = 2;
        }
        break;
    case 0x19:
    case 0x4F:
        if (u->f79 == 0) {
            r = 1;
        }
        break;
    case 0x48:
        if (D_004DEAB0.f4310 != 0 || D_004E2DC4[0] != 2) {
            r = 1;
        }
        break;
    case 0x4A:
        if (D_004DEAB0.f4310) {
            r = 1;
        }
        break;
    case 0x35:
        if (k == 2) {
            if (D_004DEAB0.f4310 == 0 && D_004E2DC4[0] == 0x14) {
                r = 2;
            } else {
                r = 1;
            }
        } else if (D_004CA8C9[0]) {
            r = 2;
        }
        break;
    }
    if (r == 1) {
        func_00217020();
        return 1;
    }
    if (r == 2) {
        func_00217230();
        return 1;
    }
    return 0;
}

/* how person p's units start their event: D_004CA8AC[0] + 0x42, one byte per person
   (0x1C for every later one) */
static inline int tdd_kind(u32 p)
{
    u8 *t = D_004CA8AC[0];
    u32 n = p;
    if (p >= 0x1D) {
        n = 0x1C;
    }
    return t[n + 0x42];
}

/* unit k's event (which = the side for func_00216CF0): its person's set from the table at
   D_004CA8AC[0] + 0x42 (0 none, 1 / 2 the two message sets, 3 the stage's own) */
//@ func_0031E600 0x31E600
int func_0031E600(int which, int k) {
    Unit88 *u;
    u32 p;
    int v;
    TddXZ *xz;
    QVec pos;
    if (D_004E18F0.b2) {
        return 0;
    }
    if (D_004E2F70[0] & 0x1C) {
        return 0;
    }
    u = &D_004E5BE0.unit[k];
    p = u->info->f06;
    v = func_00216C50(p);
    if (u->flags & 0x20000) {
        xz = (TddXZ *)u->f30;
    } else {
        xz = (TddXZ *)u->f28;
    }
    func_001914B0(&pos, xz);
    tdd_set(0, v, &pos);
    func_00216CF0(which);
    D_0058D360.f328 = u->f78;
    switch (tdd_kind(p)) {
    case 1:
        func_00217020();
        break;
    case 2:
        func_00217230();
        break;
    case 3:
        if (!func_0031E250(u, p)) {
            return 0;
        }
        break;
    case 0:
        return 0;
    default:
        return 0;
    }
    func_0017C2C0(D_004E18F2[0] * 3 / 4);
    return 1;
}

/* ======== row tu_0031E7F0 (0x31E7F0-0x31EF00) ======== */

/* an event of person record r at the x / z pair xz (a3 / t0: ev_config's words) */
//@ func_0031E7F0 0x31E7F0
int func_0031E7F0(int which, TddRec *r, void *xz, int a, int b) {
    int k;
    int v;
    QVec pos;
    u16 x;
    u16 y;
    if (D_004E2F70[0] & 0x1C) {
        return 0;
    }
    if (r - TDD_RECS == 0x11) {
        func_00182770(1);
    }
    if (D_004E18F0.b2) {
        return 0;
    }
    k = r->f06;
    v = func_00216C50(k);
    func_001914B0(&pos, xz);
    tdd_set(0, v, &pos);
    x = r->f00;
    y = r->f02;
    D_0058D360.f31C = x;
    D_0058D360.f31E = y;
    D_0058D360.f32A = a;
    D_0058D360.f32D = b != 0;
    func_00216CF0(which);
    func_00216E30(1, (u8)k, 0);
    func_0017C2C0(D_004E18F2[0] * 3 / 4);
    return 1;
}

//@ func_0031E9A0 0x31E9A0
void func_0031E9A0(TddRec *r, void *xz, u32 sub) {
    int v;
    QVec pos;
    if (D_004E2F70[0] & 0x1C) {
        return;
    }
    v = func_00216C50(r->f06);
    func_001914B0(&pos, xz);
    tdd_set(0, v, &pos);
    func_00216E30(1, stg_cur() + 0x5C, sub);
    func_0017C2C0(D_004E18F2[0] * 3 / 4);
}

//@ func_0031EAC0 0x31EAC0
void func_0031EAC0(void) {
    if (D_004E2F70[0] & 0x1C) {
        return;
    }
    func_00216E30(1, stg_cur() + 0x5C, 0);
}

//@ func_0031EB40 0x31EB40
void func_0031EB40(void) {
    func_00216DB0();
}

/* the event sets of the battle: mode 0 / 1 everything (the stage's set, the units' persons,
   the stage record's two sets, the players' persons), 2 player 1's second set, 3 the
   players' sets */
//@ func_0031EB60 0x31EB60
void func_0031EB60(u32 mode, int st) {
    u32 i;
    Unit88 *u;
    TddInfo *info;
    int a;
    int b;
    func_00216E10(st);
    if (mode < 2) {
        func_00217690(st + 0x5C, 1, 1);
        for (i = 4, u = &D_004E5BE0.unit[4]; i < 0x184; i++, u++) {
            if ((u->flags & 1) && u->f79 && u->info->f06 < 0x1C) {
                func_00217690(u->info->f06, 0, 1);
            }
        }
        if (D_004E2DC0[0] == 2) {
            st = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            st = 0x55;
        }
        info = (TddInfo *)&D_004C7844[0][st];
        switch (info->f62) {
        case 1:
            func_00217690(0x1D, 0, 1);
            break;
        case 2:
            func_00217690(0x1E, 0, 1);
            break;
        case 3:
            func_00217690(0x1F, 0, 1);
            break;
        case 4:
            func_00217690(0x20, 0, 1);
            break;
        case 5:
            func_00217690(0x21, 0, 1);
            break;
        case 6:
            func_00217690(0x22, 0, 1);
            break;
        case 7:
            func_00217690(0x23, 0, 1);
            break;
        }
        switch (info->f63) {
        case 0:
            break;
        case 1:
            func_00217690(0x25, 0, 1);
            break;
        case 2:
            func_00217690(0x26, 0, 1);
            break;
        case 3:
            func_00217690(0x27, 0, 1);
            break;
        }
        a = D_004DEAB0.pl[0].f40;
        if (D_004E2F70[0] & 2) {
            b = D_004DEAB0.pl[1].f40;
            func_00217690(a + 0x28, 1, 0);
            func_00217690(b + 0x28, 0, 0);
            func_00217690(a + 0x42, 1, 0);
            func_00217690(b + 0x42, 0, 0);
        } else {
            func_00217690(a + 0x28, 1, 0);
            func_00217690(a + 0x42, 1, 0);
        }
    } else if (mode == 2) {
        func_00217690(D_004DEAB0.pl[0].f40 + 0x42, 1, 0);
    } else if (mode == 3) {
        a = D_004DEAB0.pl[0].f40;
        if (D_004E2F70[0] & 2) {
            b = D_004DEAB0.pl[1].f40;
            func_00217690(a + 0x28, 1, 0);
            func_00217690(b + 0x28, 0, 0);
            func_00217690(a + 0x42, 1, 0);
            func_00217690(b + 0x42, 0, 0);
        } else {
            func_00217690(a + 0x28, 1, 0);
            func_00217690(a + 0x42, 1, 0);
        }
    } else {
        return;
    }
    func_00217810();
    func_00217490(0, 1);
}
