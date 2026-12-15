/* func_00315430 (0x315430, 0x6C0) -- PARKED, batch 199: best 80.9% (118 bad, 423 of 429 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0030BFF0.c --variants nonmatching/tu_0030BFF0/func_00315430.c --short
   (the unit has t315_on above func_00315430 since batch 199, T315_GS / T315_T1B98 /
   T315_T1550 and the prototypes of func_0030C090 / func_00319D40 / func_0031D170).
   A character's special-item record (ScenePreBattle.c calls it with side 0xFF or an item kind
   < 0x28): returns unless the count byte fC5[side] (fC5[0x28] for 0xFF) is set; the window, the
   rare frame for kind byte 5 == 3, then (d == 0) the plate (func_0031D430 for 0xFF with the
   character row byte 3 and a message by it, func_0031B3D0 for a kind and its name) and the
   "own" sprite (texture 0x3F7E) when t315_on(count byte).
   Diff class: registers + one data address form.
   1. The original keeps x / y / w in s5 / s4 / s3 and the slot word D_005EC5D8[0] in fp; ours
      rotates them (w s5, x s4, y s3) and puts u8 a in fp, spilling the slot word (sw 0xB0).
   2. D_0039C298 is reached with lui / addiu here, gp-relative in the unit's later functions
      (func_003165C0 / 0x3171F0 / 0x317C40): the unit declares it [4]. Declaring it [] at the
      top and [4] after func_00315AF0 gives this function its lui / addiu but the later three
      stay lui / addiu too (24/27), and a block-scope `extern u8 D_0039C298[];` is a
      redeclaration error. Maybe the original defined the bytes in its own file after this
      function (a definition, not an extern) - untested (the unit's data stays asm).
   3. The kind-branch reads the count byte through a pointer to fC5 (s1 = record + 0xC5, then
      + side) and the entry check adds side after the record (lbu 0xC5(rec + side)); ours folds
      0xC5 differently (an inline t315_cnt with a GameChara * gives the entry form for 0xFF).
   Tried (11 runs): side as u8 / int / an int or u8 copy of a u8 parameter (int copy best),
   the entry checks as three ifs or if / else-if, the chara bytes through D_004DEAB0 directly or
   the GameState cast view (cast view: the 0xED stays in the load as in the original), the fC5
   pointer set in the branch or through a GameChara *, the count as a macro or inline.
   Next idea: the D_0039C298 definition question first (one data-row experiment), then the
   parameter registers (an earlier use of x / y, e.g. the window call's argument order).
*/
//@ func_00315430 0x315430
//== best
static inline int t315_cnt(int ch, int i) {
    GameChara *g = &T315_GS->chara[ch];
    return (u8)(g->fC5[i] & ~0x80);
}
#define T315_CNT(ch, i) t315_cnt(ch, i)

void func_00315430(int x, int y, int w, int h, u8 a, int f, int ch, u8 s, int d)
{
    int slot = D_005EC5D8[0];
        u8 *c;
        char buf[0x80];
        u64 *p;
        int on;
        int j;
        u8 n;
        u8 lv;
    int side = s;
    if (side == 0xFF && T315_CNT(ch, 0x28) <= 0) {
            return;
        }
        if (side < 0x28 && T315_CNT(ch, side) <= 0) {
            return;
        }
        if (side >= 0x28 && side < 0xFF) {
            return;
        }
    func_0030DBC0(x, y, 0, w, h, a, f);
    if (side < 0x28 && T315_T1B98->r[side].b[5] == 3) {
        func_00319D40(x, y, 0, w, h, D_0039C298, 0, 0x32);
    }
    if (d) {
        D_0047C0B8[0] = 1;
        return;
    }
    if (side == 0xFF && (n = T315_CNT(ch, 0x28)) > 0) {
        lv = T315_T1550->r[ch].b[3];
        func_0031D430(x + 0x10, y + 4, 0, 0x80, 0x80, f, lv, n, 1.25f);
        if (lv == 0) {
            j = lv + 0xFC;
            func_00120820((u8 *)buf, D_00388EC0[j], func_0030C090(slot, 0));
        } else if (lv == 4) {
            j = lv + 0xFC;
            func_00120820((u8 *)buf, D_00388EC0[j], func_0030C090(slot, 5));
        } else {
            j = lv + 0xFC;
            func_00120820((u8 *)buf, D_00388EC0[j]);
        }
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(buf, x + 0x10, y + 0x17, w - 0x20, 0x10, f, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        on = t315_on(T315_GS->chara[ch].fC5[0x28]);
    } else if (side < 0x28) {
        c = T315_GS->chara[ch].fC5;
        if ((n = c[side] & ~0x80) > 0) {
        func_0031B3D0(x + 0x10, y + 4, 0, 0x80, 0x80, f, side, n, 0, 1.25f);
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10((void *)D_00388EC0[side + 0xD4], x + 0x10, y + 0x17, w - 0x20, 0x10, f, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        on = t315_on(c[side]);
        }
    }
    if (on) {
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F7E), 0);
        p[3] = func_00107040(D_004E3078[0], 0x3F7E);
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[5] = SCE_GS_SET_UV(0xE08, 0x15C8);
        p[7] = SCE_GS_SET_UV(0x1208, 0x1848);
        p[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x130), T315_PY(T315_SY(y - 0xC)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x170), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_00105A20(p, f);
    }
}
