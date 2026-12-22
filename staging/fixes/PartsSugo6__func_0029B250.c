/* func_0029B250 (0x29B250, 0x7C0): draws the pad set-up panel of player j (the panel whose input
   func_0029A830 handles). lerp[3] gives the alpha (0: nothing is drawn). State f591: 0 loads the
   player's set-up and goes on as 1; 1 = the four option rows (the row f509 bright, the others
   half as bright, a cursor bar once the lerp has ended), the two on / off pairs and the eight
   key rows; 2 = the key rows with row f512 lit; 3 = the same plus the key list (func_0029B0B0).
   Each state has its own help line.

   MATCH (batch 312 Part B, 493 / 493). What decided it:
   - func_0028D090 takes its floats before both trailing ints (as func_0028CF00);
   - `done` is func_001B4EF0's result and, in state 0, func_0029A5C0's: the original tests v0
     after either call, so that function is int and falls off its end;
   - the rectangle r as a PsBox (s16[4]: the template's loads in another order);
   - an `int i` of its own in state 2's block (s5; the other loops use s3).
   Edits outside the function, all needed BEFORE tools/check_fixes.py --apply:
   1. src/PartsSugo6.c: `static void func_0028D090(int i, s16 *r, u8 *a, int b, int c, f32 sx,
      f32 sy) {` -> `static void func_0028D090(int i, s16 *r, u8 *a, f32 sx, f32 sy, int b,
      int c) {` (still MATCH; this function is its only caller);
   2. src/PartsSugo6.c: `static void func_0029A5C0(int j) {` -> `static int func_0029A5C0(int j)
      {`, no return statement (still MATCH, and so is its caller func_0029A830);
   3. config/symbol_addrs.txt: `dpmul = 0x1251C0; // type:func` next to dpdiv (MWCC's double
      product; now func_001251C0);
   4. config/units.csv, PartsSugo6: .data 0x36CB10-0x36CB20 -> 0x36CB10-0x36CB50 (the rows t) and
      .sdata 0x39C138-0x39C188 -> 0x39C138-0x39C190 (r).
   Linkage: static (its one caller, func_0029C7A0, is in this unit, still asm). */
extern char *const D_003893A0;  /* .rodata string pointer words: the panel's help lines */
extern char *const D_00389334;
extern char *const D_003893A8;
extern char *const D_003893AC;
void func_002FBB50(CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k); /* tu_002F9D10.c */
void func_002FCC00(CpBuf *b, int i, int x, int y, int w, int h, int icon, int str, int k, u8 hl,
                   u8 alpha);   /* tu_002F9D10.c */
/* an option row of the panel: the screen position and the image */
typedef struct {
    int x;
    int y;
    int img;
} PsRow;

//@ func_0029B250 0x29B250
//== fix
static void func_0029B250(int j) {
    u8 a;
    u8 col[4];
    s16 out[4];
    PsSubX *s = (PsSubX *)&D_005C1290.s;
    PsWork *p = &D_005C1290;
    PsPadW *w = &D_005C1290.s.padw;
    int i;
    int done;
    done = func_001B4EF0(&D_005C1290.s.lerp[3], out, &a, 0, 1.0f);
    if (a == 0) {
        return;
    }
    switch (D_005C1290.f591) {
    case 0:
        done = func_0029A5C0(j);    /* no return value there: v0 as it is left */
        D_005C1290.f591 = 1;
    case 1: {
        PsRow t[4] = {{0x12, 0x4C, 0xF3}, {0x12, 0x6C, 0xF2}, {0x12, 0x8C, 0xF4}, {0x12, 0x13D, 0xF1}};
        if (done) {
            func_0030C740(-0x3C, t[s->f509].y - 2, 0x100, 0x1C, 0, a);
        }
        {
            PsBox r = {0x12, 0x5C, -1, -1};
            for (i = 0; i < 4; i++) {
                col[0] = col[1] = col[2] = 128.0 * (i == s->f509 ? 1.0 : 0.5);
                col[3] = a;
                r.y = t[i].y;
                func_0028D090(t[i].img, &r.x, col, 1.0f, 1.0f, 0, 0);
            }
        }
        func_001B1890(p->pack, 0xF7, 0xA8, 0xAB, 0, 0xB0, 0x80, a, 0, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        func_001B18F0(p->pack, (1 - w->f20) * 2 + 0xF8, 0x11E, 0x4B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_001B18F0(p->pack, w->f20 * 2 + 0xF9, 0x16A, 0x4B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_001B18F0(p->pack, (1 - w->f21) * 2 + 0xF8, 0x11E, 0x6B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_001B18F0(p->pack, w->f21 * 2 + 0xF9, 0x16A, 0x6B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_002FBB50(p->pack, 0xA6, 8, 0x89, 0, 0x1F0, 8, a, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        for (i = 0; i < 2; i++) {
            func_002FCC00(p->pack, 0xFF, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, w->key[i], 0, 0, a);
        }
        for (i = 0; i < 6; i++) {
            func_002FCC00(p->pack, 0xFF, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, w->key[i + 2], 0,
                          0, a);
        }
        switch (s->f509) {
        case 0:
        case 1:
            func_001AD6D0(D_003893A0, 0x80, 3);
            break;
        case 2:
        case 3:
            func_001AD6D0(D_00389334, 0x80, 3);
            break;
        }
        break;
    }
    case 2: {
        int i;
        func_001B1890(p->pack, 0xF7, 0xA8, 0xAB, 0, 0xB0, 0x80, a, 0, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        for (i = 0; i < 2; i++) {
            func_002FCC00(p->pack, 0xFF, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, w->key[i], 0, i == s->f512, a);
        }
        for (i = 0; i < 6; i++) {
            func_002FCC00(p->pack, 0xFF, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, w->key[i + 2], 0,
                          i + 2 == s->f512, a);
        }
        func_001AD6D0(D_003893A8, 0x80, 3);
        break;
    }
    case 3:
        func_001B1890(p->pack, 0xF7, 0xA8, 0xAB, 0, 0xB0, 0x80, a, 0, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        for (i = 0; i < 2; i++) {
            func_002FCC00(p->pack, 0xFF, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, w->key[i], 0, i == s->f512, a);
        }
        for (i = 0; i < 6; i++) {
            func_002FCC00(p->pack, 0xFF, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, w->key[i + 2], 0,
                          i + 2 == s->f512, a);
        }
        func_0029B0B0(0xB0, 0x5B, 0, 0xA0, 0xC8, a, 1, s->f513);
        func_001AD6D0(D_003893AC, 0x80, 3);
        break;
    }
}
