/* The two ends of the blade of weapon kind k on character ch: a = the position row of the base part's
 * matrix (func_00169350), b = the tip part's; for the tips 6 / 7 / 0x12 / 0x13 b is the tip's matrix
 * applied to (10, 0, 0, 1). Study 328 Part E, MATCH; edits outside the function: none. The character
 * pointer goes through two locals (each branch's first call takes the first, the second call the copy). */
//@ func_00211A80 0x211a80
//== fix
void func_00211A80(QVec *a, QVec *b, u8 ch, u8 k) {
    Chara *p = &D_00484350[ch];
    Chara *c = p;
    u8 tip = D_0037BCF0[k][1];
    if (tip == 0x12 || tip == 0x13 || tip == 6 || tip == 7) {
        QVec v;
        v.x = 10.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        vu0CopyVector(a, (u8 *)func_00169350(p, D_0037BCF0[k][0]) + 0x30);
        vu0ApplyMatrix(b, func_00169350(c, D_0037BCF0[k][1]), &v);
    } else {
        vu0CopyVector(a, (u8 *)func_00169350(p, D_0037BCF0[k][0]) + 0x30);
        vu0CopyVector(b, (u8 *)func_00169350(c, D_0037BCF0[k][1]) + 0x30);
    }
}
