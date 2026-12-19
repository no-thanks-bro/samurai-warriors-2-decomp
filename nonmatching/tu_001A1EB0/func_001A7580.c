/* func_001A7580 (0x1A7580, 0x400, tu_001A1EB0) - PARKED at 98.4% (4 bad, 255 / 255) since
 * Batch 288: regwhatif says renumber - the dest address (r73) before the byte load (r71 / r72),
 * the class of func_001A6FD0; not tried (its sibling's three forms failed alike).
 * batch 161; batch 153 (template, ~14 runs): 96.1% (14 bad, 255 / 255).
 * Batch 161 (1 run, the form found on func_001A6FD0): loop 1 reads through a pointer local
 * `p = (u8 *)GS + i; s->bd.buf.a[i] = p[0x25AA];` (in the cast_view version, no g block; an
 * inline returning `(u8 *)GS + i` gives the same): the remainder now has the original's
 * `addu GS, i; lbu 0x25AA(..)` and i / the nop are right. Left: one register swap there - the
 * original has the dest address (s + i) in a0 and GS + i / the byte in v1, ours the other way
 * round (func_001A6FD0's last swap, same class).
 * (older text, batch 153:)
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A7580.c
 * The third member of the save-copy family (func_001A6FD0 / func_001A72A0, both parked): it fills
 * the SECOND snapshot GS + 0x38AC (D_004E235C, the unit's new T1AGs.sn2 = T1ASnap: the game
 * state's first word, then a T1ABd) - the buffer words, the 0x801 / 0x11 / 10 / 5 bytes, both
 * players' characters (a struct copy, then the 8 stat words again, ch[] reloaded for each) and
 * officers, last the first word.
 * Exact (and new for the family):
 *  - the snapshot is a MEMBER of the cast view: `T1ASnap *s = &GS->sn2;`. With
 *    `extern T1ASnap D_004E235C` (pointer or macro) MWCC knows source and destination are
 *    different objects and batches three loads before the stores; inside GS the byte loops
 *    alternate load / store strictly, as the original (49% -> 70%);
 *  - loop 3 (GS + 0x2DCF) as a DIRECT member `D_004DEAB0.pad2648[0x2DCF - 0x2648 + i]`: with the
 *    cast view it shares its base with loop 1, whose IV then is a `daddu` copy (70% -> 95.3%);
 *  - loop 2 (0x2DBE) direct (its remainder folds %lo(D_004E186E), as the original);
 *  - ONE counter i reused for every loop, the player loop included (k as its own local gives it
 *    the highest register);
 *  - the 8 extra stat words: a `for (j < 8)` loop after the struct copy (fully unrolled).
 * Left: loop 1's remainder. The original computes `addu v1, GS, i; lbu 0x25AA(v1)` with a fresh
 * `lui / addiu` of GS (shared with loop 2's IV); with the constant base GS (cast view, direct
 * element, row pointer `((u8 (*)[1])GS)[i][0x25AA]`, `((u8 *)GS + i)[0x25AA]`, 1-byte structs,
 * u32 index ...) MWCC always forms `addiu a0, i, 0x25AA; addu a0, GS, a0; lbu 0(a0)` (95.3%);
 * a struct-pointer cast of `(u8 *)GS + i` kills the unrolling's IV (66.7%); a pointer local
 * `g = GS` (this best version, in a block) gives `(i + g)` + 0x25AA but keeps g in a register
 * (no fresh lui) and builds the IV as `addu a2, g, i` (96.1%). The 0x1A6FD0 / 0x1A72A0 remainders
 * are the same class - one fix would serve all three. Also left: i in a3 (original t0); the
 * alignment nop before the 0x3B-word copy loop comes back once the count before it is right. */
/* Batch 165 (10 miniature runs, scratch, the queue's cap; per-function runs not spent): the
 * remainder of loop 1 (the byte copy unrolled by 4) numbers the destination address before the
 * byte's load in the original; MWCC numbers a scalar assignment's right side first, always. A
 * 1-byte struct / union copy `*(S1 *)&b[i] = *(S1 *)&GS[i]` numbers the left side first and gives
 * the remainder exactly, but then the main loop strength-reduces the destination (81-87
 * instructions for the original's 67). No effect: cast-view / member destinations, comma
 * expressions, destination pointer locals, inlines, b as a parameter or a loaded pointer, i as
 * a later web, u32 / s8 types, chained assignment, memcpy, whole-struct copies (a counted lb / sb
 * loop). A loop-carried `p++` gives the main loop but reuses p in the remainder (one instruction
 * short). Open class: docs/notes/batch165.md, guide section 6 (batch 165). */
//@ func_001A7580 0x1A7580
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
//== best
void func_001A7580(void) {
    T1ASnap *s = &GS->sn2;
    int i;
    u8 *p;
    s->bd.buf.money = D_004E0BF8[0];
    s->bd.buf.f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        p = (u8 *)GS + i;
        s->bd.buf.a[i] = p[0x25AA];
    }
    for (i = 0; i < 0x11; i++) {
        s->bd.buf.b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        s->bd.buf.c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    s->bd.buf.d[0] = D_004E1889[0];
    s->bd.buf.d[1] = D_004E188A[0];
    s->bd.buf.d[2] = D_004E188B[0];
    s->bd.buf.d[3] = D_004E188C[0];
    s->bd.buf.d[4] = D_004E188D[0];
    for (i = 0; i < 2; i++) {
        s->bd.ch[i] = GS->pl[i].chara;
        if (s->bd.ch[i] < 0x1A) {
            s->bd.chr[i] = GS->chr[s->bd.ch[i]];
            {
                int j;
                for (j = 0; j < 8; j++) {
                    s->bd.chr[i].st.v[j] = GS->chr[s->bd.ch[i]].st.v[j];
                }
            }
        }
        s->bd.of[i] = GS->mine[i].f0;
        if (s->bd.of[i] < 0x36) {
            s->bd.off[i] = GS->off[s->bd.of[i]];
        }
    }
    s->f0 = GS->f0000;
}
//== b153
void func_001A7580(void) {
    T1ASnap *s = &GS->sn2;
    int i;
    s->bd.buf.money = D_004E0BF8[0];
    s->bd.buf.f4 = D_004E0BFC[0];
    {
        T1AGs *g = GS;
        for (i = 0; i < 0x801; i++) {
            s->bd.buf.a[i] = g->f25AA[i];
        }
    }
    for (i = 0; i < 0x11; i++) {
        s->bd.buf.b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        s->bd.buf.c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    s->bd.buf.d[0] = D_004E1889[0];
    s->bd.buf.d[1] = D_004E188A[0];
    s->bd.buf.d[2] = D_004E188B[0];
    s->bd.buf.d[3] = D_004E188C[0];
    s->bd.buf.d[4] = D_004E188D[0];
    for (i = 0; i < 2; i++) {
        s->bd.ch[i] = GS->pl[i].chara;
        if (s->bd.ch[i] < 0x1A) {
            s->bd.chr[i] = GS->chr[s->bd.ch[i]];
            {
                int j;
                for (j = 0; j < 8; j++) {
                    s->bd.chr[i].st.v[j] = GS->chr[s->bd.ch[i]].st.v[j];
                }
            }
        }
        s->bd.of[i] = GS->mine[i].f0;
        if (s->bd.of[i] < 0x36) {
            s->bd.off[i] = GS->off[s->bd.of[i]];
        }
    }
    s->f0 = GS->f0000;
}
//== cast_view
void func_001A7580(void) {
    T1ASnap *s = &GS->sn2;
    int i;
    s->bd.buf.money = D_004E0BF8[0];
    s->bd.buf.f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        s->bd.buf.a[i] = GS->f25AA[i];
    }
    for (i = 0; i < 0x11; i++) {
        s->bd.buf.b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        s->bd.buf.c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    s->bd.buf.d[0] = D_004E1889[0];
    s->bd.buf.d[1] = D_004E188A[0];
    s->bd.buf.d[2] = D_004E188B[0];
    s->bd.buf.d[3] = D_004E188C[0];
    s->bd.buf.d[4] = D_004E188D[0];
    for (i = 0; i < 2; i++) {
        s->bd.ch[i] = GS->pl[i].chara;
        if (s->bd.ch[i] < 0x1A) {
            s->bd.chr[i] = GS->chr[s->bd.ch[i]];
            {
                int j;
                for (j = 0; j < 8; j++) {
                    s->bd.chr[i].st.v[j] = GS->chr[s->bd.ch[i]].st.v[j];
                }
            }
        }
        s->bd.of[i] = GS->mine[i].f0;
        if (s->bd.of[i] < 0x36) {
            s->bd.off[i] = GS->off[s->bd.of[i]];
        }
    }
    s->f0 = GS->f0000;
}
