/* func_00254AB0 (0x254AB0, 0x160) -- MATCH against src/tu_00250FD0.c (batch 334 Part D).
   What it is: draws the frame's gauges (per player when the screen is split) and hides those left over from this buffer's last frame.
   What made it match: the state as a member of the HUD block and the buffer read from the same
   block (`D_00583100.buf[..]`, not D_005833E0): one object, so the store s->n = 0 keeps its place
   after the load of the buffer.
   Outside the function: the type T250HudSt (the same as in func_00254940's fix file). */
/* the HUD block with the unit's state D_005833E8 behind it, as one object */
typedef struct {
    T250Hud h;          /* 0x000 */
    T250St st;          /* 0x2E8 (= D_005833E8) */
} T250HudSt;
//@ func_00254AB0 0x254AB0
//== fix
void func_00254AB0(void) {
    T250St *const s = &((T250HudSt *)&D_00583100)->st;
    T250Buf *b = D_00583100.buf[SPR(int, 0x150)];
    int e0 = D_00484350[0].f178;
    int e1 = D_00484350[1].f178;
    int j;
    int n;
    D_0039C4C0 = &D_004C4130[0];
    s->n = 0;
    if (D_004E2F70[0] & 2) {
        func_00254A10(0);
        func_00254440(0, e1);
        D_0039C4C0 = &D_004C4130[1];
        func_00254A10(1);
        func_00254440(1, e0);
    } else {
        func_00254A10(2);
    }
    n = s->cnt[SPR(int, 0x150)];
    for (j = s->n; j < n; j++) {
        b->bar[j].num[0].xyz0 = 0;
        b->bar[j].num[0].xyz1 = 0;
        b->bar[j].num[1].xyz0 = 0;
        b->bar[j].num[1].xyz1 = 0;
        b->bar[j].fill.xyz0 = 0;
        b->bar[j].fill.xyz1 = 0;
        b->bar[j].bar.v[0].xyz = 0;
        b->bar[j].bar.v[1].xyz = 0;
        b->bar[j].bar.v[2].xyz = 0;
        b->bar[j].bar.v[3].xyz = 0;
    }
    s->cnt[SPR(int, 0x150)] = s->n;
}
