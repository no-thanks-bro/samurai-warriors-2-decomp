/* func_0025E070 (0x25E070, 0x510, tu_0025CDA0) - PARKED, batch 175. 81.2% (62 bad, 324 / 324).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0025CDA0.c --variants nonmatching/tu_0025CDA0/func_0025E070.c
 * Mode 0 step: both cameras from the keys while step < 4, the message ids by c->f182, then a
 * six-case switch on s->step (jtbl_0038BBE0; cases in table order). Same instructions; only the
 * four s-registers are permuted: the original has s = s0, k = s1, fl = s2, c = s3, this form
 * c = s0, s = s1, k = s2, fl = s3 (everything else exact, including the jump table). Found: the
 * side byte as its own local (`side = c->f14E`, used for fl and the first GS index: drops an
 * `andi` - 79.3 -> 81.2%); func_001645D0 / func_00217B20 take s->dt (the earlier load in $f12,
 * not sp); case 2's fourth argument `(int)&D_0036C7A0[s->f04]`.
 * Tried without effect (9 runs): all 24 declaration orders of c / fl / sp / k, `Chara *c =
 * s->p28` at the declaration, a volatile / pointer / two-definition load of c, `register c`,
 * `u8 k`, a ternary fl, the camera block as an inline t25c_cams(s, c), the whole body as an
 * inline (57.7%: the vu0 inlines become calls), the scene as a later copy of a `T25CScene *p`
 * parameter (3 placements), the pragma sweep (57 settings, none better). With c declared and
 * never assigned (an invalid probe) the s-registers come out as in the original (97.2%), so the
 * open point is how the original's c = s->p28 keeps c numbered first.
 * Needs (in src/tu_0025CDA0.c): `#include "tu_00161620.h"` (func_001645D0, T161Rec), the
 * jump table needs the unit's rodata range 0x38BBE0-0x38BC00 once this is C. */
//@ func_0025E070 0x25e070
extern T25CFx D_0057E7D0[];         /* .bss effect.c's per-side records (tu_00151020.c's Rec120) */
//== side
int func_0025E070(T25CScene *s) {
    Chara *c;
    u32 side;
    int fl;
    f32 sp;
    int k;
    int a;
    int b;
    int d;
    c = s->p28;
    side = c->f14E;
    if (side == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    if (s->step < 4) {
        int base = ((GameState *)&D_004DEAB0)->pl[side].chara * 0x140;
        func_0025CF00(func_0025CDA0(0), (T25CKey *)((u8 *)s->buf + s->buf->keys + base + s->f04 * 0x20), c, &c->f40);
        func_0025CF00(T25C_CAM, t25c_key(s, base, s->f24, 0x80), c, &c->f40);
    }
    sp = s->dt;
    k = c->f182;
    if (k == 2) {
        a = 0x159;
        b = 0x160;
        d = 0x15B;
    } else if (k == 1) {
        a = 0x154;
        b = 0x15F;
        d = 0x156;
    } else {
        a = 0x14F;
        b = 0x15E;
        d = 0x151;
    }
    if (D_00378040[((GameState *)&D_004DEAB0)->pl[c->f14E].chara]) {
        a++;
    }
    if (c->b19D_5) {
        b = 0x161;
    }
    switch (s->step) {
    case 0:
        SPR(int, 0xD60) = 5;
        func_001CEE10((struct FxN2 *)&D_0057E7D0[c->f14E], a, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x324);
        s->f45 = 1;
        s->step++;
        s->t0 = 0.0f;
        break;
    case 1:
        if (25.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 2:
        SPR(int, 0xD60) = 7;
        func_001CEE10((struct FxN2 *)&s->fx0, b, (u8 *)D_0039C4C0 + 0x1C0, (int)&D_0036C7A0[s->f04], fl | 0x221);
        s->step++;
        s->t0 = 0.0f;
        break;
    case 3:
        sp *= 0.054545455f;
        func_00217B20(&s->e[0], s->dt);
        if (55.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 4:
        t25c_load(&T25C_CAM[0], &D_005BDC20[0]);
        s->f45 = 0;
        D_0039BF80 = 8;
        SPR(int, 0xD60) = 0;
        func_001CEF70(d, c, 10, fl | 0x208);
        func_0025C020(4, c);
        if (k == 2) {
            int g = fl | 0x325;
            SPR(int, 0xD60) = 9;
            D_0057E0A0[c->f14E][0] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
            D_0057E0A0[c->f14E][1] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
        } else if (k == 1) {
            SPR(int, 0xD60) = 9;
            D_0057E0A0[c->f14E][0] = func_001CEB30(0x162, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x325);
            D_0057E0A0[c->f14E][1] = 0;
        }
        s->step++;
        s->t0 = 0.0f;
        break;
    case 5:
        func_001645D0((T161Rec *)D_004C3F50, s->dt, 60.0f);
        break;
    }
    func_00150660(c, (QVec *)0x700000C0, 0);
    func_0015EE50(c, sp, 1.0f);
    func_00217B70(&s->e[0], func_0025CDA0(0), 0, 0);
    func_001CF1F0();
    return 1;
}
