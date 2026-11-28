/* func_002DAAA0 (0x2DAAA0, 0x260) -- PARKED, batch 61: best 89.4% (16 bad, comp 151 vs orig 151).
   Re-run (in staging: put the function back into staging/ScenePreBattle.c under its //@ tag; after
   the promotion against the INCLUDE_ASM line of src/ScenePreBattle.c):
     tools/dk.sh python3 tools/mwcc_try.py staging/ScenePreBattle.c --variants staging/nonmatching/ScenePreBattle/func_002DAAA0.c
   Residual: s0 / s1 swapped between two locals, nothing else. The original keeps the stage-table
   byte t (D_00378680 row byte 0x1551, the switch value, passed on to func_00318B50) in s0 and the
   clamped level lv (GameChara.f28 / 3, at most 6) in s1; ours the other way round. Instruction
   order, the compare-chain switch (case 1, 0, 2 in source order; the chain tests 2, 0, 1), the
   reuse of the compare constants 1 / 2 in t0 as the fifth argument of func_0031A050, the kind
   loop over D_0036D100 are all exact.
   Tried (16 bad each unless noted): every declaration order of kind / lv / row / t, t as u8,
   the clamp through a temporary or an inline returning u8 / int, `switch (t = row[0x1551])`,
   initialisers at the declarations (39 bad), t read before lv (39 bad), the if-form clamp
   (21 bad). Untested: the level clamp as a macro on the GameChara pointer, `kind` set before the
   calls in each case.
   8 runs (cap). */
//@ func_002DAAA0 0x2daaa0
//== best
void func_002DAAA0(int i)
{
    int kind;
    u8 lv;
    u8 *row;
    int t;
    lv = PGS->chara[i].f28 / 3;
    lv = lv > 6 ? 6 : lv;
    W.done = 0;
    row = D_00378680 + i * 32;
    t = row[0x1551];
    switch (t) {
    case 1: {
        int c = D_0038E990[lv];
        if (c < 10) {
            func_0031A050(0, 0, c, 0, 0, 0x80);
            kind = 0;
        } else {
            func_0031A050(0, 0, c, 0, 1, 0x80);
            kind = 1;
        }
        func_00318DB0(0, 0, 0, 0x80, lv);
        break;
    }
    case 0:
        func_0031A050(0, 0, D_0038E997[lv], 0, 2, 0x80);
        func_00319220(0, 0, 0, 0x80, lv);
        kind = 2;
        break;
    case 2:
        func_0031A050(0, 0, D_0038E99E[lv], 0, 3, 0x80);
        func_00319710(0, 0, 0, 0x80, lv);
        kind = 3;
        break;
    }
    {
        int j;
        for (j = 0; j < 4; j++) {
            func_0031DC50(j + 0x1D, D_0036D100[kind][j][0], D_0036D100[kind][j][1], 0, 0, 0x80);
        }
    }
    func_0031A8D0(0, 0, 0x80, 0, i, kind);
    func_00318B50(0xE0, 0x38, 0, 0x80, 0, t);
}
