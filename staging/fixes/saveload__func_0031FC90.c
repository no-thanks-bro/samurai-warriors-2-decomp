/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_0031FC90 (0x31FC90, 0x60) -- MATCH without its `#pragma opt_unroll_loops off`.
   What replaces it: the loop test compares a signed counter with an unsigned bound
   (`int i; i < 0x23000u` - e.g. a sizeof of the 0x23000-byte image). MWCC does not unroll a
   loop whose test converts the counter between int and u32 (the guard is still folded and the
   pointer still strength-reduced) - guide §6 rule of batch 90; docs/notes/batch90.md.
   (`u32 i; i < 0x23000` as in src is unrolled 8x without the pragma.)
   Checked against: a scratch copy of src/saveload.c with that function's three pragma lines
   removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_saveload.c --variants staging/fixes/saveload__func_0031FC90.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_unroll_loops off` between the `//@` tag and
   the function and the `#pragma pop` below it (and the pragma remark in the comment above), then
     tools/dk.sh python3 tools/apply_variant.py src/saveload.c staging/fixes/saveload__func_0031FC90.c fix
   and check with mwcc_try.py src/saveload.c. */
//@ func_0031FC90 0x31fc90
//== fix
void func_0031FC90(SaveLoad *s)
{
    int i;
    u8 *p = s->buf;

    for (i = 0; i < 0x23000u; i++) {   /* signed counter, unsigned bound: not unrolled */
        SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
        *p++ = (SPR(u32, 0x15C) >> 16) & 0xF;
    }
    *(int *)(s->buf + 0x214C) = 0;
}
