/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_002AF680 (0x2af680, SceneCharaSel) -- MATCH. Parked attempt:
   nonmatching/SceneCharaSel/func_002AF680.c (variants form, best `best`), 95.0% (7 bad) against
   today's unit (its header says 97.0%).
   Two changes, both needed: `#pragma opt_arithtransformation off` around the function (alone
   98.0%: the extra instruction of the mode range test is gone) and the call
   `func_002ABF20(r, (int)a, w->f1D8, 3)` - the cast argument is evaluated first, so the
   original's order `lbu a1 (a); addiu a0 (r); lbu a2 (f1D8)` comes out (alone, without the
   pragma: 97.0%). The other call spellings tried (u8 / int casts of f1D8, a u8 or int local,
   W.f1D8, a copy of a) stay at 98.0%. A `u8 sel` prototype for func_002ABF20 also fixes the
   call but breaks func_002ABF20 itself (75.4%) - not used.
   Versions: `fix` = pragma + (int)a; `pragma_only` = the pragma alone; `plain` = the parked best.
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants staging/fixes/SceneCharaSel__func_002AF680.c
     -> fix         MATCH    0 bad  comp 100  100.0%
     -> pragma_only diff     4 bad  comp 100   98.0%
     -> plain       diff     7 bad  comp  99   95.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/SceneCharaSel.c staging/fixes/SceneCharaSel__func_002AF680.c fix
   (keep a comment line above it saying the pragma is what matched it), delete this file and the
   parked file, check with --data. */
//@ func_002AF680 0x2af680
//== fix
#pragma push
#pragma opt_arithtransformation off
void func_002AF680(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];

    if (D_004E2DC0[0] != 3) {
        func_002A6F90();
    }
    if (w->phase == 2 || w->phase == 3) {
        func_002AC370();
    } else if (w->phase == 4 || w->phase == 5) {
        func_002AC540();
    } else {
        func_002A9CB0();
        if (w->phase >= 7) {
            func_002AC6E0();
        }
        func_002ABD00();
        if (w->phase == 0xF) {
            func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
            func_002ABF20(r, (int)a, w->f1D8, 3);
        }
        if (D_004E2DC0[0] == 0 || D_004E2DC0[0] == 1) {
            func_002AA470();
        }
        if (D_004E2DC0[0] == 3 && (w->phase == 0x10 || w->phase == 0x11 || w->phase == 0x12)) {
            int n;

            func_002916A0(0x22, 0xAE, 3);
            n = func_003271E0();
            if (func_003271D0() < n) {
                r[0] = 0x10;
                r[1] = 0x30;
                r[2] = -1;
                r[3] = -1;
                func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 3);
            }
        }
    }
}
#pragma pop

//== pragma_only
#pragma push
#pragma opt_arithtransformation off
void func_002AF680(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];

    if (D_004E2DC0[0] != 3) {
        func_002A6F90();
    }
    if (w->phase == 2 || w->phase == 3) {
        func_002AC370();
    } else if (w->phase == 4 || w->phase == 5) {
        func_002AC540();
    } else {
        func_002A9CB0();
        if (w->phase >= 7) {
            func_002AC6E0();
        }
        func_002ABD00();
        if (w->phase == 0xF) {
            func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
            func_002ABF20(r, a, w->f1D8, 3);
        }
        if (D_004E2DC0[0] == 0 || D_004E2DC0[0] == 1) {
            func_002AA470();
        }
        if (D_004E2DC0[0] == 3 && (w->phase == 0x10 || w->phase == 0x11 || w->phase == 0x12)) {
            int n;

            func_002916A0(0x22, 0xAE, 3);
            n = func_003271E0();
            if (func_003271D0() < n) {
                r[0] = 0x10;
                r[1] = 0x30;
                r[2] = -1;
                r[3] = -1;
                func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 3);
            }
        }
    }
}
#pragma pop

//== plain
void func_002AF680(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];

    if (D_004E2DC0[0] != 3) {
        func_002A6F90();
    }
    if (w->phase == 2 || w->phase == 3) {
        func_002AC370();
    } else if (w->phase == 4 || w->phase == 5) {
        func_002AC540();
    } else {
        func_002A9CB0();
        if (w->phase >= 7) {
            func_002AC6E0();
        }
        func_002ABD00();
        if (w->phase == 0xF) {
            func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
            func_002ABF20(r, a, w->f1D8, 3);
        }
        if (D_004E2DC0[0] == 0 || D_004E2DC0[0] == 1) {
            func_002AA470();
        }
        if (D_004E2DC0[0] == 3 && (w->phase == 0x10 || w->phase == 0x11 || w->phase == 0x12)) {
            int n;

            func_002916A0(0x22, 0xAE, 3);
            n = func_003271E0();
            if (func_003271D0() < n) {
                r[0] = 0x10;
                r[1] = 0x30;
                r[2] = -1;
                r[3] = -1;
                func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 3);
            }
        }
    }
}
