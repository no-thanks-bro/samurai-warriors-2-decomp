/* tu_0019D020: written from scratch in staging (batch 238). The file map's rows tu_0019D020
   (0x19D020-0x19D310, 6 functions) and tu_0019D310 (0x19D310-0x19E2E0, 9 functions) are ONE
   source file: the .rodata row 0x377BA0-0x377BC0 holds the strings of both ("%s %s" of
   func_0019D020 / 0x19D120 / 0x19D260, "%s" of func_0019D410, "(%s)" of func_0019D4B0), one
   pool per object. Boundary: docs/notes/batch238.md, "Unit boundary".

   Names and stats: func_0019D020 / 0x19D0B0 / 0x19D120 / 0x19D260 write a unit's (two-part)
   name into a buffer from the string table D_0037E520 (sc_ubase's records: f02 the name, f00
   the family name; tu_0019CBE0's func_0019CDF0 maps the name id 0x297), func_0019D1E0 /
   0x19D220 / 0x19D310 / 0x19D340 read those two ids, func_0019D370 the title of a character
   by its level, func_0019D410 / 0x19D4B0 the stage's name / (place) by the game mode,
   func_0019D550 the best bonus of a character's rank table, func_0019D650 the bonus of kind k
   of a character's selected item, func_0019D730 adds a pick-up's money (or points) with the
   character's money bonus and shows its name. */

#include "common.h"
#include "types.h"          /* D_004DEAB0, D_004C7844, D_004E2DC0, D_004E2F70, D_004E0BF8,
                               D_004E2FC8, D_00378680, func_00120820, func_00120C98 */
#include "sc_ubase.h"       /* D_004C7850, func_0019A520 */
#include "tu_00250FD0.h"    /* func_002513E0 */
#include "macros.h"         /* MIN, MAX (func_0019DA50) */
#include "tu_001A1EB0.h"     /* func_001A5660 .. 0x1A5C80 */

/* ---- types ---- */

/* the module's boolean (materialised compare; func_0019D730) */
typedef enum { T19D_FALSE, T19D_TRUE } T19DBool;

/* the money / points rate in percent: an enum, so the front end does not fold a local holding it
   into its float conversion (func_0019D730, batch 296 Part B) */
typedef enum { T19D_RATE_BASE = 100 } T19DRate;

/* a record of sc_ubase's table D_004C7850 (0x2C; sc_ubase.h UBaseRec) with the two name ids */
typedef struct {
    u16 f00;            /* 0x00 the family name (index into D_0037E520) */
    u16 f02;            /* 0x02 the name */
    u8 pad04[0x09 - 0x04];
    u8 f09;             /* 0x09 the item id (func_0019DA50) */
    u8 pad0A[0x0C - 0x0A];
    s16 st[8];          /* 0x0C the eight stats, clamped (func_0019DA50) */
    u8 pad1C[0x28 - 0x1C];
    u32 f28;            /* 0x28 bit 31: being set up (func_0019DA50) */
} T19DRec;
#define T19D_REC(i) (&((T19DRec *)D_004C7850[0])[i])

/* a row of the rank table at D_00378680 + 0x1890 (12 bytes per character) */
typedef struct {
    u8 pad0[3];
    u8 k0;              /* 0x3 kind of the first bonus */
    u8 v0;              /* 0x4 its value */
    u8 k[3];            /* 0x5 kinds from rank 5 / 10 / 15 */
    u8 v[3];            /* 0x8 their values */
    u8 pad0B;
} T19DRow; /* 0xC */

/* the game state (D_004DEAB0) as func_0019D550 reads it: a byte per character, 0x2C apart */
typedef struct {
    u8 pad0000[0x1820];
    struct {
        u8 rank;        /* 0x1820 */
        u8 pad[0x2B];
    } e[1];
} T19DGs;

/* D_00378680: the characters' base stats and the item rates (tu_001A1EB0.c's T1ATbl;
   func_0019DA50) */
typedef struct {
    u32 cst[0x34][8];           /* 0x0000 the characters' base stats */
    u8 pad0680[0x1B98 - 0x680];
    u8 kind[0x28][8];           /* 0x1B98 [k][7] = the rate of item kind k */
} T19DTbl;
#define T19D_TBL ((T19DTbl *)D_00378680)

/* a character as tu_001A1EB0.c reads it: D_004DEAB0 + 4 + 0xEC * c (types.h GameChara + 4;
   tu_001A1EB0.c's T1AChr) */
typedef struct {
    u32 st[8];          /* 0x00 */
    int exp;            /* 0x20 */
    u8 lv;              /* 0x24 */
    u8 pad25[3];
    GcItem r[8];        /* 0x28 */
    u8 sel;             /* 0xC0 */
    u8 bon[0x28];       /* 0xC1 a byte per item kind: count in bits 0..6, bit 7 = off */
    u8 fE9;
    u8 fEA;
    u8 padEB;
} T19DChr; /* 0xEC */

/* the stats of a battle entry: D_004E5BE0.e[k] + 0x80 (types.h Obj4F5940; tu_00197AB0.c's
   T197Hp has hp / cur at 0x80 / 0x82) */
typedef struct {
    s16 hp;             /* 0x80 */
    u8 pad82[0x86 - 0x82];
    s16 f06;            /* 0x86 */
    u8 pad88[0x8A - 0x88];
    s16 f0A;            /* 0x8A */
    s16 f0C;            /* 0x8C */
    s16 f0E;            /* 0x8E */
    f32 f10;            /* 0x90 */
    f32 f14;            /* 0x94 */
} T19DSt;

/* the game state's player records (types.h GsPlayer, 0x48 at 0x4340) with the word at 0x3C */
typedef struct {
    u8 pad0000[0x4340];
    struct {
        int chara;              /* 0x00 */
        u8 pad04[0x3C - 0x04];
        s16 f3C;                /* 0x3C */
        u8 pad3E[0x48 - 0x3E];
    } pl[2];
} T19DGsPl;

/* D_00378680 + 0x1B18: a bonus per item id (func_0019D650) */
typedef struct {
    u8 pad0000[0x1B18];
    u8 b[1];
} T19DBon;

/* ---- data (extern) ---- */

extern char *D_0037E520[];      /* .rodata: name strings (another unit's; ScenePreBattle.c) */
extern char *D_00380A00[];      /* .rodata: character titles (another unit's) */
extern char *D_003814F0[];      /* .rodata: stage names (another unit's) */
extern char *D_0037FE40[];      /* .rodata: stage places (another unit's) */
extern u8 D_0037A347[];         /* .rodata: = D_00378680 + 0x1CC7, the money bonus per level (func_0019D730) */

/* ---- other units' functions ---- */

int func_0019CDF0(int a);       /* tu_0019CBE0 */
/* func_001A5660 .. 0x1A5C80 (a character's stat k with its items' bonuses): tu_001A1EB0.h (batch 241) */

/* ---- helpers ---- */

/* item byte b is set and not switched off (tu_001A1EB0.c's t1a_on) */
static inline int t19d_on(u8 b) {
    if (b == 0) {
        return 0;
    }
    return (b & 0x80) == 0;
}

/* one-instruction EE FPU min / max (as sc_ctrl.c's sc_fmin / sc_fmax) */
static inline float t19d_fmin(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float t19d_fmax(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* v limited to 1 .. n: `MIN(n, v)` gives the original's `slti n + 1` */
#define T19D_CLAMP(v, n) MAX(MIN(n, v), 1)

/* ---- code ---- */

//@ func_0019D020 0x19d020
char *func_0019D020(char *out, int a, int b)
{
    int c = func_0019CDF0(a);
    func_00120C98(out, D_0037E520[b]);
    if (c != b) {
        func_00120820((u8 *)out, "%s %s", out, D_0037E520[c]);
    }
    return out;
}

//@ func_0019D0B0 0x19d0b0
char *func_0019D0B0(char *buf, int n)
{
    T19DRec *r = T19D_REC(func_0019A520(n));
    func_00120C98(buf, D_0037E520[r->f02]);
    return buf;
}

//@ func_0019D120 0x19d120
char *func_0019D120(char *buf, int id)
{
    T19DRec *r = T19D_REC(func_0019A520(id));
    func_00120C98(buf, D_0037E520[r->f02]);
    if (r->f00 != r->f02) {
        func_00120820((u8 *)buf, "%s %s", buf, D_0037E520[func_0019CDF0(r->f00)]);
    }
    return buf;
}

//@ func_0019D1E0 0x19d1e0
u16 func_0019D1E0(int i)
{
    return T19D_REC(func_0019A520(i))->f02;
}

//@ func_0019D220 0x19d220
u16 func_0019D220(int i)
{
    return T19D_REC(func_0019A520(i))->f00;
}

//@ func_0019D260 0x19d260
char *func_0019D260(u8 *buf, int id)
{
    T19DRec *r = T19D_REC(id + 0x1A4);
    func_00120C98(buf, D_0037E520[r->f02]);
    if (r->f00 != r->f02) {
        func_00120820(buf, "%s %s", buf, D_0037E520[r->f00]);
    }
    return (char *)buf;
}

//@ func_0019D310 0x19d310
u16 func_0019D310(int i)
{
    T19DRec *r = T19D_REC(i + 0x1A4);
    return r->f02;
}

//@ func_0019D340 0x19d340
u16 func_0019D340(int i)
{
    T19DRec *r = T19D_REC(i + 0x1A4);
    return r->f00;
}

//@ func_0019D370 0x19d370
char *func_0019D370(int ch)
{
    u8 k;
    GameChara *c = &D_004DEAB0.chara[ch];
    int lv = c->f28;
    if (lv == 0x31) {
        k = ch * 6 + 5;
    } else {
        k = lv / 10 + ch * 6;
    }
    return D_00380A00[k];
}

//@ func_0019D410 0x19d410
char *func_0019D410(char *buf, int i)
{
    Info64 *r;
    if (D_004E2DC0[0] == 2) {
        i = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        i = 0x55;
    }
    r = &D_004C7844[0][i];
    func_00120820((u8 *)buf, "%s", D_003814F0[r->f04]);
    return buf;
}

//@ func_0019D4B0 0x19d4b0
char *func_0019D4B0(char *buf, int i)
{
    Info64 *r;
    if (D_004E2DC0[0] == 2) {
        i = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        i = 0x55;
    }
    r = &D_004C7844[0][i];
    func_00120820((u8 *)buf, "(%s)", D_0037FE40[r->f08]);
    return buf;
}

//@ func_0019D550 0x19d550
u8 func_0019D550(int i, int k)
{
    T19DRow *r = (T19DRow *)(D_00378680 + i * 12 + 0x1890);
    u8 rank = ((T19DGs *)&D_004DEAB0)->e[i].rank;
    u8 v = 0;
    int n;
    if (r->k0 == k && r->v0 > 0) {
        v = r->v0;
    }
    n = rank + 1;
    if (n >= 5) {
        if (r->k[0] == k && r->v[0] > v) {
            v = r->v[0];
        }
        if (n >= 10) {
            if (r->k[1] == k && r->v[1] > v) {
                v = r->v[1];
            }
            if (n >= 15) {
                if (r->k[2] == k && r->v[2] > v) {
                    v = r->v[2];
                }
            }
        }
    }
    return v;
}

//@ func_0019D650 0x19d650
s16 func_0019D650(int c, int k)
{
    GcItem it = ((GameChara *)&D_004DEAB0)[c].r[((GameChara *)&D_004DEAB0)[c].fC4];
    s16 v = 0;
    int j;
    for (j = 0; j < 8; j++) {
        if (k == it.v[j]) {
            v += it.v[8 + j];
        }
    }
    if (k == 2) {
        v += ((T19DBon *)D_00378680)->b[it.id];
    }
    return v;
}

//@ func_0019D730 0x19d730
int func_0019D730(int pl, int amt)
{
    T19DRate rate = 100; /* enum: the front end does not fold it into (f32)rate */
    int lv;
    int ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    int b;
    T19DBool ok;
    if (D_004E2F70[0] & 0x10) {
        return D_004E0BF8[0];
    }
    b = ((GameChara *)&D_004DEAB0)[ch].fC5[0x25];
    lv = 6;
    if (b == 0) {
        ok = 0;
    } else {
        ok = (b & 0x80) == 0;
    }
    if (ok) {
        b &= ~0x80;
        rate = rate + 10.0f * (f32)(u32)((u8)b * D_0037A347[0]);
        switch ((u32)(u8)b) {
        case 1:
            lv = 1;
            break;
        case 2:
            lv = 3;
            break;
        case 3:
            lv = 4;
            break;
        case 4:
            lv = 5;
            break;
        }
    }
    switch (amt) {
    case 5:
        func_002513E0((u8)pl, 0x10, lv);
        break;
    case 25:
        func_002513E0((u8)pl, 0x11, lv);
        break;
    case 50:
        func_002513E0((u8)pl, 0x12, lv);
        break;
    case 100:
        func_002513E0((u8)pl, 0x13, lv);
        break;
    case 200:
        func_002513E0((u8)pl, 0x14, lv);
        break;
    case 500:
        func_002513E0((u8)pl, 0x15, lv);
        break;
    case 2000:
        func_002513E0((u8)pl, 0x16, lv);
        break;
    }
    if (D_004E2DC0[0] == 2) {
        int v = amt * rate / 100;
        u64 s = (u64)v + D_004E2FC8[0];
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E2FC8[0] = s;
    } else {
        int v = amt * rate / 100;
        u64 s = D_004E0BF8[0] + (u64)(u32)v;
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E0BF8[0] = s;
    }
}

//@ func_0019DA50 0x19da50
/* a player's character into its battle record: the eight stats of the sc_ubase record 0x24E + a
   (clamped, while bit 31 of f28 says the record is being set up), the item id, the value at
   GsPlayer + 0x3C from the base stat 1 and the item bonuses, and with b the battle entry's
   stats. MATCH (batch 237, 6 runs): the side index as an enum local set in an if / else (the
   original's branches; `a == 0 ? 0 : 1` gives sltu), base declared before ch (the registers
   s4 / s3), the tu_001A1EB0 view `T19DChr *p` set after the division and read only for the
   item byte 1 (`addiu a1, s6, 4` in the delay slot, `lbu 0xC2(a1)`), the item record read as
   `*(GcItem *)((u8 *)c + c->fC4 * 19 + 0x2C)` (`addu v1, s6, v1`). */
void func_0019DA50(int a, int b)
{
    T19DSt *s;
    u32 base;
    int ch;
    T19DRec *r;
    GameChara *c;
    u32 d;
    T19DChr *p;
    s16 v;
    GcItem it;
    {
        T19DBool k;
        if (a == 0) {
            k = T19D_FALSE;
        } else {
            k = T19D_TRUE;
        }
        s = (T19DSt *)(D_004E5BE0.e[k].data + 0x80);
    }
    ch = ((T19DGsPl *)&D_004DEAB0)->pl[a].chara;
    r = T19D_REC(a + 0x24E);
    r->f28 |= 0x80000000;
    v = func_001A5660(ch);
    if (r->f28 & 0x80000000) {
        r->st[0] = T19D_CLAMP(v, 0x1AE);
    }
    if (b) {
        s->hp = v;
    }
    base = T19D_TBL->cst[ch][1];
    c = &D_004DEAB0.chara[ch];
    d = c->f08[0] / base;
    p = (T19DChr *)&c->f04;
    if (t19d_on(c->fC5[9])) {
        base += (s16)((u8)(c->fC5[9] & ~0x80) * T19D_TBL->kind[9][7] / d);
    }
    if (t19d_on(p->bon[1])) {
        base += (s16)((u8)(p->bon[1] & ~0x80) * T19D_TBL->kind[1][7] / d);
    }
    ((T19DGsPl *)&D_004DEAB0)->pl[a].f3C = base + (s16)(func_0019D650(ch, 1) / (int)d);
    v = func_001A5740(ch);
    if (r->f28 & 0x80000000) {
        r->st[1] = T19D_CLAMP(v, 0x1AE);
    }
    if (b) {
        s->f06 = v;
    }
    v = func_001A5820(ch);
    v = v - (0x15E - v) / 8;
    if (r->f28 & 0x80000000) {
        r->st[2] = T19D_CLAMP(v, 0x15E);
    }
    if (b) {
        s->f0A = T19D_CLAMP(v, 1000);
    }
    v = func_001A5900(ch);
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[3] = T19D_CLAMP(v, 300);
    }
    if (b) {
        s->f0C = T19D_CLAMP(v, 1000);
    }
    v = func_001A59E0(ch);
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[4] = T19D_CLAMP(v, 300);
    }
    if (b) {
        s->f0E = T19D_CLAMP(v, 300);
    }
    v = func_001A5AC0(ch);
    v = v / 3 + 80;
    if (r->f28 & 0x80000000) {
        r->st[5] = T19D_CLAMP(v, 300);
    }
    if (b) {
        s->f10 = t19d_fmax(t19d_fmin(0.1f * v, 24.0f), 1.0f);
    }
    v = func_001A5BA0(ch);
    v = v / 3 + 80;
    if (r->f28 & 0x80000000) {
        r->st[6] = T19D_CLAMP(v, 300);
    }
    if (b) {
        s->f14 = t19d_fmax(t19d_fmin(0.1f * v, 24.0f), 1.0f);
    }
    v = func_001A5C80(ch);
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[7] = T19D_CLAMP(v, 300);
    }
    it = *(GcItem *)((u8 *)c + c->fC4 * 19 + 0x2C);
    if (r->f28 & 0x80000000) {
        r->f09 = it.id;
    }
    r->f28 &= ~0x80000000;
}
