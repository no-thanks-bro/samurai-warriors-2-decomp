/* The ambience's start of a battle: the module state cleared, the stage's light direction normalised, each player's effect records reset.
   func_0021F9B0 (0x450, StgAmbient) - MATCH 273/273, batch 326 Part H (was 99.6%, one mtc1 a slot early).
   What made it match: the small-data words (D_0039C648 .. D_0039C630) are cleared after the vectors and after
   D_0039C0DC / D_0039C0E0, not between the vectors' stores; the compiler moves them up itself.
   In game mode 3 the file is picked from D_0058E100 first. No edit outside the function. */
//@ func_0021F9B0 0x21F9B0
//== fix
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
    D_00369920.y = 0.0f;
    D_00369920.z = 0.0f;
    D_00369920.w = 0.0f;
    D_0058E0C0.x = 0.0f;
    D_0058E0C0.y = 0.0f;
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
    D_0039C648[0] = 0.0f;
    D_0039C648[1] = 0.0f;
    D_0039C628 = 0;
    D_0039C62C = 0.0f;
    D_0039C638 = 0.0f;
    D_0039C630 = 0;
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
        u32 j;  /* a counter of its own: k gives the loop's pointers other registers */
        for (j = 0; j < 10; j++) {
            D_0058E150[j] = &D_0058EF30[4][j];
            D_0058E120[j] = &D_0058EF30[5][j];
        }
    }
}
