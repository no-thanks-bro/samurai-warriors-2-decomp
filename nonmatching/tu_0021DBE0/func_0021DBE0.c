/* func_0021DBE0 (0x21DBE0, 0x3EC, tu_0021DBE0) -- PARKED, batch 94: best 97.6% (6 bad, comp 249
   vs orig 251 insns), 8 runs. Diff class: one sign extension. Everything else is exact,
   registers included. At the `found:` block the original copies *pu (CSE'd in t9 from the
   last check) with a sign extension before the add:
       dsll32 a3,t9,16 / dsra32 a3,a3,16 / ... / addu a2,a3,a2      (e[2] = *pu + pos[0] * 5)
   ours adds t9 directly (2 instructions fewer; the rest is the moved branch offsets).
   What decided the rest (keep it): the restore flag read as `*(volatile int *)D_004E2F7C`
   (the original reloads it every pair; plain, MWCC hoists it); `d = 8;` before the direction
   loop (8 = "no direction", scheduled into the loop guard's delay slot); the counter k of
   that loop an enum (PairK, the kept constant-init guard); `(u32)k < 2` (sltiu; the loop's
   own compare is slti); `pos[i] = pos[i] + dx` (full lw of the tables; `+=` narrows them to
   lbu); `n = 0;` after the a / b selection; `s16 n;` declared right after `u8 i;` (gives the
   original's s5 .. s0 = n, pu, pv, a, b, cell); the boolean pair as `(... & m) == 0`
   (xor / sltiu; `!(...)` gives sltu / xori).
   Tried for the extension, no change: `(s16)*pu`, `pos[0] * 5 + *pu`, an inline
   pair_free(c, x, y) with s16 or int parameters, `x = *pu;` before each check with
   `s16 x`, s16 / int locals at found.
   Lead for the next try (not looked at, cap): version h2 below - `1 << (x = *pu)` inside the
   three checks before a `goto found` and `e[2] = x + ...` - compiles to the original's length
   (251) at 32.3%, i.e. probably with the extension but rotated registers (the new s16 x takes
   one). Try h2 with x declared at other places (first / after n / last).
   Batch 97 (4 runs, 32 versions, nothing better than 97.6%): h2 with `s16 x` / `int x` at every
   place of the declaration list (40 versions: all 32.3% - x is a new real variable that takes an
   s-register and rotates the others; the original has no such variable); the random loop's
   increment as `(*pu)++`, `*pu += 1`, `(*pu += 1) == 5` (97.6%), `*pu = *pu + 1` (94.0%), `>= 5`
   (33.1%); the found block through an inline with s16 / int parameters (`dbe_sub(*pu, pos[0])`:
   97.6%; a void inline taking e: 33.5%), block-local s16 copies of *pu / *pv (33.5%), and *pu
   stored first into a dead s16 / int local of the function (a later web: `a = *pu;`, `n = *pu;`,
   `dx = *pu;`: 97.6%, no extension). The original's extension at found looks like an int -> s16
   conversion of the CSE'd t9 (as `n++` gives `dsll32 / dsra32 16` for the s16 n); which source
   needs an s16 there is open.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0021DBE0.c --variants nonmatching/tu_0021DBE0/func_0021DBE0.c --short
   What it does: for each StageHdr f10 pair: [1] = the record's f17 in the restore pass
   (D_004E2F7C == 1) else 0xFF; the record's first direction k (0..3) whose f18[2k] has bit
   0x11 set; the neighbour cell in direction 2k; then [2] / [3] = a sub-cell (x * 5 + col,
   z * 5 + row) on the shared edge that is free in both cells' 5 x 5 bit grids (FldInfo f18),
   tried from the middle outwards (2, 3, 1, 4, 0), else the r-th free sub-cell of the
   neighbour (r = random % 25).
   no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r55 one value in
   ours, a3 / t9 in the original. */
//@ func_0021DBE0 0x21DBE0
//== best
void func_0021DBE0(StageHdr *h)
{
    u8 pos[2];
    s16 v;
    s16 u;
    u8 i;
    s16 n;
    u8 *e;
    FldCell *rec;
    FldCell *cell;
    PairK k;
    int d;
    int dx;
    int dz;
    s16 *pu;
    s16 *pv;
    s16 a;
    s16 b;
    u32 r;
    int c1;
    int c2;

    for (i = 0; i < h->f55; i++) {
        e = h->f10[i];
        rec = fld_rec(h, e[0]);
        if (*(volatile int *)D_004E2F7C == 1) {
            e[1] = rec->f17;
        } else {
            e[1] = 0xFF;
        }
        d = 8;
        for (k = 0; k < 4; k++) {
            d = k * 2;
            if (rec->f18[d] & 0x11) {
                break;
            }
        }
        if (k == 0 || k == 2) {
            pu = &u;
            pv = &v;
        } else {
            pu = &v;
            pv = &u;
        }
        if ((u32)k < 2) {
            a = 4;
            b = 0;
        } else {
            a = 0;
            b = 4;
        }
        n = 0;
        dx = D_003772E0[d];
        dz = D_00377300[d];
        *(u16 *)pos = rec->f0->f4;
        pos[0] = pos[0] + dx;
        pos[1] = pos[1] + dz;
        cell = fld_cell(h, pos);
        for (; ; n++) {
            if (n > 2) {
                r = pair_rand() % 25;
                *pu = 0;
                *pv = 0;
                for (;;) {
                    if (!(cell->f0->f18[*pv] & (1 << *pu))) {
                        if (r == 0) {
                            goto found;
                        }
                        r--;
                    }
                    if (++*pu == 5) {
                        *pu = 0;
                        if (++*pv == 5) {
                            *pv = 0;
                        }
                    }
                }
            }
            if (n != 0) {
                v = n + 2;
                if (v < 5) {
                    u = a;
                    c1 = (rec->f0->f18[*pv] & (1 << *pu)) == 0;
                    u = b;
                    c2 = (cell->f0->f18[*pv] & (1 << *pu)) == 0;
                    if (c1 && c2) {
                        goto found;
                    }
                }
            }
            v = 2 - n;
            u = a;
            c1 = (rec->f0->f18[*pv] & (1 << *pu)) == 0;
            u = b;
            c2 = (cell->f0->f18[*pv] & (1 << *pu)) == 0;
            if (c1 && c2) {
                goto found;
            }
        }
found:
        e[2] = *pu + pos[0] * 5;
        e[3] = *pv + pos[1] * 5;
    }
}
//== h2
void func_0021DBE0(StageHdr *h)
{
    u8 pos[2];
    s16 v;
    s16 u;
    u8 i;
    s16 n;
    u8 *e;
    FldCell *rec;
    FldCell *cell;
    PairK k;
    int d;
    int dx;
    int dz;
    s16 *pu;
    s16 *pv;
    s16 a;
    s16 b;
    u32 r;
    int c1;
    int c2;
    s16 x;

    for (i = 0; i < h->f55; i++) {
        e = h->f10[i];
        rec = fld_rec(h, e[0]);
        if (*(volatile int *)D_004E2F7C == 1) {
            e[1] = rec->f17;
        } else {
            e[1] = 0xFF;
        }
        d = 8;
        for (k = 0; k < 4; k++) {
            d = k * 2;
            if (rec->f18[d] & 0x11) {
                break;
            }
        }
        if (k == 0 || k == 2) {
            pu = &u;
            pv = &v;
        } else {
            pu = &v;
            pv = &u;
        }
        if ((u32)k < 2) {
            a = 4;
            b = 0;
        } else {
            a = 0;
            b = 4;
        }
        n = 0;
        dx = D_003772E0[d];
        dz = D_00377300[d];
        *(u16 *)pos = rec->f0->f4;
        pos[0] = pos[0] + dx;
        pos[1] = pos[1] + dz;
        cell = fld_cell(h, pos);
        for (; ; n++) {
            if (n > 2) {
                r = pair_rand() % 25;
                *pu = 0;
                *pv = 0;
                for (;;) {
                    if (!(cell->f0->f18[*pv] & (1 << (x = *pu)))) {
                        if (r == 0) {
                            goto found;
                        }
                        r--;
                    }
                    if (++*pu == 5) {
                        *pu = 0;
                        if (++*pv == 5) {
                            *pv = 0;
                        }
                    }
                }
            }
            if (n != 0) {
                v = n + 2;
                if (v < 5) {
                    u = a;
                    c1 = (rec->f0->f18[*pv] & (1 << *pu)) == 0;
                    u = b;
                    c2 = (cell->f0->f18[*pv] & (1 << (x = *pu))) == 0;
                    if (c1 && c2) {
                        goto found;
                    }
                }
            }
            v = 2 - n;
            u = a;
            c1 = (rec->f0->f18[*pv] & (1 << *pu)) == 0;
            u = b;
            c2 = (cell->f0->f18[*pv] & (1 << (x = *pu))) == 0;
            if (c1 && c2) {
                goto found;
            }
        }
found:
        e[2] = x + pos[0] * 5;
        e[3] = *pv + pos[1] * 5;
    }
}
