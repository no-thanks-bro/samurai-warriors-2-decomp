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

/* ---- types ---- */

/* the module's boolean (materialised compare; parked func_0019D730) */
typedef enum { T19D_FALSE, T19D_TRUE } T19DBool;

/* a record of sc_ubase's table D_004C7850 (0x2C; sc_ubase.h UBaseRec) with the two name ids */
typedef struct {
    u16 f00;            /* 0x00 the family name (index into D_0037E520) */
    u16 f02;            /* 0x02 the name */
    u8 pad04[0x2C - 0x04];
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
extern u8 D_0037A347[];         /* .rodata: = D_00378680 + 0x1CC7, the money bonus per level (parked func_0019D730) */

/* ---- other units' functions ---- */

int func_0019CDF0(int a);       /* tu_0019CBE0 */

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

/* func_0019D730: NON-MATCHING (best 96.0% (the base rate converted from its register, ours folds 100.0f; the mask copies of b)), best attempt in nonmatching/tu_0019D020/func_0019D730.c */
INCLUDE_ASM("asm/nonmatchings/tu_0019D020", func_0019D730);

INCLUDE_ASM("asm/nonmatchings/tu_0019D020", func_0019DA50);
