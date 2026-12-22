/* What it is: starts the drawing of one stage view: the per-view set-up calls, four of them told whether the view's value D_0039C648 is still under 1.0 (never in modes 2 and 3).
 *
 * func_001FCB90 (0x1FCB90, 0x100, StgTexture) - MATCH (64/64), study 334 Part K. Was 92.2%.
 *  - the flag is a compare used as a value and negated in place (b = x >= 1.0f; b = !b;), not a preset 1 cleared by an
 *    if: its register is then numbered where the compare stands;
 *  - the index is read by a statement of its own that stays before the compare (a volatile read; without volatile the
 *    compiler moves the read into the compare: 92.2%). Together the flag is numbered after the index and gets a0.
 * One comment to remove first (check_fixes.py does not know it as a marker; no effect on the code):
 *   sed -i '/^\/\* func_001FCB90: 92.2%/d' src/StgTexture.c
 */
//@ func_001FCB90 0x1FCB90
//== fix
void func_001FCB90(void) {
    int mode = SPR(int, 0x888);
    int f = 0;
    int a = !((0xC >> mode) & 1);
    if (a) {
        int k = SPR(volatile int, 0x88C);
        int b;
        b = D_0039C648[k] >= 1.0f;
        b = !b;
        if (b) {
            f = 1;
        }
    }
    func_001FC070(mode);
    func_00118920(SPR_ADDR(0x1E0), 0x50);
    SPR(int, 0x768) = 0;
    func_00206AA0(1, f);
    func_002066F0(f);
    func_002075F0(f);
    func_002068C0();
    func_00207EB0(f);
    func_00197400();
    if (!((0xD >> mode) & 1)) {
        func_00250BF0();
    }
    func_00206C70();
}
