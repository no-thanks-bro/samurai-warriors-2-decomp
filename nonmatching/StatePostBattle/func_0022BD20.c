/* func_0022BD20 (0x22BD20, 0xE0) -- PARKED, batch 74: then 64.8% (19 bad, comp 50 vs orig 54).
   best 70.4% (16 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_rebuildconditionals off` around the
   function (staging/fixes/StatePostBattle__func_0022BD20.c, applied here); the version before it is kept as
   `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
   Returns whether player p's rank went up in the battle: rank = MIN(level / 3, 6) of the
   character before the battle (D_004E235C.c[p], the snapshot) < the same of the character now
   (D_004DEAB0.chara[pl[p].chara]). Called by func_0022C3E0 (case 2).
   Re-run (against the unit; promoted in batch 77):
     tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants nonmatching/StatePostBattle/func_0022BD20.c --short
   Exact: the first rank (the snapshot read through a record pointer, `SpoChara *c =
   &D_004E235C.c[p]`, keeps `addiu %lo(D_004E235C); addu; lbu 0x28` unfolded; the variable form
   `r = lv / 3; a = r > 6 ? 6 : r;` gives the original's `slti at, 7; bnez; nop; li 6`).
   Left: the second rank. The original computes lv / 3, compares it with 7, and in the else arm
   computes the division AGAIN (`mult zero, a0, a1; mfhi v0; addu v0, v0, v1` reusing the magic
   constant a0, the level a1 and the sign v1), i.e. two `x / 3` that MWCC did not CSE - every
   spelling below CSE's them into one quotient (4 instructions short), and the final `slt`
   operands come out in other registers (a in v0, b in v1; the original a in v1, b in v0).
   Tried (8 runs): the macro form `x / 3 > 6 ? 6 : x / 3` (below), `<= 6 ? x / 3 : 6`, if / else
   with each arm order, inlines taking the record pointer / a u8 / an int level / returning u8 or
   int / with `if (..) return 6; return ..;`, inlines returning the level or the record (one call
   per use), a block-local record pointer, the whole compare in the return. Ideas left: something
   between the compare and the arm that MWCC treats as a barrier for the division CSE only (an
   asm-level difference?), or a different expression for one of the two divisions. */
//@ func_0022BD20 0x22bd20
//== best
#pragma push
#pragma opt_rebuildconditionals off
int func_0022BD20(int p)
{
    u8 a;
    u8 b;
    int r;

    {
        SpoChara *c = &D_004E235C.c[p];
        r = c->st.lv / 3;
    }
    a = r > 6 ? 6 : r;
    b = SPOGS->chara[SPOGS->pl[p].chara].st.lv / 3 > 6 ? 6 : SPOGS->chara[SPOGS->pl[p].chara].st.lv / 3;
    return a < b;
}
#pragma pop

//== nopragma
int func_0022BD20(int p)
{
    u8 a;
    u8 b;
    int r;

    {
        SpoChara *c = &D_004E235C.c[p];
        r = c->st.lv / 3;
    }
    a = r > 6 ? 6 : r;
    b = SPOGS->chara[SPOGS->pl[p].chara].st.lv / 3 > 6 ? 6 : SPOGS->chara[SPOGS->pl[p].chara].st.lv / 3;
    return a < b;
}
