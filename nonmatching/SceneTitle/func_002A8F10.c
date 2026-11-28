/* func_002A8F10 (0x2A8F10, 0xF0, leaf, integer + 64-bit flag word) -- parked, batch 54:
   56.7% (29 bad, orig 60 / comp 60), 6 runs (2 whole-file + 4 --variants runs, 70 versions).
   Family: func_002A9000 / func_002A90F0 / func_002A91E0 are the same code with the window
   B = 11 / 12 / 13 bits (only the constants 0x3FF / -0x400 / sra 10 change; normalised diff
   1.000), so they follow this one (each 2 whole-file runs, same 72 -> 29 bad picture).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/SceneTitle.c --variants nonmatching/SceneTitle/func_002A8F10.c --short
   (non-static here so it compiles against src/SceneTitle.c's extern prototype; when it matches,
   the four must become `static` again and be defined above func_002A92D0: func_002A9360 keeps
   the allocated buffer in v0 across func_002A92D0 -> func_002A8F10.., which never write v0.)
   Residual (pattern: register colouring that survives the linkage): every instruction and the
   whole schedule are right; only the colours differ. Original, ascending: code v1, n a2, f a3,
   m t0, p t1, (-0x400) t2, len t3, w t4, (0x8000000000000000) t5, lit t6, start t7 (no t8;
   the -4 mask shares t1 with p, the code-offset temp a2 with n). Ours (best, initialisers in
   the order start, lit, m, f, n, code): code v1, n a2, f a3, m t0 right, but lit t1, start t2,
   the loop temps t3..t8 (p t8). Tried: 10 orders of the initialised declarations x the loop
   variables w / len / p at the top, in the middle or block-local (30 versions: 72 -> 29 bad,
   the order start, lit, m, f, n, code best); a separate walker `u8 *d = dst` (33); index
   writes `dst[n++]` / `lit[k++]` with for / while copy loops (45+); start / lit / code declared
   without initialisers and assigned later in 6 orders (29+). Untried: types of n / w / len,
   the flag word read through an index into h->flags.
   The family as one macro (what src/SceneTitle.c had in batch 54):

     #define ST_UNLZ(name, B) static void name(StLz *h, u8 *dst) { ... }   with
     len = w & ((1 << B) - 1); p = start + ((n & -(1 << B)) + len - 1);
     if ((n & ((1 << B) - 1)) < len) p -= 1 << B; len = (w >> B) + 3;
*/
//@ func_002A8F10 0x2a8f10
//== best
void func_002A8F10(StLz *h, u8 *dst)
{
    u8 *start = dst;
    u8 *lit = (u8 *)h + (h->lit & ~3);
    u64 m = 0;
    u64 *f = (u64 *)h + 1;
    int n = 0;
    u16 *code = (u16 *)((u8 *)h + (h->code & ~3));

    for (;;) {
        m >>= 1;
        if (m == 0) {
            m = 0x8000000000000000;
            f++;
        }
        if (*f & m) {
            *dst++ = *lit++;
            n++;
        } else {
            int w; int len; u8 *p;
            w = *code;
            len = w & 0x3FF;
            if (len == 0) {
                return;
            }
            p = start + ((n & -0x400) + len - 1);
            if ((n & 0x3FF) < len) {
                p -= 0x400;
            }
            len = (w >> 10) + 3;
            code++;
            n += len;
            for (; len != 0; len--) {
                *dst++ = *p++;
            }
        }
    }
}

