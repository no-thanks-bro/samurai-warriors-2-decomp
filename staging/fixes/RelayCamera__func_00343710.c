/* func_00343710 (RelayCamera, 0xF0) - MATCH, batch 288 Part C (study): the y term of each GS XYZ word in an s64 local, b = (u64)GS_Y(y) << 16; p[8] = (u64)GS_X(x) | b | ((u64)z << 32); and for the second word x + w in an int local, a = x + w; d = (u64)GS_Y(y + h) << 16; p[9] = (u64)GS_X(a) | d | ((u64)z << 32); - the or takes the x term as rs (the original or a0, a0, a1) while the y chain keeps its schedule. tools/regwhatif.py: operand order only. With x + w written in place the second or keeps the local first; u64 locals or the y term reused (one variable for both words) put the local first. Check: tools/dk.sh python3 tools/mwcc_try.py src/RelayCamera.c --variants staging/fixes/RelayCamera__func_00343710.c */
//@ func_00343710 0x343710
//== fix
void func_00343710(int x, int y, int w, int h, int z) {
    u64 *p = func_00106170();
    s64 b;
    s64 d;
    int a;
    func_00106210(p, z);
    b = (u64)GS_Y(y) << 16;
    p[8] = (u64)GS_X(x) | b | ((u64)z << 32);
    a = x + w;
    d = (u64)GS_Y(y + h) << 16;
    p[9] = (u64)GS_X(a) | d | ((u64)z << 32);
    func_001062E0(p);
}
