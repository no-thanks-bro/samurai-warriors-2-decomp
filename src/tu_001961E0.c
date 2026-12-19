/* tu_001961E0: written from scratch as a staging file (batch 268). The file map's row
   tu_001961E0 (0x1961E0-0x196C20, 6 functions), right after src/Stage.c. Boundary:
   docs/notes/batch268.md, "Unit boundary: tu_001961E0" (Stage.c's tail by every sign:
   only Stage.c calls these functions, with the prototypes Stage.c declares; they work on
   Stage.c's scratchpad work area SPR 0x770..0x870).

   The stage header in the scratchpad: func_00196AA0 copies the stage file's 0x100-byte
   header to SPR 0x770 and makes its offsets pointers (the grid 0x7F0, the five block maps
   0x7F4[5] when SPR 0x84C is set, three more tables 0x808 / 0x80C / 0x810), sets the grid's
   float limits 0x830..0x83C and allocates the two pairs of 0x34F-record buffers SPR
   0x7E0[2][2] (func_001961E0 fills each record from the header); func_00196250 switches the
   block maps / tables between the headers of the five sub-stages (SPR 0xB54[5]) by the
   sub-stage D_004E2FA8[0] % 5; func_00196390 maps a kind 2..5 to its index; func_00196A90 is
   empty. No data. */

#include "common.h"
#include "types.h"          /* D_004E2FA8, func_00118E30 */
#include "linkdata.h"       /* func_00102D00 */
#include "macros.h"         /* SPR */
#include "Stage.h"          /* func_00193780 */

/* ---- types ---- */

/* a sub-stage's file (SPR 0xB54[k]): the stage header at f4 */
typedef struct {
    u32 f0;
    u8 *f4;             /* 0x04 the stage header (offsets from its start at 0x80..0xA0) */
} T196Sub;

/* a 0x70-byte record of the SPR 0x7E0 buffers (filled from the header's first 0x70 bytes) */
typedef struct {
    u8 d[0x70];
} T196R70;

/* the header's offset words, made pointers into the header */
#define T196_OFS(h, o) ((h) + *(u32 *)((h) + (o)))

/* SPR 0x7F4[5]: the block maps; SPR 0x842[5][2]: two bytes per map */
#define T196_BLK ((u8 **)0x700007F4)
#define T196_B842 ((u8 (*)[2])0x70000842)
/* SPR 0x7E0[2][2]: the record buffers */
#define T196_BUF ((void *(*)[2])0x700007E0)

/* ---- this unit ---- */

/* fill n records of 0x70 at p with the header's first 0x70 bytes (SPR 0x770). `p++` in the
   argument puts the increment into the jal's delay slot (p += 0x70 after the call: 76.9%) */
//@ func_001961E0 0x1961e0
static void func_001961E0(T196R70 *p, u32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        func_00118E30(p++, (void *)0x70000770, 0x70);
    }
}

/* the block maps and tables of the current sub-stage (D_004E2FA8[0] % 5). The loop test
   `(int)i < 5` on a u32 i keeps the loop rolled (guide §6 "Loop pragmas as plain C" (C); an
   int i unrolls it 8x: 27.6%) */
//@ func_00196250 0x196250
void func_00196250(void *p)
{
    T196Sub **s = p;
    int k = D_004E2FA8[0] % 5;
    u32 i;
    u8 *h;

    if (k == 0) {
        T196_BLK[k] = T196_BLK[1];
        T196_B842[k][0] = 0;
        T196_B842[k][1] = 0;
        for (i = k + 1; (int)i < 5; i++) {
            h = s[i]->f4;
            T196_BLK[i] = T196_OFS(h, 0x88);
            T196_B842[i][0] = 0;
            T196_B842[i][1] = 0;
        }
    } else {
        SPR(u8 *, 0x7F4) = T196_BLK[k];
        h = s[k]->f4;
        SPR(u8 *, 0x7F0) = T196_OFS(h, 0x80);
        SPR(u8 *, 0x808) = T196_OFS(h, 0x98);
        SPR(u8 *, 0x80C) = T196_OFS(h, 0x9C);
        SPR(u8 *, 0x810) = T196_OFS(h, 0xA0);
        SPR(u32, 0x820) = *(u32 *)(h + 0xB0);
        SPR(u32, 0x824) = *(u32 *)(h + 0xB4);
        SPR(u32, 0x828) = *(u32 *)(h + 0xB8);
        SPR(u32, 0x82C) = *(u32 *)(h + 0xBC);
    }
}

/* the index of kind k (2..5): 5..8 when b is set, else 1..4; others 9 / 0. The cases in
   ascending order give the original's descending compare chain (5, 4, 3, 2) */
//@ func_00196390 0x196390
static int func_00196390(int k, int b)
{
    int r = 0;

    if (b) {
        switch (k) {
        case 2: r = 5; break;
        case 3: r = 6; break;
        case 4: r = 7; break;
        case 5: r = 8; break;
        default: r = 9; break;
        }
    } else {
        switch (k) {
        case 2: r = 1; break;
        case 3: r = 2; break;
        case 4: r = 3; break;
        case 5: r = 4; break;
        }
    }
    return r;
}

/* Stage.c's grid vertex (SPR 0x7F0, (w + 1) x (h + 1), its Cell) and block record (SPR
   0x7F4[i], its Blk) with the bit fields func_00196450 writes */
typedef struct {
    void *f00;          /* 0x00 */
    u8 pad04[0xC - 0x4];
    u8 b0C_0 : 7;       /* 0x0C the kind's index (func_00196390) */
    u8 b0C_7 : 1;
    u8 b0D_0 : 2;       /* 0x0D */
    u8 b0D_2 : 3;       /*   kind */
    u8 b0D_5 : 3;
    u8 b0E_0 : 3;       /* 0x0E the edge's direction */
    u8 b0E_3 : 2;
    u8 b0E_5 : 1;       /*   an edge between two kinds */
    u8 b0E_6 : 1;
    u8 b0E_7 : 1;
    u8 pad0F[0x14 - 0xF];
} T196Cell; /* 0x14 */

typedef struct {
    void *f00;          /* 0x00 */
    u8 pad04[2];
    u8 b06_0 : 7;       /* 0x06 the kind's index (func_00196390) */
    u8 b06_7 : 1;
    u8 b07_0 : 2;       /* 0x07 bit 0: used */
    u8 b07_2 : 3;       /*   kind */
    u8 b07_5 : 3;
    u8 pad08[4];
} T196Blk; /* 0x0C */

/* ---- other units ---- */

T196Blk *func_00194830(int i, int x, int z);        /* Stage.c (its Blk) */
void func_001947A0(T196Cell **out, int x, int z);   /* Stage.c (its Cell) */
int func_00193770(void);                            /* Stage.c */
int func_00190890(u8 *c, int k);                    /* tu_00190780 */
int func_00190910(QVec *pos, int k);                /* tu_00190780 */

/* Sets every block's and grid vertex's kind index (func_00196390; flag 1 where
 * func_00190910 / func_00190890 hold at its centre / its cell of 10) and marks each grid
 * square whose four corners differ in kind with an edge flag and a direction. Game mode 2
 * only does the blocks of map 0. Batch 261 (4 runs: x declared before z, which numbers the
 * first loop's counters as the original; pos declared before q for the frame). */
//@ func_00196450 0x196450
void func_00196450(void)
{
    int i;
    int x;
    int z;
    T196Blk *b;
    T196Cell *c;
    QVec pos;
    T196Cell *q[4];
    u8 m[2];

    if (D_004E2DC0[0] == 2) {
        for (z = 0; z < SPR(u8, 0x841); z++) {
            for (x = 0; x < SPR(u8, 0x840); x++) {
                b = func_00194830(0, x, z);
                if (b != NULL) {
                    pos.x = 500.0f * (0.5f + x);
                    pos.y = func_00193780(0);
                    pos.z = 500.0f * (0.5f + z);
                    pos.w = 1.0f;
                    b->b06_0 = func_00196390(b->b07_2, 0);
                }
            }
        }
        return;
    }
    if (func_00193770()) {
        for (i = 0; i <= SPR(int, 0x84C); i++) {
            for (z = 0; z < SPR(u8, 0x841); z++) {
                for (x = 0; x < SPR(u8, 0x840); x++) {
                    b = func_00194830(i, x, z);
                    if (b != NULL) {
                        pos.x = 500.0f * (0.5f + x);
                        pos.y = func_00193780(i);
                        pos.z = 500.0f * (0.5f + z);
                        pos.w = 1.0f;
                        if (func_00190910(&pos, 0x80)) {
                            b->b06_0 = func_00196390(b->b07_2, 1);
                        } else {
                            b->b06_0 = func_00196390(b->b07_2, 0);
                        }
                    }
                }
            }
        }
    }
    for (z = 0; z < SPR(u8, 0x841) + 1; z++) {
        c = &SPR(T196Cell *, 0x7F0)[(SPR(u8, 0x840) + 1) * z];
        for (x = 0; x < SPR(u8, 0x840) + 1; x++, c++) {
            m[0] = x / 10;
            m[1] = z / 10;
            if (func_00190890(m, 0x80)) {
                c->b0C_0 = func_00196390(c->b0D_2, 1);
            } else {
                c->b0C_0 = func_00196390(c->b0D_2, 0);
            }
        }
    }
    for (z = 0; z < SPR(u8, 0x841); z++) {
        for (x = 0; x < SPR(u8, 0x840); x++) {
            func_001947A0(q, x, z);
            if (q[0]->b0D_2 != q[1]->b0D_2) {
                q[0]->b0E_5 = 1;
                if (q[1]->b0D_2 == q[2]->b0D_2) {
                    q[0]->b0E_0 = 1;
                } else if (q[1]->b0D_2 == q[3]->b0D_2) {
                    q[0]->b0E_0 = 0;
                } else {
                    q[0]->b0E_0 = 7;
                }
            } else if (q[0]->b0D_2 != q[2]->b0D_2) {
                q[0]->b0E_5 = 1;
                if (q[2]->b0D_2 == q[3]->b0D_2) {
                    q[0]->b0E_0 = 2;
                } else {
                    q[0]->b0E_0 = 3;
                }
            } else if (q[0]->b0D_2 != q[3]->b0D_2) {
                q[0]->b0E_5 = 1;
                q[0]->b0E_0 = 1;
            }
        }
    }
}

//@ func_00196A90 0x196A90
void func_00196A90(void)
{
}

/* set the stage header h up in the scratchpad; returns SPR 0x84C (the block maps' flag) */
//@ func_00196AA0 0x196AA0
int func_00196AA0(void *p)
{
    u8 *h = p;
    int i;
    f32 x;
    f32 z;

    func_00118E30((void *)0x70000770, h, 0x100);
    SPR(u8 *, 0x7F0) = T196_OFS(h, 0x80);
    if (SPR(int, 0x84C)) {
        SPR(u8 *, 0x7F4) = T196_OFS(h, 0x84);
        SPR(u8 *, 0x7F8) = T196_OFS(h, 0x88);
        SPR(u8 *, 0x7FC) = T196_OFS(h, 0x8C);
        SPR(u8 *, 0x800) = T196_OFS(h, 0x90);
        SPR(u8 *, 0x804) = T196_OFS(h, 0x94);
    }
    SPR(u8 *, 0x808) = T196_OFS(h, 0x98);
    SPR(u8 *, 0x80C) = T196_OFS(h, 0x9C);
    SPR(u8 *, 0x810) = T196_OFS(h, 0xA0);
    x = (f32)(SPR(u8, 0x840) - 1) + 0.0001f;
    z = (f32)(SPR(u8, 0x841) - 1) + 0.0001f;
    SPR(f32, 0x830) = x;
    SPR(f32, 0x834) = x;
    SPR(f32, 0x838) = z;
    SPR(f32, 0x83C) = z;
    for (i = 0; i < 2; i++) {
        T196_BUF[i][0] = func_00102D00(0x17290);
        func_001961E0(T196_BUF[i][0], 0x34F);
        T196_BUF[i][1] = func_00102D00(0x17290);
        func_001961E0(T196_BUF[i][1], 0x34F);
    }
    return SPR(int, 0x84C);
}
