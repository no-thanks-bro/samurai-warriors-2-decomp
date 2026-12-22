/* func_00254940 (0x254940, 0xD0) -- MATCH against src/tu_00250FD0.c (batch 334 Part D).
   What it is: resets the gauges of both frames' packet buffers (count 0, 61 hidden bars, the end scissor).
   What made it match: the state taken as a member of the HUD block (batch 167's lead) and `hud`
   declared before `s`: the address set-up then lets i = 0 come before the store s->n = 0.
   Outside the function: the type T250HudSt. */
/* the HUD block with the unit's state D_005833E8 behind it, as one object */
typedef struct {
    T250Hud h;          /* 0x000 */
    T250St st;          /* 0x2E8 (= D_005833E8) */
} T250HudSt;
//@ func_00254940 0x254940
//== fix
void func_00254940(void) {
    T250Hud *const hud = &D_00583100;
    T250St *const s = &((T250HudSt *)&D_00583100)->st;
    int i;
    int j;
    s->n = 0;
    for (i = 0; i < 2; i++) {
        T250Buf *b;
        T250Hdr *h;
        s->cnt[i] = 0;
        b = hud->buf[i];
        for (j = 0; j < 61; j++) {
            func_00254790(&b->bar[j]);
        }
        h = &b->end;
        func_00105190(h->tag);
        h->sc = T250_SC_ALL;
        h->reg = 0x41;
    }
}
