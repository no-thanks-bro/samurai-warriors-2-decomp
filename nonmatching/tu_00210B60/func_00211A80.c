/* func_00211A80 - NON-MATCHING (batch 251): best 84.4% (17 bad, orig 95 / compiled 96 insns)
 * against src/tu_00210B60.c as it is now (the row tu_00211A80 joined to it in batch 251; its
 * table D_0037BCF0 is the unit's const object). The two ends of the blade of weapon kind k on
 * character ch: a = the translation row of the base part's matrix (func_00169350), b = the tip
 * part's; for the tip parts 6 / 7 / 0x12 / 0x13, b = the tip's matrix applied to (10, 0, 0, 1).
 * Diff class: registers / one copy. The original builds the Chara pointer
 * (D_00484350 + ch * 0x630) in a0 and copies it to s0 in the delay slot of the first test, so
 * the first call of each branch takes a0 as it is (the else branch's `lbu a1` sits in the jal's
 * delay slot); ours computes it into s0 and does `daddu a0, s0` before both first calls
 * (+1 instruction), with other register numbers in the index arithmetic.
 * Tried (the decision allowed two runs): a Chara local (if / switch / int params with (u8)
 * casts / the vector declared at the top - 84.4%, the switch 73.7%), the pointer written into
 * each call (43.3%: not CSE'd), a two-definition local, a matrix local. Untried: the pointer
 * through a `register`-free pin (a volatile head read), the first call hoisted above the if
 * with its result in a local (both branches start with the same call).
 */
//@ func_00211A80 0x211a80
//== best
void func_00211A80(QVec *a, QVec *b, u8 ch, u8 k) {
    Chara *c = &D_00484350[ch];
    u8 tip = D_0037BCF0[k][1];
    if (tip == 0x12 || tip == 0x13 || tip == 6 || tip == 7) {
        QVec v;
        v.x = 10.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        vu0CopyVector(a, (u8 *)func_00169350(c, D_0037BCF0[k][0]) + 0x30);
        vu0ApplyMatrix(b, func_00169350(c, D_0037BCF0[k][1]), &v);
    } else {
        vu0CopyVector(a, (u8 *)func_00169350(c, D_0037BCF0[k][0]) + 0x30);
        vu0CopyVector(b, (u8 *)func_00169350(c, D_0037BCF0[k][1]) + 0x30);
    }
}
