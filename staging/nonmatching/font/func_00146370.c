/* func_00146370 (0x146370, 0x3C, font.c) -- PARKED, batch 94: best 80.0% (3 bad, comp 14 vs
   orig 15 insns), 8 runs. Diff class: branch shape only - every instruction but one is right.
   The original ends the r >= rec->n case with an extra jump to the next instruction:
       sltu v1,v0,v1 / bnez v1,end / nop / b end / addiu v0,zero,8 / end: jr ra
   ours has no `b end` (the addiu falls through). Tried (scratch, all 80.0% or worse): the
   form below, `goto done`, the two cases nested as if / else, a nested ternary with one
   return, an early return inside the else, a do { break; } while (0), a u8 parameter (worse:
   the callers get an andi).
   Not tried (cap): it is the shape of an if / else whose empty then-branch still jumps over
   the else - what `x = MAX(x, max)` gives in func_001475B0 (batch 94 idiom). First try
   `if (r < rec->n) {} else { r = 8; }` and `r = MAX(...)`-like ternaries
   `r = r < rec->n ? r : 8;` / `r = rec->n > r ? r : 8;`.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/font.c --variants staging/nonmatching/font/func_00146370.c --short
   What it does: the glyph index of character c in font rec: c | 0x80000000 for a 2-byte font
   (rec->f10 != NULL), else c - 0x20, or glyph 8 when that is past the font's glyph count. */
//@ func_00146370 0x146370
//== best
int func_00146370(FontRec *rec, int c) {
    int r;
    if (rec->f10 != NULL) {
        return c | 0x80000000;
    }
    r = c - 0x20;
    if (r >= rec->n) {
        r = 8;
    }
    return r;
}
