/* func_002AD970 (0x2AD970, 0x570) - batch 324 Part C: MATCH (was 99.4%).
 * What it is: builds the character list of the select screen for one player (k = 0: player 1, else 2) and puts the cursor on that player's character.
 *
 * Matched with #pragma opt_dead_assignments off (without it 89.6%: the slot test's constant 0x18 and
 * D_0039C710 have their registers swapped) and D_0039C710 written out in both calls of cs_slot (no local).
 * The three jump tables 0x38D9D0 / 0x38DA40 / 0x38DAB0 come from the C (the unit's .rodata range holds them).
 * The head adds one struct view and one macro; no include, extern or prototype.
 * By hand: the unit's head comment (24 of 25 in C, only func_002AABA0 left; the jump tables are C).
 * Linkage: its only caller is func_002ADEE0 of this unit (tools/refs.py): a static candidate, not tried. */
typedef struct {
    u8 pad0[0x2144];
    u8 flags[0x40];
} CsGs2;
#define CS_ADD(w)                   \
    (w)->list[(w)->n] = i;          \
    (w)->n++;
//@ func_002AD970 0x2ad970
//== best
#pragma push
#pragma opt_dead_assignments off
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

                    if (c != 0x18) {
                        if (cs_slot(D_0039C710) < 0x18 && c == cs_slot(D_0039C710)) {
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
#pragma pop
