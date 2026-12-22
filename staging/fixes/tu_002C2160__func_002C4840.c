/* The second bar page of the result screen: the level's eight values, each before and after as a share of
   its limit, the total's bar above them.
   func_002C4840 (tu_002C2160, 0x2C4840, 0x380) -- MATCH, batch 322 Part H (was parked at 97.3%, batches 188 /
   215). No edit outside the function.
   What matched: the template as an initialiser read through a cast, `T2C2T9 t = *(T2C2T9 *)&D;` (as
   `T2C2T9 t = D;` or as an assignment the scheduler orders the copy another way), and the two
   colour rows as selects (`x > 9 ? 9 : x`: no label padding; with `if (x > 9) x = 9;` only under
   #pragma opt_returnloopdepthinstatementvalue on, which is not needed any more). */
//@ func_002C4840 0x2c4840
//== fix
void func_002C4840(T2C2Lv *a, T2C2Lv *b)
{
    T2C2T9 t = *(T2C2T9 *)&D_0036D0A0;
    f32 r0[8];
    f32 r1[8];
    f32 r2[8];
    int i;
    T2C2Blink *const bl = &W.b0;
    for (i = 0; i < 8; i++) {
        r0[i] = (f32)a->f8[i] / (f32)((u32 *)&t)[i];
        r1[i] = (f32)b->f8[i] / (f32)((u32 *)&t)[i];
        r2[i] = (f32)(b->f8[i] - a->f8[i]) / (f32)((u32 *)&t)[i];
    }
    func_001ADFA0(0x124, 0x9E, 0, 4, 4, 0x60, 0, (f32)b->f4 / 99999.0f, 0.0f, 1.0f);
    func_0030C1B0(bl);
    for (i = 0; i < 8; i++) {
        int c0 = i + 5 > 9 ? 9 : i + 5;
        int c1 = i + 11 > 15 ? 15 : i + 11;
        func_001AE8F0(D_0038E800[i].f0, D_0038E800[i].f4, 0, c0, c1, c1, 0x60, 0, 0x80, bl->f4,
                      r0[i], r2[i], r1[i], 1.0f);
    }
}
