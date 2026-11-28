/* func_002B4460 (0x2B4460, 0x560) -- PARKED, batch 73: best 97.1% (11 bad, comp 344 vs orig 344).
   The stage list panel of phase 4: scrolls W.top so that the cursor is shown, a frame (image
   0x4B, interpolator 18) with the title image 0x59, up to three list entries (a bar under the
   cursor, each stage's list image Info64.f08 through func_001B0B10), a second frame (0x4C,
   interpolator 19) with image 0x58, eight stars (func_002B04E0 0x101 / 0x102, Info64.f06 =
   the count) and the stage's message D_00388EC0[0x1DC + k] (k = its index in D_0038DCF0).
   Re-run:
     tools/dk.sh python3 tools/mwcc_try.py src/SceneStageSel.c --variants nonmatching/SceneStageSel/func_002B4460.c --short
   Everything exact except the first scroll test and loop (11 instructions): the original loads
   W.top first into v1 and W.cur into v0 (`lbu v1, top; lbu v0, cur; subu v1, v0, v1; bgez`), and
   the first loop keeps d in v1 / the hoisted cur in v0; ours gives d and top v0, cur v1 (the
   same code with v0 / v1 swapped). The second loop is exact (d tested in v1 first, then v0).
   Found on the way (12 runs, gen_variants template scratch_b73/t4460.c, git-ignored):
   - func_002B04E0's parameters are (i, j, pt, a, sx, sy, c, b): with the floats last the two
     star calls put `mov.s f13` in the jal delay slot instead of `addiu t1, 4`; the reordered
     definition matches as well (src/SceneStageSel.c has it since batch 73);
   - the two rect blocks as `q[2] = -1; q[0] = r[0] + 0x10; q[3] = 0xE; q[1] = r[1] + 8;` and
     `q[0] = ..; q[2] = -1; q[3] = -1; q[1] = ..;` (1 of 24 orders each);
   - the loop bound `MIN(w->n, 3) > i` (`slt at`; `i < MIN(..)` gives `slt v0`), `n >= i` for the
     star test, the message index in its own local (`int j = i + 0x1DC;`), the cursor's stage
     through `((u8 *)w + 0x1DF)[w->cur]` (`addu v0, s2, v0`; `w->list[w->cur]` adds the other way).
   Tried for the scroll test (all 11 bad or worse): `d = W.cur - W.top` with two while loops /
   for loops / if + do-while, a second variable for the second loop, `-(W.top - W.cur)` (loads
   top first but adds a negu), `-W.top + W.cur`, an inline `(t, c) -> c - t`, `int t = W.top;`
   first, `W.cur < W.top` (sltu), d declared at three places, `w->top = w->top - 1`. Ideas left:
   the scroll as a static function of its own (the original has none), u8 / s8 arithmetic. */
/* stage st's info record (0x54 / 0x55 in game modes 2 / 3: func_002B0670's remap) */
static inline Info64 *ss_inf(int st)
{
    if (D_004E2DC0[0] == 2) {
        st = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        st = 0x55;
    }
    return &D_004C7844[0][st];
}

//@ func_002B4460 0x2b4460
//== best
void func_002B4460(void)
{
    SsWork *const w = &W;
    u8 a;
    s16 r[4];
    s16 q[4];
    u8 buf[0x100];
    int save;
    int save2;
    int i;
    int y;
    int n;


    {
        int d = W.cur - W.top;
    
        while (d < 0) {
            w->top--;
            d = w->cur - w->top;
        }
        while (d >= 3) {
            w->top++;
            d = w->cur - w->top;
        }
    }
    func_001B4EF0(&w->lerp[18], r, &a, 0, 1.0f);
    r[2] -= 0x4B;
    r[1] -= 0x12;
    func_002A7790(r[0], r[1], 0, r[2], r[3], a, 4);
    q[2] = -1;
    q[0] = r[0] + 0x10;
    q[3] = 0xE;
    q[1] = r[1] + 8;
    func_002A7550(0x59, q, a, 0, 4);
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    save2 = D_0047C0CC[0];
    D_0047C0CC[0] = 0x12;
    for (i = 0, y = 0; MIN(w->n, 3) > i; i++) {
        if (w->cur == i + w->top) {
            func_0030F810(r[0] + 8, r[1] + 0x20 + y, 0, 0xB5, 0x10, 0x80, 4);
        }
        func_001B0B10(ss_inf(w->list[i + w->top])->f08, r[0] + 0x10, r[1] + 0x20 + y, 0, 4, 6, 0x80, 16.0f, 16.0f);
        y += 0x12;
    }
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    D_0047C0CC[0] = save2;
    func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
    r[0] -= 0x4B;
    r[1] -= 0x12;
    r[2] += 0x4B;
    r[3] += 0x12;
    func_002A7F90(r[0], r[1], 0, r[2], r[3], a, 4);
    q[0] = r[0] + 0x10;
    q[2] = -1;
    q[3] = -1;
    q[1] = r[1] + 0xC;
    func_002A7550(0x58, q, a, 0, 4);
    n = ss_inf(w->list[w->cur])->f06;
    q[0] = r[0] + 0x52;
    q[1] = r[1] + 0xC;
    q[2] = -1;
    q[3] = -1;
    for (i = 0; i < 8; i++) {
        if (n >= i) {
            func_002B04E0(0x101, 0x101, q, 0x80, 1.0f, 1.0f, 0, 4);
        } else {
            func_002B04E0(0x101, 0x102, q, 0x80, 1.0f, 1.0f, 0, 4);
        }
        q[0] += 0x10;
    }
    save2 = D_0047C0CC[0];
    D_0047C0CC[0] = 0x12;
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    {
        int k = ((u8 *)w + 0x1DF)[w->cur];

        for (i = 0; i < 0x28; i++) {
            if (k == D_0038DCF0[i]) {
                break;
            }
        }
    }
    {
        int j = i + 0x1DC;
    
        func_001475B0(D_00388EC0[j], buf, r[2] - 0x20, NULL, NULL);
    }
    func_00146630(buf, r[0] + 0x10, r[1] + 0x24, 4, NULL);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    D_0047C0CC[0] = save2;
}
