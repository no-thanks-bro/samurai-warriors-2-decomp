/* func_002AABA0 (0x2AABA0, 0xB00) -- PARKED, batch 83: best 97.7% (20 bad, comp 703 vs orig 701).
   The mode 0-2 character panel (func_002ABD00, SceneMugenSel.c 0x323DE0 / 0x324E20): c == 0 - seven
   labels, level / experience with colour 1 at the maximum, the name, five value bars with their
   numbers (colour 1 when func_00311B60 says so); c != 0 - two images by the chara row's byte 1
   (D_00378680 + 0x1550 rows of 0x20) and two texts D_00388EC0[D_0038D870[id][0 / 1]] shrunk to
   14 x 16 when taller than 0x28.
   Re-run (against the unit):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants nonmatching/SceneCharaSel/func_002AABA0.c --short
   Needs `u8 a` in SceneCharaSel.h (since batch 83; its three callers match either way: the
   original passes a unmasked to the u8 parameters and masks it once for func_002A75A0's int).
   What fixed most (12 runs, ~90 versions): `int id` declared LAST of the locals (declared first:
   a / id in s2 / s3 swapped, 58 bad; `u8 id` gives the right registers but andi re-masks), a
   `u32 *pv = &ch->fXX` pointer per value bar (the original keeps &ch->f04.. in s3 across the
   calls), the row byte read after the rect copy as `((CsChRows *)D_00378680)->r[id].f1` (cast
   view: 0x1551 stays in the displacement; read before the copy it shifts the else branch, 81
   bad), the message index written inline `D_00388EC0[D_0038D870[id][sel]]` (a named k local
   costs an s-register: ~88 bad).
   Left (20 bad, the two text blocks): the original keeps the u16 index in s5 / s2 and, after the
   first func_001475B0, recomputes &D_00388EC0[k] and reloads the pointer; ours keeps the address
   of the D_0038D870 entry and reloads the u16 (D_0038D870 non-const), or keeps the loaded pointer
   (const D_0038D870 + types.h's `char *const D_00388EC0`), or keeps &D_00388EC0[k] (cast to
   `char **`, or a non-const D_00388EC0 tested with a header copy). Tried: k / u16 / block-local
   index, `char **` pointer to the slot, const / non-const D_0038D870. Next idea: the original's
   index may come from a function (an asm getter) or a differently typed table.
   Batch 311: with D_0038D870 const the best is 96.4% (the pointer is kept); 192 more versions (index
   cast to int / u32 / long / s16 at either use, D_00388EC0 through a view / byte / pointer sum, the text
   block as an inline with an int / u16 / u32 index parameter), const and not: none above 97.7%.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - two need one colour: r424 and
   r441 both need s2, live together in ours. */
//@ func_002AABA0 0x2aaba0
//== best
void func_0030B420(void *buf, int x, int y, int k, int a, int c, f32 sc);
char *func_0019D370(int ch);
int func_00311B60(int ch, int i);
extern char D_0038D8D8[];
extern u16 D_0038D870[][2];
#define CS_MSG(sel, y) { func_001475B0(D_00388EC0[D_0038D870[id][sel]], buf, 0xCC, &w, &h); if (h > 0x28) { D_0047C0C0[0] = 14.0f; D_0047C0C4[0] = 16.0f; func_001475B0(D_00388EC0[D_0038D870[id][sel]], buf, 0xCC, NULL, NULL); } func_00146630(buf, r[0] + 0x10, r[1] + (y), 3, 0); }
typedef struct { u8 pad0[0x1550]; struct { u8 f0; u8 f1; u8 pad2[0x1E]; } r[1]; } CsChRows;
#define CS_COL(c) D_0047C0A4[0] = c; D_0047C0A8[0] = c; D_0047C0AC[0] = c; D_0047C0B0[0] = c;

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
        CS_COL(save)
        D_0047C0C0[0] = sx;
        D_0047C0CC[0] = save2;
        D_0047C0C4[0] = sy;
    }
}
