/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0029A6F0 (0x29a6f0, PartsSugo6) -- NOT A MATCH. Parked attempt: nonmatching/PartsSugo6/func_0029A6F0.c (variants form, best `best`), plain 34.6% (81 bad).
   Both 39.7% (73 bad). A far draft.
   Versions: `fix` = #pragma opt_propagation off; `dead` = #pragma opt_dead_assignments off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_0029A6F0.c
     -> fix   diff    73 bad  comp  78   39.7%  inconsistent: D_003690F0
     -> dead  diff    73 bad  comp  78   39.7%  inconsistent: D_003690F0
     -> plain diff    81 bad  comp  78   34.6%  inconsistent: D_003690F0
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_0029A6F0 0x29A6F0
//== fix
#pragma push
#pragma opt_propagation off
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f;
    u8 *k;
    u8 a = w->f20 == 0;
    u8 b = w->f21 == 0;
    f = &SG_GAME->pl[j].f24;
    f->b2 = a != 0;
    f->b3 = b != 0;
    k = (u8 *)&SG_KEY(j);
    *(u8 *)(D_003690F0[0] + 5 + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + 5 + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + 5 + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + 5 + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + 5 + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + 5 + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + 5 + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + 5 + (u32)k) = w->key[7];
}
#pragma pop

//== dead
#pragma push
#pragma opt_dead_assignments off
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f;
    u8 *k;
    u8 a = w->f20 == 0;
    u8 b = w->f21 == 0;
    f = &SG_GAME->pl[j].f24;
    f->b2 = a != 0;
    f->b3 = b != 0;
    k = (u8 *)&SG_KEY(j);
    *(u8 *)(D_003690F0[0] + 5 + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + 5 + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + 5 + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + 5 + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + 5 + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + 5 + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + 5 + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + 5 + (u32)k) = w->key[7];
}
#pragma pop

//== plain
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f;
    u8 *k;
    u8 a = w->f20 == 0;
    u8 b = w->f21 == 0;
    f = &SG_GAME->pl[j].f24;
    f->b2 = a != 0;
    f->b3 = b != 0;
    k = (u8 *)&SG_KEY(j);
    *(u8 *)(D_003690F0[0] + 5 + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + 5 + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + 5 + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + 5 + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + 5 + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + 5 + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + 5 + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + 5 + (u32)k) = w->key[7];
}
