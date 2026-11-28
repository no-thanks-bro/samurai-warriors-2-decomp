/* func_0029B0B0 - a --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_0029B0B0.c --short
 * Score in the real unit (batch 55): best 51 bad, orig 102 / comp 102, 66.7%. Unchanged from staging.
 * Once it matches: its two .sdata templates (0x39C178, 0x39C180) lie just past the unit's
 * sdata range in config/units.csv (0x39C148-0x39C175); widen the range to cover them.
 * Staging notes (staging/PartsSugo6.c, promoted in batch 55):
   PARKED (batch 51, 6 runs): best 66.7% (102/102 insns, 51 bad) with the
   form below; the same with an unrolled clear (while / for loops, volatile pointer) 77.5% (33
   bad). Certain: `u8 sel` (8th parameter, t3), w / h passed through to func_001A9110 (a3 / t0
   never set), r / q as 8-byte structs initialised from .sdata templates (0x39C178 r = {0, 0,
   0x88, 0x18}: the struct form loads only w / h, an s16[4] array loads all four; 0x39C180 q),
   func_0028CF00's colour argument a pointer (an `int` made MWCC hoist &col into an s-register).
   The 8-byte clear of the unused rectangle e is a rolled loop with a NULL test (`beqz v1; sb
   zero; addiu -1; addiu +1; nop; nop; bnez`; the same idiom at 0x29967C and 0x33603C): only
   do-while / `--n` forms (or opt_unroll_loops off) stay rolled. Residual: scheduling of the
   preamble - ours sets the clear pointer / count at the top and stores r.x first, the original
   sets them right before the beqz and stores r.y first. */
typedef struct { s16 x, y, w, h; } PsBox;
static inline void ps_clr(void *p, u32 n) {
    u8 *b = p;
    if (b) {
        do {
            *b++ = 0;
        } while (--n);
    }
}
//@ func_0029B0B0 0x29B0B0
//== best
void func_0029B0B0(int x, int y, int z, int w, int h, int alpha, int a, u8 sel) {
    PsBox r = {x + 0xE, y + 6, 0x88, 0x18};
    PsBox q = {0, 0, 0x88, 0x18};
    PsBox e;
    int i;
    ps_clr(&e, 8);
    e.x = x;
    e.y = r.y - 2;
    e.w = r.w;
    e.h = r.h + 4;
    func_001A9110(x, y, z, w, h, alpha, a);
    func_0030F810(x + 6, y + 6 + sel * 24, z, 0x98, 0x18, alpha, a);
    for (i = 0; i < 8; i++) {
        u8 col[4];
        col[0] = 0x80;
        col[1] = 0x80;
        col[2] = 0x80;
        col[3] = 0x80;
        func_0028CF00(0xF5, &r.x, &q.x, col, 0, a, 1.0f, 1.0f);
        r.y += 0x18;
        q.y += 0x18;
    }
}
