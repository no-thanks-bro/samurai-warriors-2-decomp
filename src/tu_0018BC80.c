/* tu_0018BC80: written from scratch as a staging file (batch 266). It holds the five file-map
   rows tu_0018BC80, tu_0018BDA0, tu_0018C1A0, tu_0018C230 and tu_0018C2C0 (0x18BC80-0x18C480,
   13 functions), between src/sc_ctrl.c (0x181EC0-0x18BC80) and src/tu_0018C480.c. One file:
   every function works on sc_ctrl.c's work area (the two unit groups D_004C91F0 = work + 0x19B0,
   the 24 flag pairs D_004C9328 = work + 0x1AE8) and all callers but one are in sc_ctrl.c.
   Boundary: docs/notes/batch266.md, "Unit boundary: tu_0018BC80".

   The two unit groups (records of 0x9C: six unit indexes, the count, the message id and the
   message text built by func_0018BDE0 from the message table and the units' names), the save
   / load of the groups and of the flag pairs (func_0018C1A0 / 1E0, func_0018C310 / 380), their
   reset (func_0018C280, func_0018C400) and the per-frame count of the flag pairs (0x18C2C0).

   Data used (docs/notes/batch266.md lists them):
   .rodata 0x377280-0x3772A0 (D_00377280 / 88 / 90, func_0018BDE0's three formats; extern here),
   .rodata 0x3772A0 (D_003772A0, func_0018C230's default message; extern here),
   .sdata 0x39BF88-0x39BF8B (D_0039BF88..8A: MWCC's own template of func_0018BDE0's local
   u8 c[3] = {3, 1, 4}, emitted by the C). */

#include "common.h"
#include "types.h"          /* Unit88, D_004E5BE0, D_00388EC0, stg_cur, func_00118E30, func_00120820,
                               func_00120C98, func_001914B0 */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "tu_0019D020.h"    /* func_0019D020 */

/* ---- types ---- */

/* a unit group (0x9C; ScenePreBattle.c PbGrp) */
typedef struct {
    int id[6];          /* 0x00 unit indexes into D_004E5BE0.unit */
    u8 n;               /* 0x18 entries */
    u8 f19;             /* 0x19 message id (0x3F = none) */
    u8 pad1A[2];
    char msg[0x80];     /* 0x1C */
} T18Grp;
extern T18Grp D_004C91F0[2];

/* sc_ctrl.c's work area (ScBlk) as these functions reach it */
typedef struct {
    int a;              /* +0 on */
    int b;              /* +4 frames on (stops at 0x7FFFFFFF) */
} T18Flag;
typedef struct {
    u8 pad0000[0x1AE8];
    T18Flag f1AE8[24];  /* 0x1AE8 (0x4C9328) */
} T18Blk;
extern T18Blk D_004C7840;

/* a unit's name record (sc_ubase's records as tu_0019D020.c reads them) */
typedef struct {
    u16 f0;             /* 0x00 family name */
    u16 f2;             /* 0x02 name (index into D_0037E520) */
} T18Name;

typedef struct {
    f32 x, z;
} T18Pt;

extern char *D_0037E520[];          /* .rodata name strings (another unit's) */
extern char *const D_00381AA0;      /* .rodata string pointers (another unit's) */
extern char *const D_00381AA4;
extern char *const D_00381AA8;
extern char *const D_00381AAC;
extern char D_00377280[];           /* .rodata formats of func_0018BDE0 */
extern char D_00377288[];
extern char D_00377290[];
extern char D_003772A0[];           /* .rodata func_0018C230's default message */

/* ---- prototypes ---- */

int func_0018BDA0(u16 id);   /* global: static, func_0018BDE0 falls to 66.7% (batch 259) */
static void func_0018C230(T18Grp *g);

/* ---- functions ---- */

/* unit i of group g: its index into *idx, its map point (the cell's centre for the unit of
   base record 0x215) through func_001914B0 into out */
//@ func_0018BC80 0x18bc80
void func_0018BC80(T18Grp *g, u32 i, int *idx, void *out)
{
    T18Pt t;

    if (i < g->n) {
        int k = g->id[i];
        Unit88 *u;
        *idx = k;
        u = &D_004E5BE0.unit[k];
        if ((UBaseRec *)u->info - D_004C7850[0] == 0x215) {
            t.x = 5000.0f * (int)u->f40.x + 2500.0f;
            t.z = 5000.0f * (int)u->f40.z + 2500.0f;
        } else {
            *(u64 *)&t = *(u64 *)((u->flags & 0x20000) ? u->f30 : u->f28);
        }
        func_001914B0(out, &t);
    }
}

/* 1 = name id has its own string (D_0037E520) */
//@ func_0018BDA0 0x18bda0
int func_0018BDA0(u16 id)
{
    if (id < 0x22C || (id > 0x23E && id < 0x28D)) {
        return 1;
    }
    return 0;
}

/* fill group a (0..0x1E: group 0, 0x1F..0x3E: group 1) with the six units b and build its
   message: message a + 0x168 of the table, its first character the count, the rest the
   format the six coloured unit names go into */
//@ func_0018BDE0 0x18bde0
void func_0018BDE0(u32 a, int *b)
{
    T18Grp *g = D_004C91F0;
    u8 c[3] = {3, 1, 4};
    int is6;
    int is15;
    u32 i;
    u8 *m;
    char *msg;
    u32 id;
    u8 col;
    char lines[6][0x80];
    char out[0x80];
    char tmp[0x80];

    /* the group 0 arm stores g again (kept: the original tests a < 0x1F twice) */
    if (a < 0x1F) {
        g = D_004C91F0;
    } else if (a >= 0x1F && a < 0x3F) {
        g++;
    } else {
        return;
    }
    g->f19 = a;
    switch (stg_cur()) {
    case 6:
        is6 = 1;
        is15 = 0;
        break;
    case 0xF:
        is6 = 0;
        is15 = 1;
        break;
    default:
        is15 = 0;
        is6 = 0;
        break;
    }
    id = a + 0x168;
    m = (u8 *)D_00388EC0[id];
    msg = g->msg;
    for (i = 0; i < 6; i++) {
        Unit88 *u = &D_004E5BE0.unit[b[i]];
        g->id[i] = b[i];
        if (u->flags & 0x400000) {
            col = 2;
            func_00120C98(out, D_00381AAC);
        } else if ((UBaseRec *)u->info - D_004C7850[0] == 0x215) {
            if (is6) {
                col = 2;
                func_00120C98(out, D_00381AA0);
            } else if (is15) {
                col = 2;
                func_00120C98(out, D_00381AA4);
            } else {
                col = c[0];
                func_00120C98(out, D_00381AA8);
            }
        } else {
            T18Name *nm = (T18Name *)u->info;
            u16 f2 = nm->f2;
            u16 f0 = nm->f0;
            col = c[u->f79];
            if (func_0018BDA0(f2)) {
                func_00120C98(out, D_0037E520[f2]);
            } else if (i == 0 && m[1] == '%') {
                func_0019D020(tmp, f0, f2);
                func_00120820((u8 *)out, D_00377280, tmp);
            } else {
                func_0019D020(tmp, f0, f2);
                func_00120820((u8 *)out, D_00377288, tmp);
            }
        }
        func_00120820((u8 *)lines[i], D_00377290, col, out);
    }
    g->n = m[0] - '0';
    func_00120820((u8 *)msg, (char *)m + 1, lines[0], lines[1], lines[2], lines[3], lines[4], lines[5]);
}

/* load the two groups from p */
//@ func_0018C1A0 0x18C1A0
u8 *func_0018C1A0(u8 *p)
{
    func_00118E30(D_004C91F0, p, sizeof(D_004C91F0));
    return p + sizeof(D_004C91F0);
}

/* save the two groups to p */
//@ func_0018C1E0 0x18C1E0
u8 *func_0018C1E0(u8 *p)
{
    func_00118E30(p, D_004C91F0, sizeof(D_004C91F0));
    return p + sizeof(D_004C91F0);
}

//@ func_0018C220 0x18C220
void func_0018C220(void)
{
}

/* clear group g: no units, no message id, the default message */
//@ func_0018C230 0x18C230
static void func_0018C230(T18Grp *g)
{
    g->id[0] = 0x184;
    g->id[1] = 0x184;
    g->id[2] = 0x184;
    g->id[3] = 0x184;
    g->id[4] = 0x184;
    g->id[5] = 0x184;
    g->n = 0;
    g->f19 = 0x3F;
    func_00120C98(g->msg, D_003772A0);
}

/* clear both groups. A sweep pragma (tools/pragma_variants.py): the original keeps the group
   pointer in s0 across the first call; plain C (pointer local, loop, inline, array pointer)
   folds it to the constant address and builds it again (23%); opt_propagation off matches. */
#pragma push
#pragma opt_propagation off
//@ func_0018C280 0x18c280
void func_0018C280(void)
{
    T18Grp *g = D_004C91F0;
    func_0018C230(g);
    func_0018C230(g + 1);
}
#pragma pop

/* count the frames of every flag that is on */
//@ func_0018C2C0 0x18c2c0
void func_0018C2C0(void)
{
    u32 i;
    T18Flag *f = D_004C7840.f1AE8;
    for (i = 0; i < 24; i++, f++) {
        if (f->a != 0 && f->b != 0x7FFFFFFF) {
            f->b++;
        }
    }
}

/* load the flags from p */
//@ func_0018C310 0x18C310
u8 *func_0018C310(u8 *p)
{
    u32 i;

    for (i = 0; i < 24; i++) {
        func_00118E30(&D_004C7840.f1AE8[i], p, 8);
        p += 8;
    }
    return p;
}

/* save the flags to p */
//@ func_0018C380 0x18C380
u8 *func_0018C380(u8 *p)
{
    u32 i;

    for (i = 0; i < 24; i++) {
        func_00118E30(p, &D_004C7840.f1AE8[i], 8);
        p += 8;
    }
    return p;
}

//@ func_0018C3F0 0x18C3F0
void func_0018C3F0(void)
{
}

/* reset the flags: flag 0 on, the rest off */
//@ func_0018C400 0x18c400
void func_0018C400(void)
{
    T18Flag *f = D_004C7840.f1AE8;
    u32 i;
    f->a = 1;
    f->b = 0;
    for (i = 1, f = &D_004C7840.f1AE8[1]; i < 24; i++, f++) {
        f->a = 0;
        f->b = 0;
    }
}
