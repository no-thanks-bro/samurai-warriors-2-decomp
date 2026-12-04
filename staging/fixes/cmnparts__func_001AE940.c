/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_001AE940 (0x1AE940, 0xE0) -- MATCH without its `#pragma opt_strength_reduction off`.
   What replaces it: the two accesses the pragma kept un-reduced (i * 0x1600 and &e[i]) take
   the counter through a signedness conversion, `(u32)i`. MWCC does not strength-reduce an
   access whose index converts between int and u32 (the loop is otherwise compiled as usual) -
   guide §6 rule of batch 90; docs/notes/batch90.md.
   Checked against: a scratch copy of src/cmnparts.c with that function's three pragma lines
   removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_cmnparts.c --variants staging/fixes/cmnparts__func_001AE940.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_strength_reduction off` between the `//@`
   tag and the function and the `#pragma pop` below it (and "only opt_strength_reduction off
   gives that" in the comment above), then
     tools/dk.sh python3 tools/apply_variant.py src/cmnparts.c staging/fixes/cmnparts__func_001AE940.c fix
   and check with mwcc_try.py src/cmnparts.c. */
//@ func_001AE940 0x1ae940
//== fix
void func_001AE940(void) {
    CpTex *w = &D_004E2FE0.tex;
    CpBuf *p;
    int i;
    CpEnt *e;

    D_004E2FE0.tex.buf = func_00102D80(0x10, 0xBBBC0);
    p = func_001026A0(1, 8, NULL, 1, 0, 0, D_00377D30, 0x4A1);
    e = p->e;
    for (i = 0; i < 0x87; i++) {
        func_00118E30(w->buf + (u32)i * 0x1600, (u8 *)p + p->size * e[(u32)i].idx + 0x40, 0x1600);
    }
    func_00102E90(p);
}
