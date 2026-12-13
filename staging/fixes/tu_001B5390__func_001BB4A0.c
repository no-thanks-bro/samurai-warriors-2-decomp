/* Fix file, batch 208 (harness only; study: a reload the original keeps). func_001BB4A0
   (0x1BB4A0, 0x700, tu_001B5390, static) -- MATCH, now without its volatile view.
   Batch 193 matched it with the second read of the layout flag as `*(volatile u8 *)D_004E5BD8`
   (the original reads the flag again after the q1 packet stores). The plain spelling: the flag
   is a MEMBER of the unit's .bss block (D_004E3090: the window block, then D_004E5BCC,
   D_004E5BD0 and the flag at +0x2B48) and both reads are `W.flag`. A load of a struct member
   is killed by any store through a pointer (the q1 words through p); the incomplete array
   `extern u8 D_004E5BD8[];` never is (guide §6 "Re-reads", R2). The same member form matches
   the parked func_001B6660 (fix file tu_001B5390__func_001B6660.c).
   Checked (batch 208) against src/tu_001B5390.c and include/ as on 2026-12-13 with Apply (a)
   done in a scratch copy of the unit (nothing else changed; the function is C there, with
   the volatile view; this version replaces it):
     tools/dk.sh python3 tools/mwcc_try.py <copy> --variants staging/fixes/tu_001B5390__func_001BB4A0.c
     -> fix  MATCH  0 bad  comp 445  100.0%
   After (a) the same command on src/tu_001B5390.c checks it. Both fix files applied to the copy
   (apply_variant.py): `mwcc_try.py <copy> --data` -> 35/35 match (34 C functions + 0x1B6660).
   Note: a stand-in struct under another symbol gives the reload too but NOT func_001B6660's
   order (93.3%): the record pointer e = &W.e[i] points into D_004E3090, so only a flag inside
   the same symbol keeps the store above the flag's load.
   Apply (shared with the other tu_001B5390 fix file of batch 208; do (a) once, first):
   (a) in src/tu_001B5390.c complete T1B5Work to the end of the unit's .bss row (0x4E5BE0):
       after the member `T1B5Ent e[5];` (0x2574) add
         u8 fade[4];   // 0x2B3C D_004E5BCC (T1B5Fade; the unit keeps its own label for it)
         u8 msg[8];    // 0x2B40 D_004E5BD0 (T1B5Msg; the same)
         u8 flag;      // 0x2B48 D_004E5BD8 the layout flag
         u8 pad2B49[7];
       (the notes as block comments in the unit) and make the size comment 0x2B50. Nothing
       else uses the complete type (types.h has only the incomplete `struct T1B5Work`), and
       every other function keeps `D_004E5BD8[0]` / D_004E5BCC / D_004E5BD0 as they are.
   (b) `tools/apply_variant.py src/tu_001B5390.c staging/fixes/tu_001B5390__func_001BB4A0.c fix`
       (the file has no head), update the comment above the function (the volatile view is
       gone: both reads `W.flag`), delete this file, `mwcc_try.py --data`, ninja. If the build
       disagrees, keep the old version (it matches as it is). */
//@ func_001BB4A0 0x1bb4a0
//== fix
static void func_001BB4A0(T1B5Ent *e, int i) {
    int nl;
    int k;
    int y;
    int w;
    int h;
    T1B5Sub *s;
    T1B5Pk2 *pk;
    int x;
    int a;
    f32 r;
    u64 *p;
    nl = 0;
    for (k = 0; e->text[k] != 0; k++) {
        if (e->text[k] == '\n') {
            nl = 1;
            break;
        }
    }
    func_001BAF20(e, i);
    s = NULL;
    switch (i) {
    case 3:
        s = (T1B5Sub *)&W.s3;
        break;
    case 2:
        s = &W.s2;
        break;
    case 4:
        s = (T1B5Sub *)&W.s4;
        break;
    }
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk2 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Pk2 *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = &W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Pk2 *)&W.d[SPR(int, 0x150)];
        break;
    }
    if (e->st == 1 || e->st == 2) {
        r = (f32)(u32)e->time / 20.0f;
        w = (int)(164.0f * r * r) + 0xA4;
        h = (int)(20.0f * r) + 0x14;
        a = (int)(128.0f * (1.0f - r));
    } else if (e->st == 7 || e->st == 8) {
        r = (f32)(u32)e->time / 10.0f;
        w = (int)(164.0f * (1.0f - r * r)) + 0xA4;
        h = (int)(20.0f * r);
        a = (int)(128.0f * r);
    } else {
        w = 0xA4;
        h = 0x14;
        a = 0x60;
    }
    x = 0x18 - (w - 0xA4) / 2;
    if (W.flag == 1) {
        y = 0xB4 - (h - 0x14) / 2;
    } else {
        y = 0xF0 - (h - 0x14) / 2;
    }
    if (nl) {
        y -= 0x14;
    }
    p = (u64 *)&pk->q1[3];
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - e->z);
    p[8] = SCE_GS_SET_XYZ((w + x) * 16 + 0x7000, (T1B5_SY(h) + T1B5_SY(y)) * 8 + 0x7900, 0xFFFE - e->z);
    if (e->st == 4 && s->f2 < 0x14) {
        r = (f32)(u32)s->f2 / 20.0f;
        w = (int)(82.0f * r) + 0xA4;
        a = (int)(64.0f * (1.0f - r));
        x = 0x18 - (w - 0xA4) / 2;
        if (W.flag == 1) {
            y = 0xB4;
        } else {
            y = 0xF0;
        }
        if (nl) {
            y -= 0x14;
        }
        p = (u64 *)&pk->q2[3];
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - e->z);
        p[8] = SCE_GS_SET_XYZ((w + x) * 16 + 0x7000, (T1B5_SY(y) + T1B5_SY(0x14)) * 8 + 0x7900, 0xFFFE - e->z);
    } else {
        pk->q2[3].xyz0 = 0;
        pk->q2[3].xyz1 = 0;
    }
}
