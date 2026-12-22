/* func_002AD970 (0x2AD970, 0x570) -- PARKED, batch 70: best 99.4% (3 bad, comp 347 vs orig 347).
   Builds the character list W.list / W.n for the select screen (k = 0: player 1, else 2): every
   character i < 0x1A whose bit is set in the game state's flags (D_004DEAB0 + 0x2144), by game
   mode D_004E2DC0: mode 0 (k = 0) skips the two slot-less characters (6, 12 -> slot 0x18) and
   puts the cursor on the character in D_0039C710's slot; k != 0 skips D_004E2DF0 and puts the
   cursor on D_0039C714; modes 1 / 2 the same without the slot test; mode 3 skips characters a
   board-game player already has (SG_GAME->pl[j].fD, j < func_003271D0()).
   Re-run (batch 73: promoted; against the INCLUDE_ASM line of src/SceneCharaSel.c, 99.4%):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants nonmatching/SceneCharaSel/func_002AD970.c --short
   Solved (exact): the slot map as an inline with a 26-case switch (`int s = 0;` and `case 0:
   s = 0; break;` - a bare `case 0: break;` drops the original's empty `b join; nop` block and
   the jump table points at the join), used three times (its three jump tables jtbl_0038DAB0 /
   0x38DA40 / 0x38D9D0 come out of the C in the original order: the later switch's table first);
   the flag test through a cast view of D_004DEAB0 (`lbu 0x2144(base)`); `int j; int found = 0;`
   (j declared first: j = s3, found = s2); the list stores duplicated in every arm (CS_ADD).
   Residual (3 bad): the k == 0 arm of mode 0. The original keeps the slot test's constant 0x18
   in a1 and D_0039C710 in a2 and loads D_0039C710 AFTER `beq t0, a1` (a `nop` in the delay
   slot). Reading D_0039C710 into `int d` BEFORE the test (this file) gives the original's
   registers but MWCC moves the load into the delay slot; reading it after the test (in the
   `if` block, as a block local, a function-scope local assigned inside, or directly in the
   calls) keeps the load in place but swaps a1 / a2 everywhere in that arm (36 bad).
   Tried (12 runs): `c != 0x18` / `continue` / nested ifs / operands swapped / a ternary; a
   macro instead of the inline (same code); u32 parameter or result for the inline; `int c` at
   function scope; d as u8 (175 bad) / u32; a volatile read of d (same as plain); d read before
   the first switch (10 bad). Ideas left: a `goto` form for the slot test, a second symbol for
   D_0039C710, the k == 0 arm's statements permuted with gen_variants (whole arm), scheduling
   pragmas around the function.
   batch 292: regwhatif on the read-after-the-test form (load after `beq; nop`, 36 bad) says
   renumber: the D_0039C710 load (r92) before the test's constant 0x18 (r91, reused for cs_slot's
   case 0x18), or swap them; d as a two-definition local (block / function scope, reused for
   D_0039C714) leaves the load's number as it is; labels or a goto keep the load in the delay slot;
   pragmas over three forms: no change. */
typedef struct {
    u8 pad0[0x2144];
    u8 flags[0x40];
} CsGs2;
#define CS_ADD(w)                   \
    (w)->list[(w)->n] = i;          \
    (w)->n++;
//@ func_002AD970 0x2ad970
//== best
void func_002AD970(int k)
{
    CsWork *const w = &W;
    int i;


    W.n = 0;
    W.cur = 0;
    for (i = 0; i < 0x1A; i++) {
        if (((CsGs2 *)&D_004DEAB0)->flags[i >> 3] & (u8)(1 << (i % 8))) {
            if (D_004E2DC0[0] == 0) {
                if (k == 0) {
                    int c = cs_slot(i);
                    int d = D_0039C710;

                    if (c != 0x18) {
                        if (cs_slot(d) < 0x18 && c == cs_slot(d)) {
                            w->cur = w->n;
                        }
                        CS_ADD(w)
                    }
                } else if (i != D_004E2DF0[0]) {
                    if (D_0039C714 < 0x1A && i == D_0039C714) {
                        w->cur = w->n;
                    }
                    CS_ADD(w)
                }
            } else if (D_004E2DC0[0] == 1 || D_004E2DC0[0] == 2) {
                if (k == 0) {
                    if (D_0039C710 < 0x1A && i == D_0039C710) {
                        w->cur = w->n;
                    }
                    CS_ADD(w)
                } else if (i != D_004E2DF0[0]) {
                    if (D_0039C714 < 0x1A && i == D_0039C714) {
                        w->cur = w->n;
                    }
                    CS_ADD(w)
                }
            } else if (D_004E2DC0[0] == 3) {
                int j;
                int found = 0;

                for (j = 0; j < func_003271D0(); j++) {
                    if (i == SG_GAME->pl[j].fD) {
                        found = 1;
                    }
                }
                if (!found) {
                    CS_ADD(w)
                }
            }
        }
    }
}
