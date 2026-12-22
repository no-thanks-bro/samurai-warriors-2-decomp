/* 1 = the pad set-up work copy w differs from player pl's set-up in the game state (the two flags or
   one of the eight buttons), 0 = the same.
   func_001EAAB0 (StateConfig, 0x1EAAB0, 0xC0) -- MATCH, batch 322 Part F (was parked at 57.8%,
   batch 8).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateConfig__func_001EAAB0.c
   Edits outside the function: none. The bits are tested as `(b1 ? 1 : 0)` through GSPAD(pl) (`!= 0`
   53.3%), the two actions go through enum locals, the game state's first (int locals 88.9%, no
   locals 93.3%). */
typedef enum { CFG_ACT_FIRST, CFG_ACT_LAST = 10 } CfgAct;   /* the action of a button */
//@ func_001EAAB0 0x1eaab0
//== fix
int func_001EAAB0(int pl, PadW *w)
{
    int i;
    int a = w->f20 == 0;
    int b = w->f21 == 0;

    if (a != (GSPAD(pl).fl.b1 ? 1 : 0)) {
        return 1;
    }
    if (b != (GSPAD(pl).fl.b2 ? 1 : 0)) {
        return 1;
    }
    for (i = 0; i < 8; i++) {
        CfgAct x = GSPAD(pl).key[D_003690F0[i]];
        CfgAct y = w->key[i];
        if (y != x) return 1;
    }
    return 0;
}
