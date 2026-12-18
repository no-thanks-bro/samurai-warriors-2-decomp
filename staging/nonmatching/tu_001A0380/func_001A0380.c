/* func_001A0380 - NON-MATCHING (batch 268): best 62.2% (52 bad, orig 125 / compiled 127 insns)
 * against staging/tu_001A0380.c (a --variants file: the version below replaces the
 * function's placeholder there). Diff class: the flag word GsPlayer +0x1C - the original keeps
 * its address (D_004DEAB0 + pl * 0x48 + 0x435C, from the base, not from q) in t0 and does the
 * first `|= 2` before the float-to-u32 conversion of 300 * m (the store sits in the bc1t delay
 * slot), the next three through t0; ours reads / writes it as q->f1C each time (2 insns more
 * and the registers shifted from there). The head (chara byte, the 1 + level / D_0037A34F
 * factor), the counter pointers and the four compares are the original's.
 * Tried (7 runs + the full pragma sweep, nothing above 62.2%): v converted once before four
 * raises (46.5%), the compare written either way, the counter as q->f20[k] or a pointer
 * (the pointer is right), the float passed to the inline (the conversion then CSEs: 62.2%),
 * the flag word as a pointer parameter / local (&q->f1C, &gs->pl[pl] cast, the global macro:
 * 52.7-65.9% with D_004DEAB0 loaded a second time), a macro body.
 * Lead: something must make `&...f1C` a common subexpression from the GameState base before
 * the conversion; untried: a GsPlayer member f1C / f20[] in include/types.h (the real-build
 * lane) instead of the T1A0Pl cast view, an inline with (gs, pl, k) that takes &f1C first.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A0380.c --variants staging/nonmatching/tu_001A0380/func_001A0380.c --short
 */
//@ func_001A0380 0x1A0380
//== best
void func_001A0380(int pl)
{
    GameState *gs = &D_004DEAB0;
    T1A0Pl *q = (T1A0Pl *)&gs->pl[pl];
    u8 x = gs->chara[q->chara].fC5[0x26];
    f32 m = 1.0f;

    if (t1a0_on(x)) {
        m += (f32)(u8)(x & ~0x80) / (f32)D_0037A34F[0];
    }
    t1a0_raise(q, 1, 300.0f * m);
    t1a0_raise(q, 2, 300.0f * m);
    t1a0_raise(q, 4, 300.0f * m);
    t1a0_raise(q, 3, 300.0f * m);
    func_001D7F30(&D_00484350[pl]);
}
