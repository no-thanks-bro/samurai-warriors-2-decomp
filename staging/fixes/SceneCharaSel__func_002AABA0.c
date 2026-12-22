/* func_002AABA0 (0x2AABA0, 0xB00) - batch 324 Part C: MATCH (was 97.7%).
 * What it is: the character panel of modes 0-2: c == 0 the labels, level, experience, name and value bars, else the two images and the two texts about the character.
 *
 * Matched with #pragma opt_dead_assignments off and #pragma opt_pulloutconstants off (without the
 * first 99.1%: id * 4 and the first text's index in swapped registers; without the second 96.6%: the
 * float constants of three calls before the coordinates). All of these are needed: D_0038D870 const;
 * the index set again before the second call; the two subscripts `[k]` and `[(u32)k]` (one spelling:
 * MWCC keeps the message pointer). The last four colour stores are in the order A8, A4, B0, AC.
 * The head adds two prototypes, two externs, one struct view and two macros.
 * By hand: the unit's head comment (with func_002AD970 in too: 25 of 25 in C, no parked file left).
 * Stays global (SceneCharaSel.h; SceneMugenSel.c calls it). */
char *func_0019D370(int ch);            /* tu_0019D020: a character's title by its level */
int func_00311B60(int ch, int i);       /* value i of the character is at its limit */
extern char D_0038D8D8[];               /* .rodata "%d" (another unit's) */
extern const u16 D_0038D870[][2];       /* .rodata the two messages of each character */
/* the character's rows of D_00378680 (byte 1: the kind of its picture) */
typedef struct { u8 pad0[0x1550]; struct { u8 f0; u8 f1; u8 pad2[0x1E]; } r[1]; } CsChRows;
/* the font colour */
#define CS_COL(c)                                                                        \
    D_0047C0A4[0] = c;                                                                   \
    D_0047C0A8[0] = c;                                                                   \
    D_0047C0AC[0] = c;                                                                   \
    D_0047C0B0[0] = c;
/* text sel of the character at y, in smaller letters when it is higher than 0x28 */
#define CS_MSG(sel, y)                                                                   \
    k = D_0038D870[id][sel];                                                             \
    func_001475B0(D_00388EC0[k], buf, 0xCC, &w, &h);                                     \
    if (h > 0x28) {                                                                      \
        D_0047C0C0[0] = 14.0f;                                                           \
        D_0047C0C4[0] = 16.0f;                                                           \
        k = D_0038D870[id][sel];                                                         \
        func_001475B0(D_00388EC0[(u32)k], buf, 0xCC, NULL, NULL);                        \
    }                                                                                    \
    func_00146630(buf, r[0] + 0x10, r[1] + (y), 3, 0);
//@ func_002AABA0 0x2aaba0
//== best
#pragma push
#pragma opt_dead_assignments off
#pragma opt_pulloutconstants off
void func_002AABA0(s16 *r, u8 a, int c)
{
    CsRect q;
    s16 uv[4];
    int w;
    int h;
    u8 buf[0x208];
    u32 *pv;
    int save;
    int save2;
    int x;
    CsChara *ch;
    int lv;
    int col;
    int k;
    f32 sx;
    f32 sy;
    int id = W.list[W.cur];

    func_002A7F90(r[0], r[1], 0, r[2], r[3], a, 3);
    if (c == 0) {
        save = D_0047C0A4[0];
        CS_COL(6)
        x = r[0] + 0x16;
        func_0031DC50(9, x, r[1] + 8, 0, 3, a);
        func_0031DC50(8, x, r[1] + 0x1A, 0, 3, a);
        func_0031DC50(0xA, x, r[1] + 0x36, 0, 3, a);
        func_0031DC50(0, x, r[1] + 0x4C, 0, 3, a);
        func_0031DC50(1, x, r[1] + 0x5E, 0, 3, a);
        func_0031DC50(2, x, r[1] + 0x70, 0, 3, a);
        func_0031DC50(3, x, r[1] + 0x82, 0, 3, a);
        save2 = D_0047C0CC[0];
        D_0047C0CC[0] = 0x12;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        ch = &((CsChara *)&D_004DEAB0)[id];
        lv = ch->f24;
        col = ((u8 *)ch)[0x28] == 0x31 ? 1 : 6;
        func_00120820(buf, D_0038D8D8, ((u8 *)ch)[0x28] + 1);
        func_0030B420(buf, r[0] + 0x48, r[1] + 8, 3, 0, col, 16.0f);
        col = lv == 99999 ? 1 : 6;
        func_00120820(buf, D_0038D8D8, lv);
        func_0030B420(buf, r[0] + 0x48, r[1] + 0x1A, 3, 0, col, 16.0f);
        func_00120820(buf, D_0038D8E0, func_0019D370(id));
        CS_COL(6)
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(buf, r[0] + 0x4A, r[1] + 0x36, 0x92, 0x10, 3, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        CS_COL(5)
        D_0047C0CC[0] = save2;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x2C, 0, 4, 4, 0x5C, 3, (f32)lv / 99999.0f, 0.0f, 1.0f);
        pv = &ch->f04;
        {
            f32 v = (f32)*pv / 320.0f;

            func_001ADFA0(r[0] + 0x4A, r[1] + 0x50, 0, 5, 5, 0x5C, 3, v, v, 1.0f);
        }
        col = func_00311B60(id, 0) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x4D, 3, 0, col, 14.0f);
        pv = &ch->f08;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x62, 0, 6, 6, 0x5C, 3, (f32)*pv / 320.0f, 0.0f, 1.0f);
        col = func_00311B60(id, 1) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x5F, 3, 0, col, 14.0f);
        pv = &ch->f0C;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x74, 0, 7, 7, 0x5C, 3, (f32)*pv / 200.0f, 0.0f, 1.0f);
        col = func_00311B60(id, 2) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x71, 3, 0, col, 14.0f);
        pv = &ch->f10;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x86, 0, 8, 8, 0x5C, 3, (f32)*pv / 200.0f, 0.0f, 1.0f);
        col = func_00311B60(id, 3) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x83, 3, 0, col, 14.0f);
        CS_COL(save)
    } else {
        save = D_0047C0A4[0];
        CS_COL(6)
        save2 = D_0047C0CC[0];
        D_0047C0CC[0] = 0x12;
        q = *(CsRect *)r;
        q.v[2] = 0x90;
        q.v[3] = 0x10;
        q.v[0] += 0x10;
        q.v[1] += 8;
        switch (((CsChRows *)D_00378680)->r[id].f1) {
        case 0:
            uv[0] = 0;
            uv[1] = 0x10;
            uv[2] = 0x90;
            uv[3] = 0x10;
            break;
        case 1:
            uv[0] = 0;
            uv[1] = 0;
            uv[2] = 0x90;
            uv[3] = 0x10;
            break;
        case 2:
            uv[0] = 0;
            uv[1] = 0x20;
            uv[2] = 0x90;
            uv[3] = 0x10;
            break;
        }
        func_002A75A0(0x5B, q.v, uv, a, 0, 3);
        sx = D_0047C0C0[0];
        sy = D_0047C0C4[0];
        q = *(CsRect *)r;
        q.v[2] = 0x60;
        q.v[3] = 0x10;
        q.v[0] += 0x10;
        q.v[1] += 0x20;
        uv[0] = 0;
        uv[1] = 0x20;
        uv[2] = 0x60;
        uv[3] = 0x10;
        func_002A75A0(0x5C, q.v, uv, a, 0, 3);
        CS_MSG(0, 0x32)
        D_0047C0C0[0] = sx;
        D_0047C0C4[0] = sy;
        q = *(CsRect *)r;
        q.v[2] = 0x60;
        q.v[3] = 0x10;
        q.v[0] += 0x10;
        q.v[1] += 0x5C;
        uv[0] = 0;
        uv[1] = 0x30;
        uv[2] = 0x60;
        uv[3] = 0x10;
        func_002A75A0(0x5C, q.v, uv, a, 0, 3);
        CS_MSG(1, 0x6E)
        D_0047C0A8[0] = save;
        D_0047C0A4[0] = save;
        D_0047C0B0[0] = save;
        D_0047C0AC[0] = save;
        D_0047C0C0[0] = sx;
        D_0047C0CC[0] = save2;
        D_0047C0C4[0] = sy;
    }
}
#pragma pop
