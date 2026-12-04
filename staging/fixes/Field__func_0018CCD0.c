/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_0018CCD0 (0x18CCD0, 0x1D0) -- MATCH without its `#pragma opt_propagation off`, and with
   both outer loops as plain `for` loops (no hand-written if + do-while).
   What replaces the pragma: the inner counter j has an enum type (FldJ). The pragma was there
   only for the inner loop's unfolded constant-init guard (slti at, j(=0), 4); MWCC keeps that
   guard for an enum counter (guide §6 rule of batch 90; docs/notes/batch90.md). The u8 outer
   loops' guards are folded by MWCC itself once propagation is on, so `for` gives them.
   FldJ is shared with Field__func_0018DD90.c and Field__func_00190350.c: the unit needs the
   typedef once (put it with the unit's types).
   Checked against: a scratch copy of src/Field.c with all its `opt_propagation off` pragma
   lines removed (those of 0x18CCD0, 0x18DD90 and 0x190350; the opt_rebuildconditionals pair
   of 0x18F0F0 stays):
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Field.c --variants staging/fixes/Field__func_0018CCD0.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_propagation off` above the function and
   the `#pragma pop` below it, then
     tools/dk.sh python3 tools/apply_variant.py src/Field.c staging/fixes/Field__func_0018CCD0.c fix
   and check with mwcc_try.py src/Field.c. */
//@ func_0018CCD0 0x18ccd0
typedef enum { FLD_J0 } FldJ;
//== fix
void func_0018CCD0(StageHdr *h, FldPart *part)
{
    FldInfo *info = (FldInfo *)part->p;   /* loaded right after part->size */
    u32 size;
    u8 i;
    FldCell *c;
    FldJ j;
    u8 *src;
    h->f54 = part->size >> 6;
    h->f55 = 0;
    h->fF9 = 0;
    size = h->f54 * sizeof(FldCell);
    h->f50 = func_00102D00(size);
    func_00118BC0(h->f50, size);
    for (i = 0; i < h->f54; i++) {
        c = fld_rec(h, i);
        c->f0 = &info[i];
        c->f10 = c->f0->f0;
        func_00118E30(c->f18, c->f0->f10, 8);
        func_00118BC0(c->f14, 3);
        c->f4 = h->f5C + c->f0->f1E * 16;
        if (c->f0->f8 != 0xFF) {
            h->f10[c->f0->f8][0] = i;
            h->f55++;
        }
        for (j = 0; j < 4; j++) {
            if (c->f18[j] & 1) {
                h->fF9++;
            }
        }
    }
    if (D_004E2F7C[0] == 1) {
        src = func_003525B0(4);
        for (i = 0; i < h->f54; i++, src += 0x10) {
            func_00118E30(&fld_rec(h, i)->f10, src, 0x10);
        }
    }
}
