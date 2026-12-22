/* batch 309 Part C: best 100%, MATCH (version if0; not in the build yet, tu_00346AD0 is no unit
 * of that item): a code block MWCC removes late, `if (0) { ... }`, at the end of loops 1 and 3 and
 * no pragma. What stood in it is unknown; any statement does. Next step: put it into the unit,
 * check with --data. The header below is batch 179's. */
/* func_00346ED0 (0x346ED0, 0x570, tu_00346AD0) - PARKED, batch 179. 98.8% (4 bad, 345 / 344) with
 * `#pragma opt_returnloopdepthinstatementvalue on`; 98.0% (7 bad, 345 / 347) without it.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00346AD0.c --variants nonmatching/tu_00346AD0/func_00346ED0.c
 * Start of the snow system with kind k: the eight fall directions D_005F3400 (random in the
 * kind's x / z ranges, y = 100, normalised; kind 1: the first four turned by 40 degrees with
 * vu0Micro70, the last four rolled again from kind 0's ranges + 20), then per side the particle
 * and packet blocks and func_00346AF0, and D_0039C7F8[] = 0.
 * Every instruction is right in both versions; the diff class is branch delay slots only
 * (the "b whose delay slot the original fills from the target" class of guide section 8):
 * - without the pragma: the entry `b` of loop 1 (i < 8) and of loop 3 (i = 4..7) has a `nop`
 *   in its delay slot; the original copies the loop test `slti t3, s0, 8` there and branches
 *   to the `bnez` (2 x 1 extra instruction).
 * - with the pragma (the only one of the 57 of tools/pragma_variants.py that moves it; the
 *   pragma is function-level - placed per loop only the last setting counts): both slots are
 *   filled as in the original, but loop 2 (i < 4, vu0ApplyMatrix) loses the `nop` the
 *   original has between its `addiu s0, s0, 1` and its test label (1 instruction short).
 *   A second pragma on top (the sweep again) changes nothing.
 * Tried without effect (batch 179, 9 runs): int / enum counter (the loops keep the `b`-to-test
 * form either way - the function has asm blocks), while / goto / do-while forms of loops 1
 * and 3, six forms of loop 2 (while, `<= 3`, a pointer local, the increment in the body,
 * `continue`). What made the rest exact at the first compile: the angle 0.69813174f (the
 * nearest float to 40 degrees, 0.6981317f, gives 0x3F32B8C2), `20.0f + (a + d * r)` for the
 * second half's terms, the ranges b - a as locals before the loop. */
//@ func_00346ED0 0x346ED0
void func_00346AF0(T346Pt *p, T346Pkt *k, int kind, f32 r);
//== if0
void func_00346ED0(int k) {
    T346Mat m;
    int i;
    int n;
    f32 rx;
    f32 rz;
    f32 f;
    D_0039C2F8 = k;
    rx = D_0036FAA0[D_0039C2F8].b - D_0036FAA0[D_0039C2F8].a;
    rz = D_0036FAB0[D_0039C2F8].b - D_0036FAB0[D_0039C2F8].a;
    for (i = 0; i < 8; i++) {
        D_005F3400[i].x = D_0036FAA0[D_0039C2F8].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].y = 100.0f;
        D_005F3400[i].z = D_0036FAB0[D_0039C2F8].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].w = 0.0f;
        vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
        if (0) { D_005F3400[i].x = 0.0f; }
    }
    if (D_0039C2F8 == 1) {
        vu0UnitMatrix(&m);
        vu0Micro70(&m, &m, 0.69813174f);
        for (i = 0; i < 4; i++) {
            vu0ApplyMatrix(&D_005F3400[i], &m, &D_005F3400[i]);
        }
        for (; i < 8; i++) {
            D_005F3400[i].x = 20.0f + (D_0036FAA0[0].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].y = 100.0f;
            D_005F3400[i].z = 20.0f + (D_0036FAB0[0].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].w = 0.0f;
            vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
            if (0) { D_005F3400[i].x = 0.0f; }
        }
    }
    if (D_0039C2F8 == 0) {
        f = 3000.0f;
    } else {
        f = 1000.0f;
    }
    if (D_004E2F70[0] & 2) {
        n = 2;
    } else {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        D_0039C800[i] = func_00102D80(0x10, 0x12C0);
        D_0039C810[i] = func_00102D80(0x10, 0xCC0);
        func_00346AF0(D_0039C800[i], D_0039C810[i], D_0039C2F8, f);
    }
    for (i = 0; i < 2; i++) {
        D_0039C7F8[i] = 0;
    }
}

//== best
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
void func_00346ED0(int k) {
    T346Mat m;
    int i;
    int n;
    f32 rx;
    f32 rz;
    f32 f;
    D_0039C2F8 = k;
    rx = D_0036FAA0[D_0039C2F8].b - D_0036FAA0[D_0039C2F8].a;
    rz = D_0036FAB0[D_0039C2F8].b - D_0036FAB0[D_0039C2F8].a;
    for (i = 0; i < 8; i++) {
        D_005F3400[i].x = D_0036FAA0[D_0039C2F8].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].y = 100.0f;
        D_005F3400[i].z = D_0036FAB0[D_0039C2F8].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].w = 0.0f;
        vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
    }
    if (D_0039C2F8 == 1) {
        vu0UnitMatrix(&m);
        vu0Micro70(&m, &m, 0.69813174f);
        for (i = 0; i < 4; i++) {
            vu0ApplyMatrix(&D_005F3400[i], &m, &D_005F3400[i]);
        }
        for (; i < 8; i++) {
            D_005F3400[i].x = 20.0f + (D_0036FAA0[0].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].y = 100.0f;
            D_005F3400[i].z = 20.0f + (D_0036FAB0[0].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].w = 0.0f;
            vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
        }
    }
    if (D_0039C2F8 == 0) {
        f = 3000.0f;
    } else {
        f = 1000.0f;
    }
    if (D_004E2F70[0] & 2) {
        n = 2;
    } else {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        D_0039C800[i] = func_00102D80(0x10, 0x12C0);
        D_0039C810[i] = func_00102D80(0x10, 0xCC0);
        func_00346AF0(D_0039C800[i], D_0039C810[i], D_0039C2F8, f);
    }
    for (i = 0; i < 2; i++) {
        D_0039C7F8[i] = 0;
    }
}
#pragma pop
//== nopragma
void func_00346ED0(int k) {
    T346Mat m;
    int i;
    int n;
    f32 rx;
    f32 rz;
    f32 f;
    D_0039C2F8 = k;
    rx = D_0036FAA0[D_0039C2F8].b - D_0036FAA0[D_0039C2F8].a;
    rz = D_0036FAB0[D_0039C2F8].b - D_0036FAB0[D_0039C2F8].a;
    for (i = 0; i < 8; i++) {
        D_005F3400[i].x = D_0036FAA0[D_0039C2F8].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].y = 100.0f;
        D_005F3400[i].z = D_0036FAB0[D_0039C2F8].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].w = 0.0f;
        vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
    }
    if (D_0039C2F8 == 1) {
        vu0UnitMatrix(&m);
        vu0Micro70(&m, &m, 0.69813174f);
        for (i = 0; i < 4; i++) {
            vu0ApplyMatrix(&D_005F3400[i], &m, &D_005F3400[i]);
        }
        for (; i < 8; i++) {
            D_005F3400[i].x = 20.0f + (D_0036FAA0[0].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].y = 100.0f;
            D_005F3400[i].z = 20.0f + (D_0036FAB0[0].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].w = 0.0f;
            vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
        }
    }
    if (D_0039C2F8 == 0) {
        f = 3000.0f;
    } else {
        f = 1000.0f;
    }
    if (D_004E2F70[0] & 2) {
        n = 2;
    } else {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        D_0039C800[i] = func_00102D80(0x10, 0x12C0);
        D_0039C810[i] = func_00102D80(0x10, 0xCC0);
        func_00346AF0(D_0039C800[i], D_0039C810[i], D_0039C2F8, f);
    }
    for (i = 0; i < 2; i++) {
        D_0039C7F8[i] = 0;
    }
}
