/* Fix file, batch 96 (study: which value gets which s-register).
   func_00194420 (0x194420, 0x160) -- MATCH. Replaces the parked attempt
   nonmatching/Stage/func_00194420.c (batch 11: 92.0%, 8 bad: in the mode-2 loop the outer
   counter k and the inner loop's compiler-made pointer IV coloured a2 / a0 where the original has
   a0 / a2; the inner counter a1 in both).
   What made it match (batch 96's web rule): a variable's FIRST web (in code order) keeps the
   variable's own number; every LATER web of a reused variable gets a new number after all other
   values, the compiler's strength-reduction IVs included, so it is coloured first and takes the
   lowest free register. The original's mode-2 loop has k a0, inner counter a1, IV a2: k and the
   inner counter are both later webs, k numbered after the inner counter. So:
   - both relocation loops use ONE caller variable j (a macro, not the inline with its own local):
     the first loop is j's first web, the inner loop of the mode-2 loop a later web;
   - k has an earlier web after the first loop: `k = func_00196AA0((void *)d); func_00194080(k);`
     (k's first web comes after j's, so k's later web is numbered after j's and coloured first).
     `k = SPR(int, 0x884); func_00197A10(k);` matches as well. An assignment of a plain global
     used once (`k = D_x; f(k);`) does not make a web (it is forward-substituted); a call result
     or a pointer / absolute-address load does.
   Without the k web (only the shared j): 85.2%; k reused as the first loop's counter instead of
   j: 87.5%.
   Checked against src/Stage.c (commit 93ef307, INCLUDE_ASM line) with batch 96's snapshot of
   include/ and with the live include/, and against the parked standalone file:
     tools/dk.sh python3 tools/mwcc_try.py src/Stage.c --variants staging/fixes/Stage__func_00194420.c
     -> fix  MATCH  0 bad  comp 88  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/Stage.c staging/fixes/Stage__func_00194420.c fix
   (the head's STG_RELOC macro goes above the function; the name is not used elsewhere), then
   delete this file, nonmatching/Stage/func_00194420.c and the comment above the INCLUDE_ASM
   line. No new data; all callees are declared in src/Stage.c. */
//@ func_00194420 0x194420
/* a LINKDATA-style block: word 0 = count, words 1.. = offsets made absolute (j = the caller's
   counter, shared by both loops of func_00194420) */
#define STG_RELOC(h, j) for (j = 0; j < (h)[0]; j++) { (h)[j + 1] += (u32)(h); }
//== fix
void func_00194420(void) {
    u32 **t;
    int k;
    u32 *h;
    u32 d, a, b, c;
    u32 j;
    func_001941E0();
    func_00193E10();
    h = SPR(u32 *, 0x880);
    STG_RELOC(h, j);
    d = h[1];
    a = h[2];
    b = h[3];
    c = h[4];
    func_001FC840();
    k = func_00196AA0((void *)d);
    func_00194080(k);
    func_00196C20(a, b, c);
    func_00197A10(SPR(int, 0x884));
    if (D_004E2DC0[0] == 2) {
        t = (u32 **)0x70000B58;
        for (k = 1; k < 5; k++, t++) {
            u32 *q = *t;
            STG_RELOC(q, j);
        }
        func_00194330();
    } else {
        func_00196EE0();
        if (D_004E2F7C[0] == 1) {
            func_00193CF0();
        }
        func_002BB4A0();
    }
}
