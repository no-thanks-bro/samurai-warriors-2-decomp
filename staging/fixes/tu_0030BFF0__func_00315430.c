/* What it is: a character's special-item record (ScenePreBattle.c): side 0xFF = the character's own special plate and
 * its message, side < 0x28 = the plate and name of that item kind; the window, the rare frame, the "own" sprite.
 * MATCH (study 326 Part E; was 80.9%). What made it match: the colours D_0039C298 / D_0039C29C defined in this file
 * right behind the function (extern [] before it: lui / addiu here, gp-relative in the later functions), the first
 * two entry checks as one `||`, the count byte read as *(c + (u32)side), the message index in a local.
 * Edits outside the function, all three together with this file (promote it alone):
 * 1. src/tu_0030BFF0.c: `extern u8 D_0039C298[4];` becomes `extern u8 D_0039C298[];`:
 *    sed -i 's|^extern u8 D_0039C298\[4\];  \(.*\)sized: gp-relative here|extern u8 D_0039C298[];   \1defined behind func_00315430|' src/tu_0030BFF0.c
 * 2. config/units.csv, row tu_0030BFF0, last column: 0x39C290-0x39C298 becomes 0x39C290-0x39C2A0.
 * 3. the two definitions stand behind the function (they are in this file, below it).
 */
/* the count of item kind i of character ch (bit 7 of the byte: dimmed) */
static inline int t315_cnt(int ch, int i)
{
    GameChara *g = &T315_GS->chara[ch];
    return (u8)(g->fC5[i] & ~0x80);
}
//@ func_00315430 0x315430
//== fix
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
    if ((side == 0xFF && t315_cnt(ch, 0x28) <= 0) || (side < 0x28 && t315_cnt(ch, side) <= 0)) {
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
    if (side == 0xFF && (n = t315_cnt(ch, 0x28)) > 0) {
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
        if ((n = *(c + (u32)side) & ~0x80) > 0) {
            func_0031B3D0(x + 0x10, y + 4, 0, 0x80, 0x80, f, side, n, 0, 1.25f);
            D_0047C0A4[0] = 6;
            D_0047C0A8[0] = 6;
            D_0047C0AC[0] = 6;
            D_0047C0B0[0] = 6;
            D_0047C0C0[0] = 16.0f;
            D_0047C0C4[0] = 16.0f;
            j = side + 0xD4;
            func_00146F10((void *)D_00388EC0[j], x + 0x10, y + 0x17, w - 0x20, 0x10, f, 0);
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

/* the file's two colours, defined here: func_00315430 above reaches the first with lui / addiu, the functions below
   gp-relative; the second is read by SceneMugenSel.c and tu_002ED2E0.c */
u8 D_0039C298[4] = {0xAB, 0x8C, 0x12, 0x80};
u8 D_0039C29C[4] = {0x00, 0x00, 0x00, 0x80};
