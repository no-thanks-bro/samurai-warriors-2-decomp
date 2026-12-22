/* Whether player p's character went up a rank in the battle: MIN(level / 3, 6) before the battle
   (the snapshot) < the same now.
   func_0022BD20 (StatePostBattle, 0x22BD20, 0xE0) -- MATCH, batch 322 Part G (was parked at 70.4%,
   batches 74 / 139).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/StatePostBattle__func_0022BD20.c
   Edits outside the function: none. No pragma. The original divides the second level by 3 twice: the
   level's own variable takes the clamped value in both arms of an if / else (`n = 6;` / `n = n / 3;`).
   As `?:` 64.8%, with the result in another variable 64.8 - 68.5%. */
//@ func_0022BD20 0x22bd20
//== fix
int func_0022BD20(int p)
{
    SpoChara *c = &D_004E235C.c[p];
    int r = c->st.lv / 3;
    u8 a = r > 6 ? 6 : r;
    int n = SPOGS->chara[SPOGS->pl[p].chara].st.lv;

    if (n / 3 > 6) {
        n = 6;
    } else {
        n = n / 3;
    }
    return a < (u8)n;
}
