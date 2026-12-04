/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_0018DD90 (0x18DD90, 0xA0) -- MATCH without its `#pragma opt_propagation off`, and with
   the outer loop as a plain `for` (no hand-written if + do-while).
   What replaces the pragma: the inner counter j has an enum type (FldJ), which keeps the inner
   loop's constant-init guard (slti at, j(=0), 2) - guide §6 rule of batch 90;
   docs/notes/batch90.md. The outer u8 loop's guard is folded (blez f54) as in the original.
   FldJ is shared with Field__func_0018CCD0.c and Field__func_00190350.c: the unit needs the
   typedef once.
   Checked against: a scratch copy of src/Field.c with all its `opt_propagation off` pragma
   lines removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Field.c --variants staging/fixes/Field__func_0018DD90.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_propagation off` above the function, the
   `#pragma pop` below it and the comment about the pragma above them, then
     tools/dk.sh python3 tools/apply_variant.py src/Field.c staging/fixes/Field__func_0018DD90.c fix
   and check with mwcc_try.py src/Field.c. */
//@ func_0018DD90 0x18dd90
typedef enum { FLD_J0 } FldJ;
//== fix
void func_0018DD90(StageHdr *h)
{
    u8 i;
    FldJ j;
    for (i = 0; i < h->f54; i++) {
        for (j = 0; j < 2; j++) {
            func_0018DE30(h, (u8 *)h->f50 + i * 0x80, j);
        }
    }
}
