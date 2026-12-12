/* tu_001DDC50: 0x1DDC50-0x1DE8B0 (11 functions). The battle's event side records: the two
   records D_00581DA0[2] (one per event slot of ev_config.c: D_0058D674 = the first, D_0058D678
   = the second, EV_NUM 0xB0 = none) are started / stepped / ended through tu_001DEA00's
   functions with the side index set in D_0058D685 (u8) and D_0039C5C0; the battle-start
   effect (D_00581C80) and its timer (D_0039C5A0..AC); the mode change at the end of a battle.
   func_001DE880 is from batch 12; the rest from batch 123. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* Mode39C894 D_0039C894, MODE_NONE, D_004E2F70, D_004E5BCE, D_0039C5C0, pad_trig, ready_4E5BCE, func_001BF590 / 0x343530 / 0x343660 */
#include "linkdata.h"       /* func_00102930 / 0x102960 */
#include "effect.h"         /* func_001CEE10 / 0x1CF060 / 0x1D1F60 */
#include "SeManager.h"      /* func_00244140 / 0x2445C0 / 0x2447C0 / 0x244890 / 0x244E70 / 0x245AD0 */
#include "Stage.h"          /* func_00193BC0 / 0x193C00 */
#include "MotionManager.h"  /* func_00179AD0 / 0x179BE0 */
#include "StgAmbient.h"     /* func_0021FE00 / 0x2213B0 / 0x221860 */
#include "ev_config.h"      /* func_00216A80 .. func_002177A0 */
#include "ObjAction.h"      /* func_002BB9E0 / 0x2BBB60 */
#include "StateBattle.h"    /* func_001D9150 / 0x1DA950 */
#include "tu_00342260.h"     /* func_00343530 / 0x343660 (batch 173) */
#include "tu_001DDC50.h"

/* ---- types ---- */

/* a side record, D_00581DA0[k] (0x60; .bss of this unit) */
typedef struct {
    u32 f00;            /* 0x00 flags (bit 1: no pad skip, func_001DE0A0) */
    u8 pad04[0x3C];
    f32 f40;            /* 0x40 */
    u8 pad44[4];
    f32 f48;            /* 0x48 */
    int f4C;            /* 0x4C current entry of the event's list */
    u8 pad50[0x10];
} TdcSide;

/* an event's play list, D_00582340[k] (0x174; .bss of another unit, tu_001DEA00) */
typedef struct {
    u8 pad00[0x20];
    int f20;            /* 0x20 */
    int f24[16];        /* 0x24 the list */
    int f64;            /* 0x64 next index into f24 */
    u8 pad68[0x174 - 0x68];
} TdcEv;

/* the battle-start effect record D_00581C80 (effect.c's FxN2 / Fx5765A0) as this unit sees it:
   its flag word is written through the cast view TDC_FX - the store then makes the mode block
   be read again afterwards, as in the original (func_001DE780; direct, MWCC loads the mode
   words before the store) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 flags (8 = end) */
} TdcFx;

/* ---- data (all extern) ---- */

extern TdcSide D_00581DA0[2];       /* .bss 0x581DA0-0x581E60 (this unit) */
extern u8 D_00581C80[];             /* .bss the battle-start effect record (this unit) */
extern TdcEv D_00582340[2];         /* .bss */
extern int D_0058D674[];            /* .bss ev_config.c's D_0058D360.cur: first event */
extern int D_0058D678[];            /* .bss ev_config.c's D_0058D360.f318: second event */
extern u8 D_0058D685[];             /* .bss ev_config.c's D_0058D360.f325: the side index */
extern float D_0039C5AC;  /* gp-0x7944 */
extern float D_0039C5A8;  /* gp-0x7948 */
extern int D_0039C5A4;              /* .sbss step of the battle-start effect */
extern int D_0039C5A0;    /* gp-0x7950 */

/* ---- functions of other units ---- */

/* ev_config.h: func_00216A80 / AB0 / AE0 / B30 / DE0 / func_002177A0; SeManager.h:
   func_00244140 / 0x244E70; ObjAction.h: func_002BB9E0 / BB60; MotionManager.h: func_00179BE0;
   StgAmbient.h: func_002213B0 / 1860; StateBattle.h: func_001D9150 / 0x1DA950; types.h:
   D_0039C5C0 (batch 123); tu_00342260.h: func_00343530 / 3660 (batch 173) */
void func_001020B0(void);                   /* tu_00100DE0_gs_dma (asm) */
void func_001E11C0(TdcSide *s, TdcEv *e);   /* tu_001DEA00 (asm) */
void func_001E1210(TdcSide *s);             /* tu_001DEA00 (asm) */
void func_001E1290(TdcSide *s);             /* tu_001DEA00 (asm) */
void func_001E12E0(TdcSide *s);             /* tu_001DEA00 (asm) */
void func_001E1350(TdcSide *s);             /* tu_001DEA00 (asm) */
int func_001E13B0(TdcSide *s, f32 *dt);     /* tu_001DEA00 (asm) */
void func_001E1490(TdcSide *s, int k);      /* tu_001DEA00 (asm) */

/* this unit */
static void func_001DE860(void);

/* ---- helpers ---- */

#define TDC_FX ((TdcFx *)D_00581C80)
#define EV_NUM 0xB0     /* ev_config.c: no event */

/* select side k for tu_001DEA00's functions */
#define TDC_SIDE(k) (D_0058D685[0] = (k), D_0039C5C0 = (k))

/* request mode m unless one is pending (StateBattle.c's mode_req) */
static inline void tdc_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (StateBattle.c's mode_step) */
static inline void tdc_mode_step(void) {
    if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.req;
        D_0039C894.next = MODE_NONE;
    } else {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.next;
        D_0039C894.next = D_0039C894.req;
    }
}

/* the next entry of the current side's play list */
static inline int tdc_next(void) {
    TdcEv *e = &D_00582340[D_0039C5C0];
    return e->f24[e->f64++];
}

/* pad 1's trig (types.h pad1_trig) with its test byte read through b: func_001DE0A0 forms
   b = &D_0043FBEC.f18 at its top (s0 across four calls); f19 and trig stay direct */
static inline int tdc_pad1_ok(u8 *b) {
    if (*b & 1) {
        return (D_0043FBEC.f19 & 1) == 1;
    }
    return 0;
}

static inline u16 tdc_pad1_trig(u8 *b) {
    if (tdc_pad1_ok(b)) {
        return D_0043FBEC.trig;
    }
    return 0;
}

/* ---- functions ---- */

//@ func_001DDC50 0x1DDC50
void func_001DDC50(int a) {
    func_002177A0();
    TDC_SIDE(0);
    func_001E11C0(&D_00581DA0[0], &D_00582340[0]);
    if (D_0058D678[0] != EV_NUM) {
        TDC_SIDE(1);
        func_001E11C0(&D_00581DA0[1], &D_00582340[1]);
        return;
    }
    func_00244140(0x5AA, tdc_next());
    {
        TdcEv *e = &D_00582340[D_0039C5C0];
        e->f20 = 0;
        e->f64 = 0;
    }
    if (a) {
        func_00102930(1);
    }
}

/* the side record's f4C through a cast view: the 0x4C stays in the store (`sw 0x4C(v1)`);
   `D_00581DA0[k].f4C` folds it into the %lo, a TdcSide pointer local moves the address
   computation */
//@ func_001DDD50 0x1ddd50
static void func_001DDD50(void) {
    func_002BB9E0();
    func_001CF060(1);
    func_002177A0();
    if (func_00216A80() || func_00216AB0()) {
        func_002445C0();
        func_00244E70();
        TDC_SIDE(0);
        func_001E1210(&D_00581DA0[0]);
        if (D_0058D678[0] != EV_NUM) {
            TDC_SIDE(1);
            func_001E1210(&D_00581DA0[1]);
            return;
        }
        ((TdcSide *)D_00581DA0)[D_0039C5C0].f4C = tdc_next();
        return;
    }
    func_001020B0();
    func_001BF590(1, 6, 0x20);
    if (!func_00216AE0()) {
        func_00179BE0();
    }
    TDC_SIDE(0);
    func_001E1290(&D_00581DA0[0]);
    if (D_0058D678[0] != EV_NUM) {
        TDC_SIDE(1);
        func_001E1290(&D_00581DA0[1]);
        return;
    }
    if (!func_00102930(0)) {
        func_00102930(1);
    }
    func_00244140(0x5AA, ((TdcSide *)D_00581DA0)[D_0039C5C0].f4C = tdc_next());
    func_00102930(1);
}

//@ func_001DDF60 0x1DDF60
static void func_001DDF60(void) {
    int two = D_0058D678[0] != EV_NUM;
    if (func_00216A80() || func_00216AB0()) {
        func_001020B0();
    }
    TDC_SIDE(0);
    func_001E12E0(&D_00581DA0[0]);
    if (two) {
        TDC_SIDE(1);
        func_001E12E0(&D_00581DA0[1]);
    }
    D_0058D674[0] = EV_NUM;
    D_0058D678[0] = EV_NUM;
    func_00216DE0();
    D_0058D685[0] = 0;
    func_00179BE0();
    func_002BBB60();
    D_004E2F70[0] &= ~0x100000;
    func_002213B0(0, 0);
    func_00221860(0, 0);
    if (two) {
        func_002213B0(1, 0);
        func_00221860(1, 0);
    }
    func_00343660();
    if (D_0039C894.cur == 0x1B) {
        func_001DA950();
        func_001D9150();
    }
}

//@ func_001DE0A0 0x1de0a0
static int func_001DE0A0(f32 dt) {
    u8 *b1 = &D_0043FBEC.f18;
    int busy;
    TdcSide *r;
    TDC_SIDE(0);
    busy = func_001E13B0(&D_00581DA0[0], &dt);
    if (D_0058D678[0] != EV_NUM) {
        TDC_SIDE(1);
        busy = func_001E13B0(&D_00581DA0[1], &dt);
    }
    func_0021FE00();
    func_00193C00(dt);
    func_00343530(dt);
    r = &D_00581DA0[D_0039C5C0];
    if (!(r->f00 & 2)) {
        if ((pad_trig() & 0x800) || ((D_004E2F70[0] & 2) && (tdc_pad1_trig(b1) & 0x800))) {
            busy = 0;
        }
    }
    if (!ready_4E5BCE() && r->f48 - r->f40 < 20.0f) {
        func_001BF590(0, 6, 0x10);
    }
    if (!busy) {
        func_00102960();
        if (func_00216B30()) {
            if (D_004E2F70[0] & 4) {
                tdc_mode_req(0xC);
            } else if (D_004E2F70[0] & 8) {
                tdc_mode_req(0xD);
            } else {
                tdc_mode_req(0xB);
            }
            tdc_mode_step();
            func_001BF590(0, 6, 0xFF);
            func_002447C0();
        } else {
            tdc_mode_req(0xA);
            tdc_mode_step();
            D_004E2F70[0] |= 0x200000;
            func_001BF590(1, 6, 0x20);
            D_004E5BCE[0] = 0x80;
            func_001020B0();
            func_00102930(1);
            func_001DE860();
        }
    }
    return 1;
}

//@ func_001DE500 0x1DE500
static void func_001DE500(void) {
    TDC_SIDE(0);
    func_001E1350(&D_00581DA0[0]);
    if (D_0058D678[0] != EV_NUM) {
        TDC_SIDE(1);
        func_001E1350(&D_00581DA0[1]);
    }
    func_00193BC0();
    func_00245AD0();
}

//@ func_001DE570 0x1DE570
static void func_001DE570(void) {
    if (D_0058D678[0] != EV_NUM) {
        TDC_SIDE(0);
        func_001E1490(&D_00581DA0[0], 1);
        TDC_SIDE(1);
        func_001E1490(&D_00581DA0[1], 2);
    } else {
        TDC_SIDE(0);
        func_001E1490(&D_00581DA0[0], 0);
    }
    func_00179AD0();
}

//@ func_001DE600 0x1DE600
void func_001DE600(void) {
    D_0039C5AC = 0.0f;
    D_0039C5A8 = 0.0f;
    D_0039C5A4 = 0;
    func_001D1F60((struct Fx5765A0 *)TDC_FX, 0x30);
    D_0039C5A0 = 1;
}

//@ func_001DE640 0x1de640
int func_001DE640(int *done, float dt) {
    if (D_0039C5A4 == 0) {
        SPR(int, 0xD60) = 10;
        func_001CEE10((struct FxN2 *)TDC_FX, 0x128, (u8 *)D_0039C4C0 + 0x1C0, 0, 0x225);
        func_00244890(0xB, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0039C5A8 = 0.0f;
        D_0039C5A4++;
    }
    if (D_0039C5A4 == 1 && 30.0f < D_0039C5A8) {
        D_0039C5A8 = 0.0f;
        D_0039C5A4++;
    }
    if (D_0039C5A4 == 2) {
        func_001BF590(0, 6, 0xFF);
        func_002445C0();
        func_00244E70();
        D_0039C5A0 = 0;
        D_0039C5A8 = 0.0f;
        D_0039C5A4++;
    }
    *done = D_0039C5A0;
    D_0039C5AC += dt;
    D_0039C5A8 += dt;
    return D_0039C5AC - dt < 88.0f;
}

//@ func_001DE780 0x1de780
void func_001DE780(void) {
    TDC_FX->f38 |= 8;
    D_004E2F70[0] |= 0x100000;
    tdc_mode_req(0xE);
    tdc_mode_step();
}

//@ func_001DE860 0x1DE860
static void func_001DE860(void) {
    D_0039C5AC = 0.0f;
    D_0039C5A8 = 0.0f;
    D_0039C5A0 = 1;
    D_0039C5A4 = 0;
}

/* ---- s12: 0x1de880, gp-relative floats */
//@ func_001DE880 0x1de880
int func_001DE880(float t) {
    D_0039C5A0 = 0;
    D_0039C5AC += t;
    D_0039C5A8 += t;
    return 0;
}
