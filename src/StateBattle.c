/* StateBattle.c -- 0x1D8470-0x1DB650 (33 functions, 0x31E0 bytes).
   The battle state (state-table entries at .rodata 0x374400.., the per-frame update, the start /
   end set-ups). Written from scratch in staging (batch 59, docs/notes/batch59.md), promoted into
   the build in batch 60 (docs/notes/batch60.md). Functions tagged "//@ name 0xADDR".

   Status: all 33 functions MATCH (func_001D9880 0x560 added in batch 65, func_001D8B50 0x3D0 VU0
   in batch 81 from batch 80's fix file, func_001D9530 in batch 309). `static`: func_001D8970 (its caller
   func_001D9300 passes dt on to func_001D8B50 in f12 without reloading it). No pragmas.
   Globals called from outside: the state table in .rodata 0x374400..0x3744DC (asm data) and
   func_001D8860 / 0x1D8900 / 0x1D9150 / 0x1DA950 / 0x1DABD0 (StateDemo.c, include/StateBattle.h)
   / 0x1DB2E0 / 0x1DB380.

   Data the C emits (config/units.csv rodata 0x37AEE8-0x37AF20): the string "StateBattle.c"
   (func_001D9530) and jtbl_0037AF00 (func_001DA050, 8 words).
   Data used through externs:
     .bss  0x581C70-0x581C80  D_00581C70, the unit's work block (BtlWork, 0x10)
     .sbss 0x39C590-0x39C5A0  D_0039C590 (f32[2] timers), D_0039C598 (u32[2] counters)
     .rodata 0x37AE40          D_0037AE40 (u8[0xA7] table of func_001D8A10, kept extern) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "vu0.h"
#include "linkdata.h"     /* func_00102930 / 0x102960 / 0x102E90 / 0x1026A0 */
#include "effect.h"       /* func_001CE350 / 0x1CE480 / 0x1CEB30 / 0x1CF1F0 */
#include "SeManager.h"    /* func_002447C0 / 0x244890 */
#include "SceneTitle.h"   /* func_002A6DE0 */
#include "SecretsScene.h" /* func_001FA4E0 */
#include "tu_0017BFE0.h"  /* func_0017C020 / 0x17C170 / 0x17C250 */
#include "Stage.h"        /* func_00196100 */
#include "SceneLoading.h" /* func_003550D0 */
#include "MotionManager.h" /* D_004C4360 / D_004C45A0 (Flags4C4360), func_00177A20 .. func_00179AD0 */
#include "StgTexture.h"   /* func_001FCB90 */
#include "ev_config.h"    /* func_00217750 */
#include "tu_001DDC50.h"  /* func_001DE640 / 0x1DE780 / 0x1DE880 */
#include "Field.h"        /* func_0018C9A0 / 0x18CB40 / 0x18CBC0 (batch 67) */
#include "ModelManager.h" /* func_001C55F0 (batch 67) */
#include "RelayCamera.h"  /* func_00343B20 .. func_00343F20 (batch 67) */
#include "tu_00161620.h"  /* func_00161FA0 (batch 67), func_001645D0 (batch 127) */
#include "DistantView.h"  /* func_0023AC90 .. func_0023BA50 (batch 67) */
#include "ModelSugo6.h"   /* func_002E8A90 / 0x2E8CA0 / 0x2E9140 (batch 67) */
#include "PartsSugo6.h"   /* func_00292EA0 / 0x293B20 / 0x29C000 (batch 67) */
#include "StateDemo.h"    /* func_001C5F10 / 0x1C5F90 / 0x1C5FC0 (batch 67) */
#include "sc_ctrl.h"      /* func_00181F90 .. func_00185AC0 (batch 67) */
#include "MiniMap.h"      /* func_0021CB20 / 0x21CBC0 / 0x21DA50 / 0x21DB60 (batch 87) */
#include "StgAmbient.h"   /* func_0021F700 / 0x21F920 / 0x21F9B0 / 0x21FE00 (batch 89) */
#include "StateBattle.h"
#include "tu_001D5740.h"   /* func_001D83F0 (batch 117; was in types.h) */
#include "tu_00250FD0.h"   /* func_002526A0 / 0x252940 / 0x252D40 (batch 167) */
#include "tu_002DBD20.h"   /* func_002DBF60 (batch 251) */
#include "tu_00342260.h"   /* func_00343410 / 0x3434B0 / 0x343530 / 0x3435A0 (batch 173) */
#include "sugoroku.h"      /* func_0028A490 (batch 227) */
#include "tu_0024A2C0.h"   /* func_0024A580 (batch 243) */
#include "tu_0031DDD0.h"   /* func_0031DFC0 / func_0031EAC0 (batch 245) */
#include "tu_0028AFD0.h"    /* func_0028AFD0, func_0028C210 */

/* MODE_NONE, Mode39C894 D_0039C894: include/types.h */

/* ---- types ---- */

/* .bss 0x581C70: the unit's work block */
typedef struct {
    u8 f0;          /* 0x0 D_00581C70 sub-state (func_001DA050's jump table, 0..7) */
    u8 pad1;
    u16 f2;         /* 0x2 D_00581C72 countdown */
    void *f4;       /* 0x4 D_00581C74 loaded file (freed by func_001D92C0) */
    u8 f8;          /* 0x8 D_00581C78 load started */
    u8 f9;          /* 0x9 D_00581C79 effects set up */
    u8 fA;          /* 0xA (D_00581C79 + 1) side of the first chara */
    u8 fB;          /* 0xB D_00581C7B */
    u8 padC[4];
} BtlWork;
extern BtlWork D_00581C70;
#define W D_00581C70

/* the game state block through a cast view (func_001D8F20 needs the offsets kept in the
   loads): types.h GameState, GsPlayer f08 / f0C / f42 */
#define BGS ((GameState *)&D_004DEAB0)

/* the pads at 0x43FA00 (Pad68 D_0043FA00[]) and padn_ok / padn_trig: types.h */

/* MotSet (tu_00151020.c) as far as this unit reads it */
typedef struct {
    u8 pad0[0x1C];
    u8 f1C;         /* 0x1C character id */
} BtlMot;

/* the two cameras at 0x4C4130 (Rec240 D_004C4130[]) and the two 0xF0 records at 0x4C3F50
   (Rec0F0 D_004C3F50[]): types.h */

#define CH(k) ((Chara *)((u8 *)D_00484350 + (k) * 0x630))

/* ---- variables ---- */

extern f32 D_0039C590[2];       /* .sbss timers */
extern u32 D_0039C598[2];       /* .sbss counters (<= 9999) */
extern int D_0039C4C4;          /* .sbss */
/* D_0039C650, D_0039C640 (tested for NULL), D_0039BF80, D_0039C890, D_004E2F80, D_004E2FAC
   (int: compared signed here), D_004C4130 (Rec240), D_004C3F50 (Rec0F0): types.h;
   D_0057E1B0: effect.h (batch 60) */
extern const u8 D_0037AE40[];   /* .rodata u8[0xA7] */
extern u8 D_004E5973[];
extern u8 D_004E5A9B[];
extern u8 D_004E5BC3[];
extern u32 D_004F59F8[];        /* D_004E5BE0.e[0] + 0xB8 */
extern u32 D_004F5AB8[];        /* D_004E5BE0.e[1] + 0xB8 */
extern void *D_0057E58C[];

/* ---- functions ---- */

/* other units (func_001BF220 / func_00102380 / func_0015FFF0: types.h; func_00177A20 /
   func_00177C30 / func_00178CC0 / func_00179AD0: MotionManager.h; func_001CF320 /
   func_001CF4E0: effect.h; func_001FCB90: StgTexture.h; func_00217750: ev_config.h;
   func_002A8790 / func_002A8CB0: SceneTitle.h; func_001FA2B0 .. func_001FA660:
   SecretsScene.h; func_001DE640 / 0x1DE780 / 0x1DE880: tu_001DDC50.h). Batch 67 moved the
   56 functions of other C units (defined there, or INCLUDE_ASM in a C unit) to the owners'
   headers included above; the camera functions take MotionManager.h's MmCam (cast). Left
   here: the functions of asm-only units. */
void func_00204730(void);
void func_00255030(void);
/* func_001A4460: types.h (batch 77; int) */
void func_002AF830(void);
int func_0016BBD0(Chara *c);
int func_001C5EE0(int k);
void func_001C32E0(void);
/* func_00343410 / 34B0 / 3530 / 35A0: tu_00342260.h (batch 173; func_00343530 was in types.h) */
void func_00221AA0(void);
void func_00204A20(void);
void func_001A4F70(void);
void func_00204350(void);
void func_00254E80(void);
void func_001DE8B0(void);       /* tu_001DE8B0 */

/* this unit, defined later or still asm (func_001DABD0: StateBattle.h) */
static void func_001D8B50(f32 t);
static int func_001D9530(f32 dt);
static void func_001D92C0(void);
static void func_001DA460(void);
static void func_001DA510(void);
static void func_001DA680(int a, int b);
/* func_001DA950: StateBattle.h (batch 123) */
void func_001DAA90(void);

/* ---- helpers ---- */

/* request mode m unless one is pending */
static inline void mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (as SceneChapterTitle.c 0x355E30 / 0x355FE0) */
static inline void mode_step(void) {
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

/* the stage info record's texture set of the current stage; the mode word is read again
   through its block (D_004DEAB0.f4310, a second symbol for D_004E2DC0: MWCC loads it again,
   as the original does after stg_cur()) */
static inline int stg_f2(void) {
    int k = stg_cur();
    Info64 *r;
    if (D_004DEAB0.f4310 == 2) {
        k = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        k = 0x55;
    }
    r = &D_004C7844[0][k];
    return r->f2;
}

/* padn_ok / padn_trig (the pads at 0x43FA00 by index): types.h (batch 60) */

/* flag word bits 0x400000 set, 0x800000 and 0x2000000 clear (a macro: an inline returning
   the `&&` materialises 0/1) */
#define F70_22(f) (((f) & 0x400000) && !((f) & 0x800000) && !((f) & 0x2000000))

//@ func_001D8470 0x1D8470
static void func_001D8470(void) {
    func_001D83F0();
    func_00245970();
    func_001BF220();
    func_003434B0();
    func_0021CBC0();
    func_00204730();
    func_00177C30();
    func_0021F920();
    func_0023BA50();
    func_00343B20();
    mode_req(0x12);
    mode_step();
    func_00102380(0);
}

//@ func_001D8590 0x1D8590
static void func_001D8590(void) {
}

//@ func_001D85A0 0x1D85A0
static void func_001D85A0(void) {
    switch (D_004E2F80[0]) {
    case 9:
        func_00245970();
        func_00255030();
        func_0021CBC0();
        func_00204730();
        func_00177A20();
        func_001A4460();
        mode_req(8);
        break;
    case 8:
        func_001D8470();
        mode_req(0x12);
        break;
    default:
        func_001D8470();
        mode_req(0x12);
        break;
    }
    mode_step();
}

//@ func_001D8740 0x1D8740
static void func_001D8740(void) {
    func_00102960();
    func_00102930(1);
    func_001D92C0();
    func_00184EA0();
    func_00245970();
    func_001BF220();
    func_0021CBC0();
    func_00204730();
    func_00177A20();
    func_001CE460();
    func_00102380(0);
    mode_req(0x16);
    mode_step();
}

//@ func_001D8860 0x1D8860
void func_001D8860(void) {
    func_00102960();
    func_00102930(1);
    func_002A8ED0();
    func_003434B0();
    func_00217750();
    func_0023BA50();
    func_002AF830();
    func_0021F920();
    func_001CE480();
    func_00184F10();
    func_001942F0();
    func_0018CB40();
    func_001BF220();
    func_00177C30();
    func_00292EA0();
    func_00293B20();
}

//@ func_001D8900 0x1D8900
void func_001D8900(int i, int n) {
    D_0039C598[i] += n;
    D_0039C598[i] = MIN(D_0039C598[i], 9999);
    D_0039C590[i] = 90.0f;
}

//@ func_001D8950 0x1D8950
void func_001D8950(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_0039C598[i] = 0;
        D_0039C590[i] = 0.0f;
    }
}

//@ func_001D8970 0x1D8970
static void func_001D8970(f32 dt) {
    int i;
    if (D_0039C4A8 == 0 && !(D_004E2F70[0] & 0x14280000)) {
        for (i = 0; i < 2; i++) {
            if (D_0039C590[i] > 0.0001f && !D_00484350[i].b19C_1) {
                D_0039C590[i] -= dt;
                if (D_0039C590[i] <= 0.0001f) {
                    D_0039C598[i] = 0;
                    D_0039C590[i] = 0.0f;
                }
            }
        }
    }
}

//@ func_001D8A10 0x1D8A10
static void func_001D8A10(void) {
    int id;
    if (func_001FA4E0()) {
        D_0039C4C4 = 0x14;
        return;
    }
    if (D_004E2F70[0] & 2) {
        D_0039C4C4 = 0x1E;
        return;
    }
    id = stg_f2();
    if (id < 0xA7) {
        int v = D_0037AE40[id];
        if (D_004E2F70[0] & 0x400000) {
            v -= 5;
        }
        if (D_0039C4A8) {
            v -= 5;
        }
        if ((u32)v < 0x34) {
            D_0039C4C4 = v;
        }
    } else {
        D_0039C4C4 = 0x33;
    }
}

/* func_001D8B50 (0x3D0, VU0; batch 80 fix file, applied in batch 81): per player i (0, 1) whose camera
   flag (D_004C4130[i] + 0x230 bit 0) is set: unless the unit flags (D_004E5BE0.e[i] + 0xB8) have 0x10
   or 2, the analog stick bytes 8 / 9 of the pad (-0x80, negated; |v| > 0x40 = used, / 128) go into
   a zeroed vector, flipped unless the pad bit 3 of 0x64 is set; a squared xz length (vu0Distance2XZ
   against the scratchpad vector) over 0.0001 passes it to func_002DBF60; then func_001645D0(&D_004C3F50[i],
   t, 60.0f). What the C needed (docs/notes/batch80.md): `QVec v = {0};` (the NULL-tested byte clear
   loop), `(u32)i` for e[i] / CH(i) (no IVs), `btl_ly((u32)k)` (the pad address recomputed), the
   bit-3 byte pointer formed before padn_ok. */
/* the cameras' flag byte at 0x230 (types.h Rec240 = QVec m[4] + pad) */
typedef struct {
    QVec m[4];
    u8 pad40[0x230 - 0x40];
    Flags4C4360 f230;   /* 0x230 (MotionManager.h: D_004C4360 / D_004C45A0 for cameras 0 / 1) */
} BtlCam;
/* types.h Pad68 seen by this function: the analog stick bytes and the bits of 0x64 */
typedef struct {
    u8 b0 : 1;          /* 0x64 bit 0 (padn_ok's `f64 & 1`) */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;          /* bit 3: stick not inverted */
    u8 rest : 4;
} BtlPadBits;
typedef struct {
    u8 pad0[8];
    u8 lx;              /* 0x08 */
    u8 ly;              /* 0x09 */
    u8 pad0A[0x64 - 0xA];
    BtlPadBits bits;    /* 0x64 */
    u8 f65;             /* 0x65 */
    u8 pad66[2];
} BtlPad;
int func_0011BAB0(int x);                       /* abs (owner asm; im_manager.c has the same) */
/* func_002DBF60: tu_002DBD20.h (batch 251; was `(int a, QVec *v)`) */
/* func_001645D0: tu_00161620.h (batch 127) */
/* stick bytes of pad k, 0x80 = centre when the pad is not ready */
static inline u8 btl_lx(int k)
{
    if (padn_ok(k)) {
        return ((BtlPad *)&D_0043FA00[k])->lx;
    }
    return 0x80;
}
static inline u8 btl_ly(int k)
{
    if (padn_ok(k)) {
        return ((BtlPad *)&D_0043FA00[k])->ly;
    }
    return 0x80;
}
/* pad k's bit 3 of 0x64 (the byte's address is formed before padn_ok) */
static inline int btl_inv(int k)
{
    BtlPadBits *b = &((BtlPad *)&D_0043FA00[k])->bits;
    if (padn_ok(k)) {
        return b->b3 == 1;
    }
    return 0;
}

//@ func_001D8B50 0x1d8b50
static void func_001D8B50(f32 t)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (((BtlCam *)&D_004C4130[i])->f230.b0) {
            u32 f = *(u32 *)&D_004E5BE0.e[(u32)i].data[0xB8];
            if (!(f & 0x10) && !(f & 2)) {
                QVec v = {0};
                int x;
                int z;
                int k;
                k = D_004DEAB0.pl[i].f42;
                x = -(btl_lx(k) - 0x80);
                z = -(btl_ly((u32)k) - 0x80);
                if (func_0011BAB0(x) > 0x40) {
                    v.x = (f32)x / 128.0f;
                }
                if (func_0011BAB0(z) > 0x40) {
                    v.z = (f32)z / 128.0f;
                }
                if (!btl_inv(D_004DEAB0.pl[i].f42)) {
                    v.x *= -1.0f;
                    v.z *= -1.0f;
                }
                if (!(vu0Distance2XZ(&v, (void *)0x700000C0) <= 0.0001f)) {
                    if ((CH((u32)i)->m.f30->f18 & 0x20100) && v.z < 0.0f) {
                        v.z *= 0.25f;
                    }
                    func_002DBF60((T2DBCam *)D_004C3F50[i].f0, &v);
                }
            }
            func_001645D0((T161Rec *)&D_004C3F50[i], t, 60.0f);
        }
    }
}

//@ func_001D8F20 0x1D8F20
static void func_001D8F20(void) {
    Chara *c = D_00484350;
    int i;
    for (i = 0; i < 2; i++, c++) {
        if (c->b198_1 && c->f11C) {
            Chara *t = func_0024A580(c);
            if (t) {
                func_002526A0(i, t->f14E);
            }
            if (c->b19D_2) {
                func_00252940(i, c->f14E, c->m.f30->f18 & 0x8000000);
            }
            if (func_0016BBD0(c)) {
                u8 k = c->f110 ? ((BtlMot *)c->f110)->f1C : 0x3E;
                if (func_001C5EE0(k)) {
                    func_00252D40(i, c->f14E);
                }
            }
            if (c->b19F_6) {
                func_00252940(i, c->f14E, 1);
            }
            if (D_0039C598[i] < 10000) {
                BGS->pl[i].f08 = D_0039C598[i];
                if (BGS->pl[i].f0C < D_0039C598[i]) {
                    BGS->pl[i].f0C = D_0039C598[i];
                }
            }
        }
    }
}

//@ func_001D9090 0x1D9090
static void func_001D9090(void) {
    W.f0 = 0;
    D_004E2F70[0] |= 0x10000;
    D_004E2F70[0] &= ~0x20000;
    D_004E2F70[0] &= ~0x40000;
    D_004E5973[0] &= 0x7F;
    D_004E5A9B[0] &= 0x7F;
    D_004E5BC3[0] &= 0x7F;
    D_0039BF80 = 8;
    if (D_0039C894.prev == 0xF) {
        func_001BF590(1, 6, 0x80);
    }
    W.f4 = 0;
    W.fB = 0;
}

//@ func_001D9150 0x1D9150
void func_001D9150(void) {
    D_004E5973[0] |= 0x80;
    D_004E5A9B[0] |= 0x80;
    D_004E5BC3[0] |= 0x80;
    D_004E2F70[0] &= ~0x10000;
    if (D_004E2F70[0] & 0x10) {
        func_001DA950();
        func_0015FFF0(D_004E2F80[0] == 5);
        mode_req(0x1B);
        mode_step();
        func_001C5F10();
        func_001C5F90();
        func_002A6DE0();
    } else {
        func_001D92C0();
    }
    W.fB = 0;
}

//@ func_001D92C0 0x1D92C0
static void func_001D92C0(void) {
    if (W.f4) {
        func_00102E90(W.f4);
        W.f4 = 0;
    }
}

//@ func_001D9300 0x1D9300
static void func_001D9300(f32 dt) {
    func_0021DA50(dt);
    func_00193C00(dt);
    SPR(int, 0xD60) = 0;
    func_001C32E0();
    func_001832F0();
    {
        u32 f = D_004E2F70[0];
        if (!(f & 0x10)) {
            if (f & 2) {
                if (!(D_004F59F8[0] & 0x10)) {
                    D_0039C4C0 = &D_004C4130[0];
                    func_001769A0(0);
                }
                if (!(D_004F5AB8[0] & 0x10)) {
                    D_0039C4C0 = &D_004C4130[1];
                    func_001769A0(1);
                }
                D_0039C4C0 = &D_004C4130[0];
            } else if (!(D_004F59F8[0] & 0x10)) {
                D_0039C4C0 = &D_004C4130[0];
                func_001769A0(0);
            }
        }
    }
    func_00177CB0(dt);
    func_001D8970(dt);
    func_001D8B50(dt);
    func_00343530(D_0039C4A8 ? 0.25f * (dt * D_0039BF7C) : dt * D_0039BF7C);
    func_001CF1F0();
    func_0021FE00();
    if (F70_22(D_004E2F70[0])) {
        if (!func_00343CA0(dt)) {
            func_00343F20();
            D_004E2F70[0] &= ~0x400000;
        }
    }
    if (!(D_004E2F70[0] & 0x4000000) || (D_004E2F70[0] & 8)) {
        int n = MIN(D_004E2FAC[0] + 1, 0x34BC0);
        int z;
        D_004E2FAC[0] = n;
        z = !(n < D_004E2FB0[0]);
        if (z) {
            func_00181F90();
        }
    }
}

/* the per-frame step of a battle's end (state 7): loads chara 0's or chara 1's file and starts
   its effect; 1 = the countdown is over */
//@ func_001D9530 0x1d9530
static int func_001D9530(f32 dt) {
    Chara *p;
    func_00193C00(dt);
    p = D_00484350;
    p->f13C = 0;
    vu0Normalize(&p->f1D0, (void *)0x700000C0);
    p = &D_00484350[1];
    p->f13C = 0;
    vu0Normalize(&p->f1D0, (void *)0x700000C0);
    func_00177CB0(dt);
    func_001D8B50(dt);
    func_00343530(D_0039C4A8 ? 0.25f * (dt * D_0039BF7C) : dt * D_0039BF7C);
    func_001CF1F0();
    func_0021FE00();
    if (!W.f8 && func_00102930(0)) {
        Chara *c = D_00484350;
        int id;
        if (func_0016B260(c)) {
            W.fA = 1;
            id = ((GameState *)&D_004DEAB0)->pl[c->f14E].chara;
        } else {
            c = &D_00484350[1];
            id = ((GameState *)&D_004DEAB0)->pl[c->f14E].chara;
            W.fA = 0;
        }
        W.f4 = func_001026A0(1, id + 0xBC, 0, 0, 0, 0, "StateBattle.c", 0x1F7);
        func_00102930(0);
        W.f8 = 1;
    } else if (!W.f9 && func_00102930(0)) {
        if (D_0057E58C[0] == 0) {
            u8 *b = W.f4;
            D_0057E58C[0] = b + ((int *)b)[1];
            func_001CF4E0(0xF3);
        }
        SPR(int, 0xD60) = 5;
        if (W.fA) {
            u8 *b = W.f4;
            D_0057E1B0[0] = b + ((int *)b)[2];
            D_0057E1B0[2] = b + ((int *)b)[3];
            func_001CEB30(0xF3, (u8 *)D_004C4130 + 0x1C0, 0, 0x80264);
        } else {
            u8 *b = W.f4;
            D_0057E1B0[1] = b + ((int *)b)[2];
            D_0057E1B0[3] = b + ((int *)b)[3];
            func_001CEB30(0xF3, (u8 *)&D_004C4130[1] + 0x1C0, 0, 0x802A4);
        }
        SPR(int, 0xD60) = 0;
        W.f9 = 1;
    }
    if (W.f9 && W.f2) {
        W.f2--;
    }
    return W.f2 == 0;
}

//@ func_001D9880 0x1D9880
static int func_001D9880(void) {
    u32 f = D_004E2F70[0];
    if (f & 0x20000000) {
        W.f2 = 300;
        W.f0 = 7;
        W.f8 = 0;
        W.f9 = 0;
        W.f4 = 0;
        return 1;
    }
    if (f & 0x8000000) {
        switch (D_004E2F80[0]) {
        case 0:
        case 3:
        case 4:
            if ((f & 8) && D_004E2DC8[0] < 6) {
                mode_req(0xD);
                func_001BF590(0, 6, 8);
                W.f0 = 6;
            } else if (func_00102930(0)) {
                if (W.fB == 0) {
                    func_0031DFC0(0);
                    func_001DDC50(0);
                    W.fB = 1;
                } else if (func_0017C020()) {
                    int b = func_0017C250();
                    if (b == 0x1F || b == 0x21) {
                        func_001014A0(1);
                        D_004E2F70[0] |= 0x100000;
                        D_0039C890[0] = 1;
                        mode_req(0xE);
                        mode_step();
                    }
                } else if (D_004E2F80[0] == 0) {
                    func_0017C170(0x1F);
                } else {
                    func_0017C170(0x21);
                }
            }
            break;
        case 5:
        case 6:
            if ((f & 0x10) && func_00102930(0)) {
                mode_req(0x1B);
                func_001BF590(0, 6, 8);
                W.f0 = 6;
            }
            break;
        default:
            if (f & 4) {
                mode_req(0xC);
            } else if (f & 8) {
                mode_req(0xD);
            } else {
                mode_req(0xB);
            }
            func_001BF590(0, 6, 8);
            W.f0 = 6;
            break;
        }
        return 1;
    }
    if (f & 0x800000) {
        W.f0 = 2;
        return 1;
    }
    if (f & 0x2000000) {
        W.f0 = 3;
        return 1;
    }
    if (f & 0x80000) {
        W.f0 = 4;
        return 1;
    }
    if (f & 0x200000) {
        W.f0 = 5;
        return 1;
    }
    if (f & 0x100000) {
        D_0039C890[0] = 1;
        mode_req(0xE);
        mode_step();
        return 1;
    }
    return 0;
}

//@ func_001D9DE0 0x1D9DE0
static int func_001D9DE0(void) {
    int t0 = padn_trig(BGS->pl[0].f42);
    u32 f = D_004E2F70[0];
    int t1;
    if (f & 2) {
        t1 = padn_trig(BGS->pl[1].f42);
    } else {
        t1 = 0;
    }
    if ((t0 & 0x800) || (t1 & 0x800)) {
        if (f & 0x10) {
            D_004E2F80[0] = 6;
            D_004E2F70[0] |= 0xC000000;
        } else if (!(f & 0x4000008)) {
            func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_0039C890[0] = 1;
            mode_req(0xF);
            if (t0 & 0x800) {
                D_004E2F70[0] = (D_004E2F70[0] | 0x20000) & ~0x40000;
            } else if (t1 & 0x800) {
                D_004E2F70[0] = (D_004E2F70[0] & ~0x20000) | 0x40000;
            }
            func_001BF590(0, 6, 0x80);
            W.f0 = 6;
            return 1;
        }
    }
    return 0;
}

//@ func_001DA050 0x1DA050
static int func_001DA050(f32 dt) {
    switch (W.f0) {
    case 6:
        if (!ready_4E5BCE()) {
            mode_step();
        }
        break;
    case 0:
        if (ready_4E5BCE()) {
            func_001D9300(dt);
            break;
        }
        W.f0 = 1;
    case 1:
        if (!func_001D9DE0()) {
            func_001D9300(dt);
            func_001D9880();
        }
        break;
    case 2:
        if (!func_001FA370(dt)) {
            D_004E2F70[0] &= ~0x800000;
            func_001FA2B0();
            W.f0 = 1;
        }
        D_0039BF80 = 8;
        break;
    case 3:
        if (!func_001FA370(dt)) {
            D_004E2F70[0] &= ~0x2000000;
            func_001FA2B0();
            W.f0 = 1;
        }
        D_0039BF80 = 8;
        break;
    case 4: {
        int done;
        if (!func_001DE640(&done, dt)) {
            D_004E2F70[0] &= ~0x80000;
            func_001DE780();
            W.f0 = 1;
        }
        if (done) {
            func_001D9300(dt);
        }
        break;
    }
    case 5:
        if (!func_001DE880(dt)) {
            D_004E2F70[0] &= ~0x200000;
            func_001DE8B0();
            W.f0 = 1;
        }
        break;
    case 7:
        if (func_001D9530(dt)) {
            D_004E2F70[0] &= ~0x20000000;
            if (D_004E2F70[0] & 8) {
                mode_req(0xD);
            } else if (D_004E2F70[0] & 4) {
                mode_req(0xC);
            } else {
                mode_req(0xB);
            }
            func_001BF590(0, 6, 8);
            func_002447C0();
            D_004E2F70[0] |= 0x8000000;
            W.f0 = 6;
        }
        break;
    }
    return 1;
}

//@ func_001DA410 0x1DA410
static void func_001DA410(void) {
    func_001D8F20();
    func_001D8A10();
    SPR(int, 0xD60) = 0;
    func_00178440();
    func_00193BC0();
    func_001CF320();
    func_00245AD0();
}

//@ func_001DA460 0x1DA460
static void func_001DA460(void) {
    func_00191550(0);
    D_0039C4C0 = &D_004C4130[0];
    func_0023B120();
    func_00196080();
    func_00196100();
    func_001FCB90();
    func_00178CA0();
    func_001FCC90();
    func_003435A0(0, 0);
    func_001CFAC0(0);
    func_001798F0();
    if (F70_22(D_004E2F70[0])) {
        func_00343D60();
    }
}

//@ func_001DA510 0x1DA510
static void func_001DA510(void) {
    func_0023B820(0);
    func_0023B820(1);
    func_001799A0(0);
    D_0039C650 = 0;
    D_0039C4C0 = &D_004C4130[0];
    func_00191550(2);
    func_00196080();
    func_00196100();
    func_001FCB90();
    func_001799A0(1);
    D_0039C4C0 = &D_004C4130[1];
    D_0039C650 = 1;
    func_00191550(3);
    func_00196080();
    func_00196100();
    func_001FCB90();
    func_001799A0(0);
    D_0039C650 = 0;
    D_0039C4C0 = &D_004C4130[0];
    func_00221AA0();
    func_00178CC0(0);
    func_001799A0(1);
    D_0039C4C0 = &D_004C4130[1];
    D_0039C650 = 1;
    func_00221AA0();
    func_00178CC0(1);
    func_001799A0(0);
    D_0039C650 = 0;
    D_0039C4C0 = &D_004C4130[0];
    func_00191550(2);
    func_001FCC90();
    func_003435A0(0, 1);
    func_001CFAC0(0);
    func_001799A0(1);
    D_0039C4C0 = &D_004C4130[1];
    D_0039C650 = 1;
    func_00191550(3);
    func_001FCC90();
    func_003435A0(1, 1);
    func_001CFAC0(1);
    func_00179AD0();
}

//@ func_001DA680 0x1DA680
static void func_001DA680(int a, int b) {
    if (a) {
        func_0023B820(0);
    }
    if (b) {
        func_0023B820(1);
    }
    if (a) {
        func_001799A0(0);
        D_0039C650 = 0;
        D_0039C4C0 = &D_004C4130[0];
        func_00191550(2);
        func_00196080();
        func_00196100();
        func_001FCB90();
    }
    if (b) {
        func_001799A0(1);
        D_0039C4C0 = &D_004C4130[1];
        D_0039C650 = 1;
        func_00191550(3);
        func_00196080();
        func_00196100();
        func_001FCB90();
    }
    if (a) {
        func_001799A0(0);
        D_0039C650 = 0;
        D_0039C4C0 = &D_004C4130[0];
        func_00178CC0(0);
    }
    if (b) {
        func_001799A0(1);
        D_0039C4C0 = &D_004C4130[1];
        D_0039C650 = 1;
        func_00178CC0(1);
    }
    if (a) {
        func_001799A0(0);
        D_0039C650 = 0;
        D_0039C4C0 = &D_004C4130[0];
        func_00191550(2);
        func_001FCC90();
        func_003435A0(0, 1);
        func_001CFAC0(0);
    }
    if (b) {
        func_001799A0(1);
        D_0039C4C0 = &D_004C4130[1];
        D_0039C650 = 1;
        func_00191550(3);
        func_001FCC90();
        func_003435A0(1, 1);
        func_001CFAC0(1);
    }
    func_00179AD0();
}

//@ func_001DA830 0x1DA830
static void func_001DA830(void) {
    u32 f = D_004E2F70[0];
    if (f & 2) {
        if (f & 0x800000) {
            if (func_001FA550()) {
                func_001DA460();
            } else {
                int a = func_001FA5E0(0);
                func_001DA680(a, func_001FA5E0(1));
            }
        } else {
            func_001DA510();
        }
    } else if (f & 0x800000) {
        if (!func_001FA660() || func_001FA550() || func_001FA5E0(1)) {
            func_001DA460();
        }
    } else {
        func_001DA460();
    }
    func_00204A20();
    func_0021DB60();
    if (D_004E2F70[0] & 0x10) {
        func_001C5FC0();
    }
}

//@ func_001DA950 0x1DA950
void func_001DA950(void) {
    if (!(D_004E2F70[0] & 0x10)) {
        D_004E2F80[0] = 7;
    }
    if (D_004E2DC0[0] == 3) {
        func_001D8740();
        func_002E9140(0);
        func_002E8CA0();
        func_001D8860();
        func_0029C000();
        func_0028C210();
        mode_req(0x1B);
        mode_step();
    } else {
        func_001D92C0();
        func_001D8470();
    }
}

//@ func_001DAA90 0x1DAA90
void func_001DAA90(void) {
    if (D_004E2F70[0] & 2) {
        func_0017A020((MmCam *)&D_004C4130[0], 0);
        func_00161FA0((T161Rec *)&D_004C3F50[0], &D_00484350[0], (T161Cam *)&D_004C4130[0]);
        D_004C4360.b0 = 1;
        func_0017A1F0((MmCam *)&D_004C4130[0]);
        func_0017A020((MmCam *)&D_004C4130[1], 1);
        func_00161FA0((T161Rec *)&D_004C3F50[1], &D_00484350[1], (T161Cam *)&D_004C4130[1]);
        D_004C45A0.b0 = 1;
        func_0017A1F0((MmCam *)&D_004C4130[1]);
    } else {
        func_00179EC0((MmCam *)&D_004C4130[0]);
        func_00161FA0((T161Rec *)&D_004C3F50[0], &D_00484350[0], (T161Cam *)&D_004C4130[0]);
        D_004C4360.b0 = 1;
        func_0017A1F0((MmCam *)&D_004C4130[0]);
    }
    D_0039C4C0 = &D_004C4130[0];
}

//@ func_001DABD0 0x1DABD0
void func_001DABD0(void) {
    if (D_004E2F7C[0] == 0) {
        func_001A4F70();
    }
    D_004E2F80[0] = 0;
    D_004E2F70[0] &= ~0xC000000;
    switch (D_004DEAB0.f4310) {
    case 2:
        D_004E2F70[0] |= 4;
        D_004E2F70[0] &= ~8;
        break;
    case 3:
        D_004E2F70[0] &= ~4;
        D_004E2F70[0] |= 8;
        break;
    default:
        D_004E2F70[0] &= ~4;
        D_004E2F70[0] &= ~8;
        break;
    }
    func_0021CB20(stg_cur());
    func_001CDD10(0);
    func_0018C9A0();
    func_0021F700();
    func_00194420();
    func_001C55F0();
    func_00185AC0();
    func_00185A80();
    func_0023AC90();
    func_002176E0();
}

//@ func_001DAD20 0x1DAD20
static void func_001DAD20(void) {
    int r;
    if (!func_00102930(0)) {
        *(volatile int *)&D_0039C894.next = 0x19;  /* not forwarded (the original stores and reloads it) */
        D_0039C894.req = D_0039C894.cur;
        mode_step();
        return;
    }
    func_003550D0();
    func_00102930(1);
    func_00101440(1);
    func_001CE200();
    func_001943A0();
    func_002A8DC0();
    func_0023ADC0();
    func_00185000();
    func_001DAA90();
    func_00204350();
    func_002459C0();
    func_00343410(stg_f2());
    func_00254E80();
    func_0021F9B0();
    func_002AF830();
    r = D_004E2F7C[0];
    D_004E2F7C[0] = 0;
    mode_req(0xA);
    mode_step();
    func_001D8950();
    D_0039C4A8 = 0;
    if (!r) {
        func_0031EAC0();
    }
    func_001BF590(1, 6, 8);
}

//@ func_001DAFC0 0x1DAFC0
static void func_001DAFC0(void) {
}

//@ func_001DAFD0 0x1DAFD0
static void func_001DAFD0(void) {
    if (!func_00102930(0)) {
        *(volatile int *)&D_0039C894.next = 0x19;  /* not forwarded (the original stores and reloads it) */
        D_0039C894.req = D_0039C894.cur;
        mode_step();
        return;
    }
    func_003550D0();
    func_00102930(1);
    func_00101440(1);
    func_0021CB20(stg_cur());
    func_001CE200();
    func_0018CBC0();
    func_001943A0();
    func_002A8DC0();
    if (D_004E2FA8[0] % 5) {
        func_00185A80();
    }
    func_00185000();
    func_001DAA90();
    func_00204350();
    func_00343410(stg_f2());
    func_00254E80();
    if (!D_0039C640) {
        func_0021F700();
    }
    func_0021F9B0();
    func_002AF830();
    func_002459C0();
    D_004E2F7C[0] = 0;
    mode_req(0xA);
    mode_step();
    func_001D8950();
    D_0039C4A8 = 0;
    func_001BF590(1, 6, 8);
}

//@ func_001DB2E0 0x1DB2E0
void func_001DB2E0(void) {
    D_004E2F80[0] = 0;
    D_004E2F70[0] &= ~0xC000000;
    D_004E2F70[0] &= ~4;
    D_004E2F70[0] |= 8;
    func_002A8790();
    func_001C55F0();
    func_002E8A90();
    func_0018C9A0();
    func_0021F700();
    func_00194420();
    func_00185AC0();
    func_002A8CB0(0);
    func_001CDD10(0);
    func_0023AC90();
    func_002176E0();
    func_00102930(0);
}

//@ func_001DB380 0x1DB380
void func_001DB380(void) {
    func_00102930(1);
    func_002A8DC0();
    func_001CE200();
    func_00343410(stg_f2());
    func_0021F9B0();
    func_002AF830();
}

//@ func_001DB460 0x1DB460
static void func_001DB460(void) {
    func_00101440(1);
    D_004E2F70[0] &= ~0xC000000;
    if (D_004E2E38[0] < 0x1A) {
        D_004E2F70[0] |= 2;
    } else {
        D_004E2F70[0] &= ~2;
    }
    func_0021F9B0();
    func_0023ADC0();
    func_001CE350();
    func_001943A0();
    func_00185A80();
    func_00185000();
    func_001DAA90();
    func_00204350();
    func_0021CB20(stg_cur());
    func_002459C0();
    if (D_004E2E38[0] < 0x1A) {
        func_0028A490(0);
        func_0028A490(1);
    }
    mode_req(0xA);
    mode_step();
    D_0039C4A8 = 0;
    func_001D8950();
    func_001BF590(1, 6, 8);
}
