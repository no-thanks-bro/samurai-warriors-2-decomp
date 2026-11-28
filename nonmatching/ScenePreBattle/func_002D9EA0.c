/* func_002D9EA0 (0x3E0) -- PARKED (batch 62), best 92.3%: 22 bad, orig 246 / comp 248.
   Re-run (batch 63, promoted: against the INCLUDE_ASM line of src/ScenePreBattle.c; score
   re-measured there, unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants nonmatching/ScenePreBattle/func_002D9EA0.c --short
   (needs src/ScenePreBattle.c's PbItem / PbChara types and the func_003165C0 / func_00316A80
   prototypes).

   Everything up to the PL(24) call is exact. What made the head match:
   - loop 1 with the record address written as an integer sum, `(u32)` on the base:
     `*(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C)` (with `PGS->chara[ch].f2C[n]`
     the post-loop n is re-masked (`andi v1, v0, 0xFF`) instead of the original's `daddu t2, v0`
     in the delay slot, and the addu takes the base first; with `PGS->chara[pl->chara].f2C[n]`
     pl->chara is loaded a second time);
   - `int ch = pl->chara;` for sel and loop 1, `PGS->chara[pl->chara]` (reloaded) in loop 2;
   - GsPlayer *pl declared first (fp).
   Remaining (the tail, from `d || W.done` of PL(24) to func_00316A80): register colouring - the
   original has the bool in v1, pl->chara in a0, cur copied into a3 (kept across the 0x13-byte
   copy loop and reused for `cur == sel`); ours bool a0, pl->chara a2, cur v1 (clobbered by the
   copy counter, so cur is re-read from its stack slot: 2 extra instructions). The cur*0x13 and
   ch*0xEC chains are interleaved in the other order.
   Tried (8 runs, ~60 forms): the bool through a block-local `int e` (best), through `d`, a local
   `u8 k = cur`, `int c2 = pl->chara` before the store, the index as an integer sum, plain
   `W.done = d || W.done; it = ...[cur];`; loop 1 as for / while / inline count helpers / `>=`
   tests; declaration orders of pl. */
//@ func_002D9EA0 0x2d9ea0
//== best
void func_002D9EA0(CpBuf *pk, void **tb, u8 cur, u8 b, int p)
{
    GsPlayer *pl = &PGS->pl[p];
    u8 a;
    s16 r[4];
    PbItem it;
    int ch;
    u8 sel;
    u8 n;
    u32 cnt;
    u8 m;
    int i;
    int d;
    W.done = 0;
    ch = pl->chara;
    sel = PGS->chara[ch].fC4;
    for (n = 0; n < 8; n++) {
        it = *(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C);
        if (it.id > 0x7E) {
            break;
        }
    }
    cnt = W.cnt;
    m = cnt >> 1;
    if (m < n) {
        W.cnt = cnt + 1;
    }
    for (i = 0; i < m; i++) {
        it = PGS->chara[pl->chara].f2C[i];
        if (it.id > 0x7E) {
            break;
        }
        {
            int b1 = i == cur;
            int b0 = i == sel;
            d = !func_001B4EF0(&W.list[i], r, &a, 0, 1.0f);
            W.done = d || W.done;
            func_003165C0(pk, tb, r[0], r[1], 0xF0, 0x18, 0, &it, b0, b1);
        }
    }
    d = !func_001B4EF0(PL(24), r, &a, 0, 1.0f);
    {
        int e = d || W.done;
        PbItem *s = &PGS->chara[pl->chara].f2C[cur];
        W.done = e;
        it = *s;
    }
    func_00316A80(pk, tb, r[0], r[1], 0, &it, cur == sel);
    if (b != 0xFF) {
        d = !func_001B4EF0(PL(13), r, &a, 0, 1.0f);
        W.done = d || W.done;
        func_002D9DA0(r[0], r[1], 0, r[2], r[3], 0, a, b, d);
    }
}
