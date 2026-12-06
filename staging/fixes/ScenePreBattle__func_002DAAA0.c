/* Fix file, batch 96 (study: which value gets which s-register).
   func_002DAAA0 (0x2DAAA0, 0x260) -- MATCH. Replaces the parked attempt
   nonmatching/ScenePreBattle/func_002DAAA0.c (batch 61: 89.4%, 16 bad: the stage-table byte t and
   the clamped level lv in s1 / s0 where the original has s0 / s1; the j loop's counter follows).
   Found by batch 96's scan of the parked files for register-only diffs.
   What made it match (batch 96's web rule): t is REUSED - it first holds the level
   (`t = PGS->chara[i].f28 / 3; lv = t > 6 ? 6 : t;`), so the row byte is t's LATER web, which is
   numbered after every other value and coloured first (s0); t is a u8 (the original's
   `andi 0xFF` after the division is the u8 store into t). Every declaration order of
   kind / lv / row / t / j (batch 61 and batch 96) leaves the swap; t reused as an int: 1 bad
   (the andi missing).
   Checked against src/ScenePreBattle.c (commit 93ef307, INCLUDE_ASM line) with batch 96's
   snapshot of include/, and against the live src/ScenePreBattle.c / include/ at the end of
   batch 96:
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002DAAA0.c
     -> fix  MATCH  0 bad  comp 151  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/ScenePreBattle.c staging/fixes/ScenePreBattle__func_002DAAA0.c fix,
   then delete this file, nonmatching/ScenePreBattle/func_002DAAA0.c and the comment above the
   INCLUDE_ASM line. No new data, no new declarations. */
//@ func_002DAAA0 0x2daaa0
//== fix
void func_002DAAA0(int i)
{
    int kind;
    u8 lv;
    u8 *row;
    u8 t;
    t = PGS->chara[i].f28 / 3;
    lv = t > 6 ? 6 : t;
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
