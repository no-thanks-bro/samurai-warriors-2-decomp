/* func_0029C7A0 (0x29C7A0, 0x8E0): draws the board game's 2D parts for the current mode
   (D_005C1290.s.f507, 0 .. 15). Modes 0 to 4 = the set-up menus (row menu, pad set-up, help
   lines), 5 = the board itself (map, player markers, the four corner panels, the square panel),
   6 to 12 = the versus screen, 13 to 15 = the result and help pages; then the message boxes whose
   flag bits are set (PsSub 0x505 / 0x506), and for modes 0 to 4, 14 and 15 func_0029A060.

   MATCH (batch 312 Part C, 565 / 565). What decided it:
   - the board-UI block as a typed view (PsSubV): PS_SUBT's cast kept the member addresses in
     registers (83.7%);
   - all 16 cases listed in the closing switch (with the 7 working ones only: a compare chain);
   - x and y in int locals, written `b * t + a * (1 - t)`;
   - in the player loop a record pointer from the block's base (`D_005BE140 + i * 0x30`, members
     through pl[0]) and the piece pointer in a local: `&SG_GAME->pl[i]` adds 0x2E50 first.
   Apply AFTER the fix files of func_002933F0 and func_0029B250 (this file declares both static).
   Edits outside the function, needed before tools/check_fixes.py --apply (the jump tables
   0x38D310 and 0x38D350 lie behind the shared vector D_0038D300):
   1. config/units.csv, PartsSugo6: .rodata 0x38D290-0x38D300 -> 0x38D290-0x38D390;
   2. src/PartsSugo6.c: `INCLUDE_RODATA("asm/nonmatchings/PartsSugo6", D_0038D300);` above
      func_0029C020's line (after func_00299220, before this function);
   3. src/PartsSugo6.c: `extern f32 D_0038D300[];` -> `extern const u8 D_0038D300[];`, and
      `(f32 *)D_0038D300` in its two vu0AddVector calls (psp_look, func_0029BD70; both still
      MATCH). tu_0027C110.c keeps its f32 extern.
   Linkage: global (callers func_00286FF0 in tu_0027C110, func_00329230 in tu_00327170). */
#include "model.h"              /* func_001501D0, func_001504B0 */
extern u8 D_004E2FD9[];         /* the battle's result: 0, 1, 2 (tu_00289F90.c) */
extern char *const D_003893CC;  /* .rodata string pointer words: two help lines */
extern char *const D_003892EC;
static void func_002933F0(u8 sel, int lock);
static void func_0029B250(int j);
void func_00293B70(int x, int y);           /* this unit, asm */
void func_002952B0(int x, int y, int k);    /* this unit, asm */
int func_003271E0(void);        /* tu_00327170.c */
int func_0028A7F0(void);        /* tu_00289F90.c */
void func_00150080(void *cam);  /* tu_0014FF00 (asm) */
void func_002E8EB0(void);       /* ModelSugo6.c */
/* PsSub with the board-UI bytes past its end as members (the PS_SUBT cast on each access keeps
   their addresses in registers) */
typedef struct {
    u8 pad0[0x250];
    f32 f250[4];      /* 0x250 */
    int f260;         /* 0x260 */
    u8 pad264[0x300 - 0x264];
    u8 f300;          /* 0x300 */
    u8 pad301[0x500 - 0x301];
    s16 f500;         /* 0x500 */
    s16 f502;         /* 0x502 */
    u8 f504;          /* 0x504 */
    u8 pad505[4];
    u8 f509;          /* 0x509 */
    u8 pad50A[2];
    u8 f50C;          /* 0x50C */
    u8 f50D;          /* 0x50D */
    u8 pad50E[2];
    u8 f510;          /* 0x510 */
    u8 pad511[3];
    u8 f514;          /* 0x514 */
    u8 f515;          /* 0x515 */
} PsSubV;
/* a square of the board tables (14 bytes; the small board's from 0x460), as tu_0027C110.c's T27Cell */
typedef struct {
    s16 x;
    s16 z;
    u8 pad4[10];
} PsCell;
static inline PsCell *ps_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the flag bytes at PsSub + 0x505: which message boxes are up */
#define PS_FLAGS ((SgBits *)D_005C1290.s.f505)

//@ func_0029C7A0 0x29C7A0
//== fix
void func_0029C7A0(void) {
    PsSubV *s = (PsSubV *)&D_005C1290.s;
    int i;
    int on;
    switch (D_005C1290.s.f507) {
    case 0:
        func_00293030();
        func_002933F0(D_005C1290.f589, PS_FLAGS[1].b0 != 0);
        break;
    case 1:
        func_00293030();
        func_002933F0(D_005C1290.f589, PS_FLAGS[1].b0 != 0);
        func_0029B250(s->f510);
        func_00291D20(s->f509, D_005C127A.size, D_005C127A.pad06[0]);
        break;
    case 2:
        func_00293030();
        func_0029B250(s->f510);
        if (func_003271E0() > func_003271D0()) {
            s16 r[4];
            r[0] = 0x10;
            r[1] = 0x30;
            r[2] = -1;
            r[3] = -1;
            func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 0);
        }
        break;
    case 3:
        func_00293030();
        func_00291D20(s->f509, D_005C127A.size, D_005C127A.pad06[0]);
        func_0029B250(s->f510);
        func_001AD6D0(D_003893CC, 0x80, 3);
        break;
    case 4:
        func_00293030();
        func_00292780(0, 0x7C);
        func_001AD6D0(D_003892EC, 0x80, 3);
        func_00291D20(s->f509, D_005C127A.size, D_005C127A.pad06[0]);
        break;
    case 6:
        func_002962F0(s->f50C, 2, s->f50D, 2);
        if (s->f50D >= 4) {
            func_00296C30(D_004E2DC8[0]);
        } else {
            func_00296E60(D_004E2DC8[0]);
        }
        break;
    case 7:
        func_002962F0(s->f50C, 2, s->f50D, 2);
        func_00296E60(D_004E2DC8[0]);
        func_00296F50(s->f50D, D_004E2E7A[0]);
        break;
    case 8:
        func_002962F0(s->f50C, 2, s->f50D, 2);
        func_00296E60(D_004E2DC8[0]);
        func_002970C0(s->f50C, s->f50D);
        break;
    case 9:
    case 10:
        func_002962F0(s->f50C, 1, s->f50D, 1);
        if (s->f50D >= 4) {
            func_00296C30(D_004E2DC8[0]);
        } else {
            func_00296E60(D_004E2DC8[0]);
        }
        func_00297900();
        break;
    case 11:
        func_002962F0(s->f50C, 1, s->f50D, 1);
        func_00297CC0(s->f50C, s->f50D);
        if (s->f50D >= 4) {
            func_00297A10(D_004E2FD9[0] == 0);
        } else {
            u8 k = s->f50D;
                        if (D_004E2FD9[0] == 0) {
                            k = s->f50C;
                        }
                        func_00297B40(k);
        }
        break;
    case 12:
        func_002962F0(s->f50C, 1, s->f50D, 1);
        func_00297CC0(s->f50C, s->f50D);
        if (s->f50D >= 4) {
            func_00297A10(D_004E2FD9[0] == 0);
            if (D_004E2FD9[0] == 0) {
                func_002981D0(0x150, 0x108, func_0028A7F0(), 2);
            }
        } else {
            u8 k = s->f50D;
                        if (D_004E2FD9[0] == 0) {
                            k = s->f50C;
                        }
                        func_00297B40(k);
        }
        break;
    case 13:
        func_00293B70(0, 0);
        func_00298C20();
        break;
    case 14:
        func_00293030();
        func_00298E60(s->f514);
        break;
    case 15:
        func_00293030();
        func_00299220(s->f514, s->f515);
        break;
    case 5: {
        /* f250's x / z as a share of 330 * square 0's x / square 1's z: they place the map */
        f32 u = s->f250[0] / (330.0f * ps_cell(0)->x);
                f32 v = s->f250[2] / (330.0f * ps_cell(1)->z);
                int x = -466.0f * u + 158.0f * (1.0f - u);
                int y = 110.0f * v + -206.0f * (1.0f - v);
                func_00293B70(x, y);
        D_0039C4C0 = s;
        func_00150080(s);
        func_001501D0();
        func_001504B0(100);
        func_002E8EB0();
        for (i = 0; i < 4; i++) {
                    QVec pos;
                    /* the record pointer steps from the block's base: members at 0x2E50 + .. in the loads */
            SgGame *q = (SgGame *)(D_005BE140 + i * sizeof(SgPl));
                    PsObjB *o = D_005C5C30.b[q->pl[0].f22];
                    vu0CopyVector(&pos, o->pos);
                    if (i != SG_GAME->ord[D_005C127A.turn]) {
                        pos.y -= 230.0f;
                        if (q->pl[0].f14 != 1) {
                            func_00292990(i, i >= 4 ? 4 : q->pl[0].f23, &pos);
                        }
                    }
                }
        func_001CFAC0(0);
        if (SG_GAME->pl[D_005C127A.ord[0]].f14 != 1) {
            func_002948C0(0, 7, 7);
        }
        if (SG_GAME->pl[D_005C127A.ord[1]].f14 != 1) {
            func_002948C0(1, 0x159, 7);
        }
        if (SG_GAME->pl[D_005C127A.ord[2]].f14 != 1) {
            func_002948C0(2, 7, 0x129);
        }
        if (SG_GAME->pl[D_005C127A.ord[3]].f14 != 1) {
            func_002948C0(3, 0x159, 0x129);
        }
        func_00294590(s->f260, 0xAB, 8);
        break;
    }
    }
    if (PS_FLAGS[0].b0) {
        func_002952B0(0xAC, 0x110, SG_CUR);
    }
    if (PS_FLAGS[0].b1) {
        func_00295100(s->f500, s->f502, 0xA0, 0xF4);
    }
    if (PS_FLAGS[0].b2) {
        func_00291490(s->f504, &s->f300, 0x80);
    }
    if (PS_FLAGS[1].b1) {
        func_00291330(2, 0xCC, &s->f300, 0x80);
    }
    if (PS_FLAGS[0].b3) {
        func_00290F20(2, 0xCC, &s->f300, 0x80, PS_FLAGS[0].b4 != 0);
    }
    if (PS_FLAGS[0].b5) {
        func_00290E40(&s->f300, 0x80);
    }
    if (PS_FLAGS[0].b6) {
        func_00295CA0(0x7C, 0x84, SG_CUR);
    }
    if (PS_FLAGS[0].b7) {
        func_00298390(D_005C1290.f589);
    }
    on = 0;
        switch (D_005C1290.s.f507) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 14:
        case 15:
            on = 1;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            break;
        }
        if (on) {
            func_0029A060();
        }
}
