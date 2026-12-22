/* func_0021F9B0 (0x21F9B0, 0x450) -- PARKED, batch 88: best 99.6% (2 bad, 273 = 273 insns).
   Ambience start of a battle: in game mode 3 picks the stage's file of D_0058E100 and resets
   the slots (func_0021F550); clears the module state, copies the file's f10 to D_0058E360,
   normalises the light direction and scales it by 3800; per player clears the effect records,
   and for a chara with b198_1 places D_0058E180[s] = chara position + direction and (stage
   variants 5 / 6, not game mode 2) starts effect D_00369A70[variant] there; finally points
   D_0058E120[k] / D_0058E150[k] at slots k of vectors 5 / 4.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StgAmbient.c --variants nonmatching/StgAmbient/func_0021F9B0.c --short
   Exact: everything but one instruction's place: the original stores 1.0f to D_0039C0DC with
   `sw v1` and THEN copies it into f20 (`mtc1 v1, f20`, the 1.0f of D_0058E180[s].w in the loop);
   ours has the mtc1 before the sw.
   Keys found: the final loop needs its own block-local counter (sharing the clear loop's k
   gives the IVs other registers) with the D_0058E150 store written first; the file pointer
   through a local `o` for the add (operand registers a2 / a0).
   Tried for the mtc1 (6 runs): every order of the blast's tail (F0 block, DC, E0, 634), DC
   first, a volatile DC store, DC / E0 as one f32[2], a float local `one` (top / middle /
   chained), the constant as 1 / (f32)1 / 1.0, pragmas propagation / loop invariants /
   common subs / scheduling off.
   batch 292 (regwhatif: registers agree; 3 forms, all 2 bad): the `mtc1 v1, f20` of the hoisted
   1.0f follows its `lui` whatever the source - 1.0f in a two-definition float local set after DC /
   E0 / 634, DC stored from it, a read of D_0039C0DC forwarded into the loop (same code), DC as an
   int store (an extra lui), the 57 pragmas.
   batch 322 Part D: the scheduler moves the mtc1 up (before_scheduling can have the original's
   order), no statement order found; `sw; lwc1 f20` is the nearest other form; list in
   docs/notes/batch322.md. */
//@ func_0021F9B0 0x21F9B0
//== best
void func_0021F9B0(void) {
    u32 s;
        u32 k;
    if (D_004E2DC0[0] == 3) {
        if (D_004E2DC8[0] < 6) {
            D_0039C640 = D_0058E100[D_004E2DC8[0]];
        } else {
            D_0039C640 = D_0058E100[0];
        }
        func_0021F550();
    }
    func_00346AE0(0);
        D_00369920.x = 50.0f;
        D_0039C648[0] = 0.0f;
        D_00369920.y = 0.0f;
        D_0039C648[1] = 0.0f;
        D_00369920.z = 0.0f;
        D_0039C628 = 0;
        D_00369920.w = 0.0f;
        D_0039C62C = 0.0f;
        D_0058E0C0.x = 0.0f;
        D_0039C638 = 0.0f;
        D_0058E0C0.y = 0.0f;
        D_0039C630 = 0;
        D_0058E0C0.z = 0.0f;
        D_0058E0C0.w = 0.0f;
        D_0058E0D0.x = 0.0f;
        D_0058E0D0.y = 0.0f;
        D_0058E0D0.z = 0.0f;
        D_0058E0D0.w = 0.0f;
        D_0058E0E0.x = 0.0f;
        D_0058E0E0.y = 0.0f;
        D_0058E0E0.z = 0.0f;
        D_0058E0E0.w = 0.0f;
        D_0058E0F0.x = 0.0f;
        D_0058E0F0.y = 0.0f;
        D_0058E0F0.z = 0.0f;
        D_0058E0F0.w = 0.0f;
        D_0039C0DC = 1.0f;
        D_0039C0E0 = 2.0f;
        D_0039C634 = 0;
    if (D_0039C640) {
        SPR(int, 0xD60) = 2;
        D_0039C650 = 0;
        vu0CopyVector(&D_0058E360, &D_0039C640->f10);
        if (D_0039C66C == 2 || D_0039C66C == 3) {
            func_00346AE0(1);
            func_00343660();
        } else if (func_00346AD0()) {
            func_00346AE0(0);
        }
        vu0Normalize(&D_0039C640->dir, &D_0039C640->dir);
        vu0ScaleVector(&D_0039C640->dir, &D_0039C640->dir, 3800.0f);
    }
    for (s = 0; s < 2; s++) {
        int fl;
        if (s == 0) {
            fl = 0x40;
        } else {
            fl = 0x80;
        }
        D_0058E210[s].f[0] = 0;
        D_0058E210[s].f[1] = 0;
        D_0058E210[s].f[2] = 0;
        D_0058E210[s].f[3] = 0;
        D_0058E210[s].f[4] = 0;
                for (k = 0; k < 11; k++) {
                    D_0058E1B0[s].w[k] = NULL;
                }
                if (D_00484350[s].b198_1) {
                    AmbFile *o = D_0039C640;
                    vu0AddVector(&D_0058E180[s], &D_00484350[s].f40, o);
                    D_0058E180[s].w = 1.0f;
            if (D_004E2DC0[0] != 2) {
                                if (D_0039C644 >= 5 && D_0039C644 < 7) {
                                    SPR(int, 0xD60) = 4;
                                    D_0058E210[s].f[2] = func_001CEB30(D_00369A70[D_0039C644], &D_0058E180[s], 0, fl | 0x80009);
                                    SPR(int, 0xD60) = 0;
                                }
            }
        }
    }
        {
            u32 j;
            for (j = 0; j < 10; j++) {
                D_0058E150[j] = &D_0058EF30[4][j];
                D_0058E120[j] = &D_0058EF30[5][j];
            }
        }
}
