/* func_001D9530 (0x1D9530, 0x350) -- PARKED, batch 59: best 96.2% (11 bad, comp 209 vs orig 210).
   Re-run (in staging: put the function back into staging/StateBattle.c under its //@ tag; after
   the promotion against the INCLUDE_ASM line of src/StateBattle.c):
     tools/dk.sh python3 tools/mwcc_try.py staging/StateBattle.c --variants staging/nonmatching/StateBattle/func_001D9530.c
   Residual: one address. Chara 1 (D_00484980 = D_00484350 + 0x630) is used twice: in the two
   vu0Normalize blocks at the top (f13C / f1D0) and, after six calls, in the else arm of the
   func_0016B260 test (`pl[chara1->f14E].chara`). The original computes it both times as a
   fresh `lui; addiu %lo(D_00484980)` with the member offset in the access (`sw 0x13C(v0)`,
   `lbu 0x14E(v0)`). The cast base CH(1) in both places gives exactly that per access, but MWCC
   keeps the address in an s-register across the calls (88.6%, frame +0x10); every other spelling
   in the else arm (`(D_00484350 + 1)->f14E`, an identity inline, `c[1]`) folds 0x14E into %lo
   (`lbu %lo(D_00484350+0x77E)`, 96.2%). This version: chara 0 / chara 1 through one reassigned
   plain pointer `p` at the top (`p = D_00484350; ...; p = &D_00484350[1]; ...`, the guide's
   "group k > 0 kept as base + offset" form), CH(1) in the else arm. Everything else is right:
   the vu0Normalize blocks, the 0.25f rate select, the W block bytes, the "StateBattle.c" / 0x1F7
   load call, the D_0057E1B0 slots, `return W.f2 == 0` (xor; sltiu).
   Tried: pragmas opt_common_subs / propagation / lifetimes / dead_assignments /
   loop_invariants / strength_reduction off (no help), a rolled 2-iteration loop (stays rolled,
   86.7%), block-local pointers. Untested idea: chara 1 as its own extern symbol
   (`extern Chara D_00484980x[]`-style stand-in) with a cast base on it in the else arm.
   9 runs (cap 8). */
//@ func_001D9530 0x1D9530
//== best
int func_001D9530(f32 dt) {
    Chara *p;
    func_00193C00(dt);
    p = D_00484350;
    p->f13C = 0;
    vu0Normalize(&p->f1D0, (void *)0x700000C0);
    p = &D_00484350[1];
    p->f13C = 0;
    vu0Normalize(&p->f1D0, (void *)0x700000C0);
    func_00177CB0(dt);
    func_001D8B50(dt);
    func_00343530(D_0039C4A8 ? 0.25f * (dt * D_0039BF7C) : dt * D_0039BF7C);
    func_001CF1F0();
    func_0021FE00();
    if (!W.f8 && func_00102930(0)) {
        Chara *c = D_00484350;
        int id;
        if (func_0016B260(c)) {
            W.fA = 1;
            id = ((GameState *)&D_004DEAB0)->pl[c->f14E].chara;
        } else {
            W.fA = 0;
            id = ((GameState *)&D_004DEAB0)->pl[CH(1)->f14E].chara;
        }
        W.f4 = func_001026A0(1, id + 0xBC, 0, 0, 0, 0, "StateBattle.c", 0x1F7);
        func_00102930(0);
        W.f8 = 1;
    } else if (!W.f9 && func_00102930(0)) {
        if (D_0057E58C[0] == 0) {
            u8 *b = W.f4;
            D_0057E58C[0] = b + ((int *)b)[1];
            func_001CF4E0(0xF3);
        }
        SPR(int, 0xD60) = 5;
        if (W.fA) {
            u8 *b = W.f4;
            D_0057E1B0[0] = b + ((int *)b)[2];
            D_0057E1B0[2] = b + ((int *)b)[3];
            func_001CEB30(0xF3, (u8 *)D_004C4130 + 0x1C0, 0, 0x80264);
        } else {
            u8 *b = W.f4;
            D_0057E1B0[1] = b + ((int *)b)[2];
            D_0057E1B0[3] = b + ((int *)b)[3];
            func_001CEB30(0xF3, (u8 *)&D_004C4130[1] + 0x1C0, 0, 0x802A4);
        }
        SPR(int, 0xD60) = 0;
        W.f9 = 1;
    }
    if (W.f9 && W.f2) {
        W.f2--;
    }
    return W.f2 == 0;
}
