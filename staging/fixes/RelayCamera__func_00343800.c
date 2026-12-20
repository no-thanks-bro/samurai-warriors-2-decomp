/* func_00343800 (RelayCamera, 0x1A0) - MATCH, batch 290 Part A (study): batch 288's 99.0% version (the sums as int locals yh / xw assigned right before p[5], the XYZ words with the y term in an s64 shifted local) plus the scissor word in two locals: the first three terms accumulated in f, f = (u64)x | ((u64)xw << 16) | ((u64)y << 32); then the yh term shifted into e, e = (u64)yh << 48; s[2] = f | e; - the last or then takes the accumulated word as rs (the original or v1, a0, v1). tools/regwhatif.py: operand order only. The macro (or the four terms in one expression, also with e as the last term or e first) keeps yh << 48 as rs; the y << 32 term in its own local gives [order] (s64) or the same swap (u64). Every s64 / u64 spelling of e / f and (u64) / (s64) cast of yh matches. Check: tools/dk.sh python3 tools/mwcc_try.py src/RelayCamera.c --variants staging/fixes/RelayCamera__func_00343800.c - then delete nonmatching/RelayCamera/func_00343800.c */
//@ func_00343800 0x343800
//== fix
void func_00343800(int x, int y, int w, int h) {
    u64 *s = func_001051D0();
    u64 *p = func_00105510();
    u8 *c = func_002211D0(7, 0);
    int xw;
    int yh;
    s64 b;
    s64 d;
    s64 e;
    s64 f;
    p[3] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x80, 0x3F800000);
    b = (u64)GS_Y(y) << 16;
    p[4] = (u64)GS_X(x) | b | ((u64)0xFFFF << 32);
    yh = y + h;
    xw = x + w;
    d = (u64)GS_Y(yh) << 16;
    p[5] = (u64)GS_X(xw) | d | ((u64)0xFFFF << 32);
    func_00105670(p);
    func_00343710(x, y, w, h, 0);
    f = (u64)x | ((u64)xw << 16) | ((u64)y << 32);
    e = (u64)yh << 48;
    s[2] = f | e;
    s[3] = SCE_GS_SCISSOR_1;
    func_00105490(s);
}
