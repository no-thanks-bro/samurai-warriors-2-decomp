/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_00190350 (0x190350, 0x250) -- MATCH without its `#pragma opt_propagation off`.
   What replaces the pragma: the inner counter j has an enum type (FldJ), which keeps the inner
   loop's constant-init guard - guide §6 rule of batch 90; docs/notes/batch90.md. The rest is
   the body as it is in src/Field.c (the hand-written if + do-while outer loop with its byte
   offset stays: a plain `for` outer loop gives 76.2% / 94.5%).
   FldJ is shared with Field__func_0018CCD0.c and Field__func_0018DD90.c: the unit needs the
   typedef once.
   Checked against: a scratch copy of src/Field.c with all its `opt_propagation off` pragma
   lines removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Field.c --variants staging/fixes/Field__func_00190350.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_propagation off` above the function and
   the `#pragma pop` below it, then
     tools/dk.sh python3 tools/apply_variant.py src/Field.c staging/fixes/Field__func_00190350.c fix
   and check with mwcc_try.py src/Field.c. */
//@ func_00190350 0x190350
typedef enum { FLD_J0 } FldJ;
//== fix
void func_00190350(u8 kind)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->fF9;
    u16 *cells;
    u8 *dirs;
    u32 i;
    FldJ j;
    u8 c[2];
    u32 off;
    u16 *w;
    if (n != 0) {
        cells = func_00102D00(n * 2);
        dirs = func_00102D00(n);
        n = 0;
        i = 0;
        if (h->f54 != 0) {
            w = cells;
            off = 0;
            do {
                FldCell *r = (FldCell *)((u8 *)h->f50 + off);
                for (j = 0; j < 4; j++) {
                    *(u16 *)c = r->f0->f4;
                    if ((r->f18[j] & 1) && func_0018FF00(c, j, kind)) {
                        *w = *(u16 *)c;
                        dirs[n] = j;
                        n++;
                        w++;
                    }
                }
                i++;
                off += 0x80;
            } while (i < h->f54);
        }
        if (fb_ok(kind)) {
            u32 k = n ? fld_rand() % n : 0;
            func_0018FCA0((u8 *)&cells[k], dirs[k]);
        }
        func_00102E90(cells);
        func_00102E90(dirs);
    }
}
