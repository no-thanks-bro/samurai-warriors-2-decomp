/* func_00284FB0 (0x284FB0, 0x6C0) -- PARKED, batch 147: best 88.6% (61 bad, orig 429 /
   comp 431, version `best` below; 8 runs, about 200 forms).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c, which has T27Pl / T27Cell /
   t27_cell, t27_trigw, the T27ObjA fields, D_005C1570 / D_005C1816 and the SgPl view):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00284FB0.c --short
   The board event of a square of kind 2 (a message square): case 0 colours the piece
   (func_002E8A80 / func_002E87B0 with colour 4 for j >= 4), puts the camera target
   D_005C1550 on the player's square, stores the square in D_005C1570 when < 0x50, SE 0xB,
   and for SgPl.f14 == 2 prints the message (sprintf of D_00396BC4 with func_0019D0B0's
   name) for 0xB4 frames; case 1 counts down / waits for button 0x40; then (step >= 10) the
   player's bit b0 of f24 is set once (func_002879C0(0, ..)) or, when square % 4 == money % 4,
   func_002879C0(1, ..); for a CPU player (b1 clear) the camera objects a[0] get the square.
   What matched (keep): the size byte read through the label D_005C127F with two spellings,
   x via `c1lw` (u32, `1 == D_005C127F[0]`) and z via `c1il` (int, `D_005C127F[0] == 1`) - one
   load shared by both selections, both in case 0 and in the tail (the t27_cell spelling of
   D_005C127A.size: 75%); the f17 < 0x50 read with `pl[j]` but the f14 / fD reads with
   `pl[(u32)j]` (an int-index read CSE's the address into s0 across the SE call; the u32 index
   keeps the two apart as in the original: 80% -> 82.5%); `char *f = D_00396BC4[0];` before
   the sprintf (the original loads the format into s0 before func_0019D0B0); case 1 with
   t27_trigw (u32 parameter, no andi 0xFF) and `(u8)T27_MIN(1, x)` (= bgtz); the `% 4` test
   with `(int)` casts (T27Pl.f00 is u32: without the cast no sign fix-up); the stores
   `b1 = 1; 128 = 0xB4;` and `b1 = 0; f14 = 0; done = 1;` in that order.
   Left (61 bad): (1) case 0 reads the square twice (`addiu a2, v1, 0x2E5F; lbu a0, 0(a2)`,
   +2 insns) because the vector names `T27_GAME->pl[j].f17` in both selections; a variable /
   block local (int, u8, u32) / an inline `t27_sqv(QVec *, int / u32 sq)` reads it once (429
   insns) but swaps the two registers (size in a0, square in a1; the original: size a1,
   square a0) -> 83%; (2) the `% 4` test: the original loads f00 (lw, via p = &pl[j]) first
   but takes the square's % 4 first (v1) - both operand orders and an f17 / fF spelling
   tried; (3) the tail's turn / ord / size loads are scheduled differently (the original:
   size in v0, square in a1).
   Next lead: the colour swap of (1) - a two-definition or volatile-pinned square, or the
   same fix found for 0x285670 (whose header has the matching note on the single size load). */
#include "vu0.h"
extern QVec D_005C1550;                     /* .bss: the camera target */
extern u8 D_005BE129[];
extern u8 D_005BE134[];
extern u8 D_005C127F[];
extern char *D_00396BC4[];                  /* .rodata message pointer */
void func_002E8A80(int k);                  /* ModelSugo6.c (asm) */
void func_002E87B0(int k);                  /* ModelSugo6.c (asm) */
char *func_0019D0B0(char *buf, int kind);   /* asm */
static inline int t27_col(int j) {
    if (j >= 4) {
        return 4;
    }
    return SG_GAME->pl[j].f23;
}
static inline T27Cell *c1il(int sq) {
    if (D_005C127F[0] == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T27Cell *c1lw(u32 sq) {
    if (1 == D_005C127F[0]) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
//@ func_00284FB0 0x284fb0
//== best
int func_00284FB0(void) {
    u8 buf[0x100];
    char tmp[0x40];
    QVec w;
    QVec v;
    int sq;
    int done = 0;
    int j = T27_CUR;
    switch (D_005BE12C[0]) {
    case 0:
        func_002E8A80(t27_col(j));
        func_002E87B0(t27_col(j));
        v.x = 330.0f * c1lw(T27_GAME->pl[j].f17)->x;
        v.z = 330.0f * c1il(T27_GAME->pl[j].f17)->z;
        v.y = 0.0f;
        v.w = 1.0f;
        vu0CopyVector(&D_005C1550, &v);
        if (T27_GAME->pl[j].f17 < 0x50) {
            D_005C1570[0] = T27_GAME->pl[j].f17;
        }
        D_005BE129[0] = D_005C127A.turn;
        func_00244890(0xB, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (SG_GAME->pl[(u32)j].f14 == 2) {
            char *f = D_00396BC4[0];
            func_00120820(buf, f, func_0019D0B0(tmp, SG_GAME->pl[(u32)j].fD));
            func_00120C98(D_005C1610, buf);
            D_005C1816[0].b1 = 1;
            D_005BE128[0] = 0xB4;
            D_005BE12C[0]++;
        } else {
            D_005BE12C[0] = 10;
        }
        break;
    case 1:
        D_005BE128[0] -= (u8)T27_MIN(1, D_005BE128[0]);
        if (D_005BE128[0] == 0 || (t27_trigw(j) & 0x40)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1816[0].b1 = 0;
            SG_GAME->pl[j].f14 = 0;
            done = 1;
            D_005BE12C[0] = 10;
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        T27Pl *p;
        D_005BE12C[0] = 0;
        p = &T27_GAME->pl[j];
        if (!SG_GAME->pl[j].f24.b0) {
            func_002879C0(0, 1, j);
            SG_GAME->pl[j].f24.b0 = 1;
        } else if ((int)p->f00 % 4 == (int)SG_GAME->pl[j].fF % 4) {
            func_002879C0(1, 1, j);
        }
        if (done) {
            return 8;
        }
        if (!SG_GAME->pl[j].f24.b1) {
            T27ObjA *o;
            D_005BE134[0] = 0;
            sq = T27_GAME->pl[T27_CUR].f17;
            w.x = 330.0f * c1lw(sq)->x;
            w.y = 0.0f;
            w.z = 330.0f * c1il(sq)->z;
            w.w = 1.0f;
            o = D_005C5C30.a[0];
            vu0CopyVector(&o->f170, &w);
            o->f180.x = 0.0f;
            o->f180.y = 0.0f;
            o->f180.z = 0.0f;
            o->f180.w = 0.0f;
            o->f1D0 = 0;
            o = D_005C5C30.a[0];
            vu0CopyVector(&o->pos, &w);
            {
                f32 z = 0.0f;
                o->f180.x = z;
                o->f180.y = z;
                o->f180.z = z;
                o->f180.w = z;
            }
            o->f1D0 = 0;
            D_005C5C30.a[0]->f1D4 = 1;
            D_005C5C30.a[1]->f1D4 = 0;
            return 2;
        }
        return 3;
    }
    return 1;
}
