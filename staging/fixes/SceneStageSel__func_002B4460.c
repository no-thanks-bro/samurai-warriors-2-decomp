/* func_002B4460 (0x2B4460, 0x560) -- FIX, batch 76 (scheduling study): MATCH.
   Replaces nonmatching/SceneStageSel/func_002B4460.c (batch 73, 97.1%: the first scroll test and
   loop with v0 / v1 swapped - the original loads W.top first into v1, W.cur into v0, d = v1).
   The only change: the difference written with ONE variable that first takes the top byte, both
   at the start and in the first loop (two definitions: MWCC does not forward-substitute it, so
   the top load stays first and d shares its register; docs/notes/batch76.md):
       int d = W.top;  d = W.cur - d;            (start)
       w->top--;  d = w->top;  d = w->cur - d;   (first loop)
   The second loop stays `d = w->cur - w->top;`. Only the start reuse: 11 bad; only the loop
   reuse: 1 bad. (A volatile first read of top works too: `int d = *(volatile u8 *)&W.top;`.)
   Checked against: src/SceneStageSel.c as of commit 25ae211 (its INCLUDE_ASM line for 0x2B4460):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneStageSel.c --variants staging/fixes/SceneStageSel__func_002B4460.c
     ->  fix   MATCH    0 bad  comp 344  100.0%
   Found with: scratch_sched/t_2b4460.c (gen_variants S=..., 3 runs). */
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
//== fix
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
        int d = W.top;
    
        d = W.cur - d;
        while (d < 0) {
            w->top--;
            d = w->top;
            d = w->cur - d;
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
