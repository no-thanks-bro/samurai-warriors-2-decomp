/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0022BD20 (0x22bd20, StatePostBattle) -- NOT A MATCH. Parked attempt: nonmatching/StatePostBattle/func_0022BD20.c (variants form, best `best`), plain 64.8% (19 bad).
   70.4% (16 bad); a second pragma on top changes nothing.
   Versions: `fix` = #pragma opt_rebuildconditionals off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants staging/fixes/StatePostBattle__func_0022BD20.c
     -> fix   diff    16 bad  comp  50   70.4%
     -> plain diff    19 bad  comp  50   64.8%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_0022BD20 0x22bd20
//== fix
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

//== plain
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
