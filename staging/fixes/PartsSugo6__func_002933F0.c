/* func_002933F0 (0x2933F0, 0x6C0): draws a five-row menu panel of the board game, row sel
   highlighted. The alpha comes from lerp[2] (0: nothing is drawn); the cursor sprite pulses once
   that lerp has ended; with lock set the rows 1 to 3 are darkened; at full alpha the selected
   row gets two flashes (func_001B1B30).

   MATCH (batch 312, 430 / 430). What decided it:
   - the row sprite's x and width in int locals (`addiu v1, 0x70; addiu v1, 0xC8` at run time;
     as constants 422 instructions, 88.1%);
   - the first x word as (int)((u32)x * 16) + 0x7000 (`daddiu v1, zero, 0xC80; addiu 0x7000`);
   - the pulse alpha in an int local before the position stores;
   - r stored before q in front of both flashes.
   Edits outside the function: linkage only - static (its one caller, func_0029C7A0, is in this
   unit). No data range, prototype or #include. */

//@ func_002933F0 0x2933F0
//== fix
static void func_002933F0(u8 sel, int lock) {
    u8 a;
    s16 r[4];
    s16 q[4];
    f32 v[4];
    u64 tex;
    int i;
    func_001B4EF0(&D_005C1290.s.lerp[2], r, &a, 0, 1.0f);
    if (a == 0) {
        return;
    }
    v[0] = 52.0f;
    v[1] = 62.0f;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0x9F, v, a, 0, 1.0f, 1.0f, 0);
    v[0] = 192.0f;
    v[1] = 150.0f;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0xA0, v, a, 0, 1.0f, 1.0f, 0);
    v[0] = 148.0f;
    v[1] = sel * 24 + 0xD2;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0xEB, v, a, 0, 1.0f, 1.0f, 0);
    v[0] = 332.0f;
    v[1] = sel * 24 + 0xD2;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0xEB, v, a, 0, 1.0f, 1.0f, 0);
    if (!ps_busy(&D_005C1290.s.lerp[2])) {
        u64 *p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 0);
        {
            f32 m = (u32)func_00102090() % 60;
            f32 s = vu0Micro00(3.1415927f * m / 60.0f);
            int c = (int)(96.0f * s) + 0x20;
            v[0] = 168.0f;
            v[1] = sel * 24 + 0xD2;
            v[2] = 0;
            v[3] = 0;
            func_0028CD50(0xA2, v, c, 0, 1.0f, 1.0f, 0);
        }
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 0);
    }
    for (i = 0; i < 5; i++) {
        if (sel == i) {
            tex = func_0028D1C0(0xA1, 0);
        } else {
            tex = func_0028D1C0(0x9E, 0);
        }
        {
            u64 *p = func_00105980(tex, 0);
            int x = 0xC8;       /* locals: the original adds x + w at run time */
            int w = 0x70;
            if (lock) {
                if (i == 0 || i == 4) {
                    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
                } else {
                    p[4] = SCE_GS_SET_RGBAQ(0x20, 0x20, 0x20, a, 0x3F800000);
                }
            } else {
                p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            }
            p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(i * 24));
            p[7] = SCE_GS_SET_UV(PS_UV(0x70), PS_UV(i * 24 + 0x17));
            p[6] = SCE_GS_SET_XYZ((int)((u32)x * 16) + 0x7000, PS_SY(i * 24 + 0xD4) * 8 + 0x7900, 0xFFFE);
            p[8] = SCE_GS_SET_XYZ((x + w) * 16 + 0x7000, (PS_SY(i * 24 + 0xD4) + PS_SY(24)) * 8 + 0x7900, 0xFFFE);
            func_00105A20(p, 0);
        }
        if (a == 0x80) {
            if ((u32)func_00102090() / 15 % 8 == 0 && sel == i) {
                r[0] = 0xC8;
                r[1] = i * 24 + 0xD4;
                r[2] = 0x70;
                r[3] = 0x18;
                q[0] = 0;
                q[1] = i * 24;
                q[2] = 0x70;
                q[3] = 0x17;
                func_001B1B30(r, q, 0, 0, tex, (u32)func_00102090() % 15, 15);
            }
            if ((u32)func_00102090() / 10 % 10 == 0 && sel == i) {
                r[0] = 0xC8;
                r[1] = i * 24 + 0xD4;
                r[2] = 0x70;
                r[3] = 0x18;
                q[0] = 0;
                q[1] = i * 24;
                q[2] = 0x70;
                q[3] = 0x17;
                func_001B1B30(r, q, 0, 0, tex, (u32)func_00102090() % 10, 10);
            }
        }
    }
}
