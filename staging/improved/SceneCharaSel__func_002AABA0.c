/* func_002AABA0 (0x2AABA0, 0xB00) -- PARKED, best 99.1% (6 bad, comp 701 vs orig 701), [regs] (batch 324 Part C; 97.7% before).
   What it is: the mode 0-2 character panel: labels, level, experience, name and value bars, or the two texts about the character.
   Re-run: tools/check_parked.sh --unit SceneCharaSel staging/improved/SceneCharaSel__func_002AABA0.c
   What fixed the two `lhu` too many: the message index in a local and D_00388EC0[] read with two spellings of it,
   `[k]` and `[(u32)k]` (one spelling: MWCC keeps the message pointer, 96.4%). The four colour stores of the
   last CS_COL(save) are A8, A4, B0, AC (no LABELS line left).
   Left: only two registers. The original has id * 4 in s2 and the first text's index in s5, ours the other way round.
   tools/regwhatif.py --passes: id * 4 (r424) has to be numbered after the first index (r427), or the index
   before it (a real variable) or after the load of h (r438); the second text's index (r478) must stay early.
   Tried, all 99.1% or less: the index as a function / block / two locals (int, u32, u16, s16), in a local used
   before (col, lv, id, the switch value), assigned inside the call, through inlines (id, index or pointer
   parameter), volatile reads, a struct / flat / byte view of D_0038D870, D_00388EC0 as a pointer sum, id * 4 in a
   local or in id (98.6%), the two texts as a loop (MWCC does not unroll it), if (0) uses, every pragma.
   Found on the way: MWCC keeps a value in its variable's own number when a call in a LATER block takes it as a plain argument;
   the original has no such call for this index, so what kept it apart is still open. */
//@ func_002AABA0 0x2aaba0
//== best
void func_0030B420(void *buf, int x, int y, int k, int a, int c, f32 sc);
char *func_0019D370(int ch);
int func_00311B60(int ch, int i);
extern char D_0038D8D8[];
extern const u16 D_0038D870[][2];
#define CS_MSG(sel, y) { k = D_0038D870[id][sel]; func_001475B0(D_00388EC0[k], buf, 0xCC, &w, &h); if (h > 0x28) { D_0047C0C0[0] = 14.0f; D_0047C0C4[0] = 16.0f; func_001475B0(D_00388EC0[(u32)k], buf, 0xCC, NULL, NULL); } func_00146630(buf, r[0] + 0x10, r[1] + (y), 3, 0); }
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
        D_0047C0A8[0] = save; D_0047C0A4[0] = save; D_0047C0B0[0] = save; D_0047C0AC[0] = save;
        D_0047C0C0[0] = sx;
        D_0047C0CC[0] = save2;
        D_0047C0C4[0] = sy;
    }
}
