/* Makes the arena: from the end of .bss + 0x1000 to the top of memory; returns its size.
 * func_00102FF0 (0x102FF0, 0x40, tu_00102A50) - MATCH, batch 332 Part I (was 86.7%, batch 244).
 * What made it: the function returns the size. func_00102AB0 is static and leaves v0 alone, so the
 * size stays in v0 over the call and goes into a1 as a copy (`subu v0; jal; daddu a1, v0`).
 * Edit outside the function: the unit's prototype `void func_00102FF0(void);` gets the return type:
 *   sed -i 's/^void func_00102FF0(void);/u32 func_00102FF0(void);/' src/tu_00102A50.c
 * Check, on a copy with that line: tools/dk.sh python3 tools/check_fixes.py --unit-file COPY
 *   staging/fixes/tu_00102A50__func_00102FF0.c */
//@ func_00102FF0 0x102FF0
//== fix
static u32 func_00102FF0(void) {
    T102Blk *b;
    u32 n;
    func_00102FD0(1);
    n = func_00102F90();
    b = (T102Blk *)((u32)D_615000 + 0x1000);
    n -= (u32)b;
    func_00102AB0(b, n);
    return n;
}
