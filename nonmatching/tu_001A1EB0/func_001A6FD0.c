/* func_001A6FD0 (0x1A6FD0, 0x2D0, tu_001A1EB0) - PARKED at 97.8% (4 bad, 180 / 180) since
 * batch 161; 92.9% in batch 153 (2 runs with the lessons of func_001A7580); batch 149 had it at
 * 28 percent plain, 65 percent with `optimizecontrolflow off` (template, 6 runs).
 * Batch 161 (the loop-remainder class, 9 runs here): loop 1 reads through a pointer local
 * `p = (u8 *)GS + i; b->a[i] = p[0x25AA];` - the remainder is then the original's `addu a0, GS,
 * i; lbu 0x25AA(a0)` (and i comes out in t1), the length is exact. An inline returning
 * `(u8 *)GS + i` gives the same. Left: ONE register swap in the remainder: the original has the
 * dest address (b + i) in a1 and GS + i / the byte in a0, ours the other way round. Tried without
 * a change (all 97.8%): the dest as a pointer local (`q = &b->a[i]`, before / after p), the dest
 * through an inline (`*t1a_d(b, i) = ...`), the byte through a local, a copy inline taking (d, i),
 * a setter inline, `(p = ...)[0x25AA]`. Worse: int arithmetic `*(u8 *)((u32)GS + i + 0x25AA)`
 * and a two-definition p (`p = GS; p += i`) kill the unrolled IV (13%); an inline copy loop
 * taking `T1AGs *g` 81%; a static const pointer 86%; p given an earlier web (the money load)
 * 13%; a two-definition dest local 42%. Batch 161's other forms: scratch file forms in
 * docs/notes/batch161.md.
 * (older text, batch 153:)
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A6FD0.c
 * Writes the save copy of the board block: the buffer GS + 0x3080 (D_004E1B30 = bd.buf) gets the
 * money / 0x214C words, 0x801 bytes of GS + 0x25AA, 0x11 + 10 + 5 bytes of GS + 0x2DBE ..; then
 * for both players the character (0xEC, a word loop) and the officer (0x2C, lwc1 / swc1) into
 * bd.chr[k] / bd.off[k] with their ids in bd.ch[k] / bd.of[k]; last the first word of the game
 * state into D_004E18F8 (GS + 0x2E48).
 * What batch 153 changed (each from func_001A7580's template): loops 2 and 3 read DIRECT members
 * (`D_004DEAB0.pad2648[..]`: loop 3 through the cast view shared loop 1's base); ONE counter i for
 * every loop; the ch / of base is a pointer local `d = &GS->bd` assigned right before the player
 * loop (the original's D_004E18FC + k per pass; d at the top shifts every register); the five
 * D_004E1889.. bytes in their natural order now come out as the original's 89, 8A, 8C, 8D, 8B.
 * Left: loop 1's remainder (the original `addu a0, GS, i; lbu 0x25AA(a0)`, ours `addiu a1, i,
 * 0x25AA; addu a1, GS, a1; lbu 0(a1)` - the class of func_001A7580 / func_001A72A0, see
 * func_001A7580.c for every form tried), and from it i in t0 (original t1) and the alignment nop
 * before the character copy loop. */
//@ func_001A6FD0 0x1A6FD0
extern u32 D_004E18F8[];
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
//== best
void func_001A6FD0(void) {
    T1ABuf *b = &GS->bd.buf;
    T1ABd *d;
    int i;
    u8 *p;
    b->money = D_004E0BF8[0];
    b->f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        p = (u8 *)GS + i;
        b->a[i] = p[0x25AA];
    }
    for (i = 0; i < 0x11; i++) {
        b->b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        b->c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    b->d[0] = D_004E1889[0];
    b->d[1] = D_004E188A[0];
    b->d[2] = D_004E188B[0];
    b->d[3] = D_004E188C[0];
    b->d[4] = D_004E188D[0];
    d = &GS->bd;
    for (i = 0; i < 2; i++) {
        d->ch[i] = GS->pl[i].chara;
        if (d->ch[i] < 0x1A) {
            GS->bd.chr[i] = GS->chr[d->ch[i]];
        }
        d->of[i] = GS->mine[i].f0;
        if (d->of[i] < 0x36) {
            GS->bd.off[i] = GS->off[d->of[i]];
        }
    }
    D_004E18F8[0] = GS->f0000;
}
//== b153
void func_001A6FD0(void) {
    T1ABuf *b = &GS->bd.buf;
    T1ABd *d;
    int i;
    b->money = D_004E0BF8[0];
    b->f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        b->a[i] = GS->f25AA[i];
    }
    for (i = 0; i < 0x11; i++) {
        b->b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        b->c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    b->d[0] = D_004E1889[0];
    b->d[1] = D_004E188A[0];
    b->d[2] = D_004E188B[0];
    b->d[3] = D_004E188C[0];
    b->d[4] = D_004E188D[0];
    d = &GS->bd;
    for (i = 0; i < 2; i++) {
        d->ch[i] = GS->pl[i].chara;
        if (d->ch[i] < 0x1A) {
            GS->bd.chr[i] = GS->chr[d->ch[i]];
        }
        d->of[i] = GS->mine[i].f0;
        if (d->of[i] < 0x36) {
            GS->bd.off[i] = GS->off[d->of[i]];
        }
    }
    D_004E18F8[0] = GS->f0000;
}
