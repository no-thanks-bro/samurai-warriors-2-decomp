/* func_001A72A0 (0x1A72A0, 0x2D0, tu_001A1EB0) - PARKED at 98.3% (4 bad, 180 / 180) since
 * batch 161; 95.1% in batch 153 (2 runs with the lessons of func_001A7580); batch 149 had it at
 * 73.3 percent with `optimizecontrolflow off` (template, 6 runs).
 * Batch 161 (1 run, the form found on func_001A6FD0): loop 1 writes through a pointer local
 * `p = (u8 *)GS + i; p[0x25AA] = b->a[i];` (an inline returning `(u8 *)GS + i` gives the same):
 * the remainder now has the original's shape `addu GS, i; sb 0x25AA(..)`. Left: one register
 * swap there - the original loads the byte into v0 (the register of b + i) and puts GS + i in a0;
 * ours puts GS + i into v0 and the byte in a0. Same class as func_001A6FD0's last swap.
 * (older text, batch 153:)
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A72A0.c
 * The inverse of func_001A6FD0 (parked too): when the save copy's first word D_004E18F8 equals
 * the game state's first word, the buffer bd.buf goes back into the game state, the two
 * players' characters / officers back into GS->chr[ch[k]] / GS->off[of[k]], then
 * func_001A7570.
 * D_004E18F8 must be declared as an array (a scalar u32 extern is put in .sdata: gp-relative).
 * What batch 153 changed: loops 2 and 3 write DIRECT members (`D_004DEAB0.pad2648[..]`), one
 * counter i for every loop, `b = &GS->bd.buf` inside the if, the ch / of base a pointer local
 * `d = &GS->bd` assigned right before the player loop (the original's D_004E18FC + k per pass).
 * Left: only loop 1's remainder - the original `addu a0, GS, i; sb v0, 0x25AA(a0)`, ours `addiu
 * v0, i, 0x25AA; addu v0, GS, v0; sb a0, 0(v0)` (the class of func_001A7580 / func_001A6FD0; the
 * forms tried are listed in func_001A7580.c; nested structs `((T *)&D_004DEAB0)->s.a[i]`, a
 * `[1][0x801]` member and a struct of the 0x801 bytes did not move it either). */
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
/* batch 292 (regwhatif: renumber - the remainder's byte after GS + i; 2 forms, 19 versions): the
 * byte in a declared local (u8 / u32 / int, either declaration and statement order) is
 * substituted (4 bad); p with two definitions or a copy breaks the unrolled main loop (57-75%).
 * Batch 165's open class; no new lead. */
extern u32 D_004E18F8[];
void func_001A7570(void);
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
//@ func_001A72A0 0x1a72a0
//== best
void func_001A72A0(void) {
    T1ABuf *b;
    T1ABd *d;
    int i;
    u8 *p;
    if (D_004E18F8[0] == GS->f0000) {
    b = &GS->bd.buf;
    D_004E0BF8[0] = b->money;
    D_004E0BFC[0] = b->f4;
    for (i = 0; i < 0x801; i++) {
        p = (u8 *)GS + i;
        p[0x25AA] = b->a[i];
    }
    for (i = 0; i < 0x11; i++) {
        D_004DEAB0.pad2648[0x2DBE - 0x2648 + i] = b->b[i];
    }
    for (i = 0; i < 10; i++) {
        D_004DEAB0.pad2648[0x2DCF - 0x2648 + i] = b->c[i];
    }
    D_004E1889[0] = b->d[0];
    D_004E188A[0] = b->d[1];
    D_004E188B[0] = b->d[2];
    D_004E188C[0] = b->d[3];
    D_004E188D[0] = b->d[4];
    d = &GS->bd;
    for (i = 0; i < 2; i++) {
        if (d->ch[i] < 0x1A) {
            GS->chr[d->ch[i]] = GS->bd.chr[i];
        }
        if (d->of[i] < 0x36) {
            GS->off[d->of[i]] = GS->bd.off[i];
        }
    }
    func_001A7570();
    }
}
//== b153
void func_001A72A0(void) {
    T1ABuf *b;
    T1ABd *d;
    int i;
    if (D_004E18F8[0] == GS->f0000) {
    b = &GS->bd.buf;
    D_004E0BF8[0] = b->money;
    D_004E0BFC[0] = b->f4;
    for (i = 0; i < 0x801; i++) {
        GS->f25AA[i] = b->a[i];
    }
    for (i = 0; i < 0x11; i++) {
        D_004DEAB0.pad2648[0x2DBE - 0x2648 + i] = b->b[i];
    }
    for (i = 0; i < 10; i++) {
        D_004DEAB0.pad2648[0x2DCF - 0x2648 + i] = b->c[i];
    }
    D_004E1889[0] = b->d[0];
    D_004E188A[0] = b->d[1];
    D_004E188B[0] = b->d[2];
    D_004E188C[0] = b->d[3];
    D_004E188D[0] = b->d[4];
    d = &GS->bd;
    for (i = 0; i < 2; i++) {
        if (d->ch[i] < 0x1A) {
            GS->chr[d->ch[i]] = GS->bd.chr[i];
        }
        if (d->of[i] < 0x36) {
            GS->off[d->of[i]] = GS->bd.off[i];
        }
    }
    func_001A7570();
    }
}
