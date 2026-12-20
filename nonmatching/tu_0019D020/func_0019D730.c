/* func_0019D730 (tu_0019D020 - the file map's row tu_0019D310, 0x320): PARKED by batch 238 -
   best 98.0% (version b294c, batch 294 Part C: 7 bad of 200, [code] one instruction short -
   the rate fold below); 96.0% `best` (batch 238: 8 bad of 200, one instruction short). A --variants file against the unit:
   tools/dk.sh python3 tools/mwcc_try.py src/tu_0019D020.c --variants nonmatching/tu_0019D020/func_0019D730.c
   Batch 237 (one run): batch 233's no-op cast on the base rate, `(f32)(s32)rate + ...`, the
   sum's other order, `(f32)(u32)rate`, `(s32)rate + ...`: all 96.0%, the fold into 100.0f stays.

   Best: "best" 96.0% - two misses: (1) the original converts the bonus base rate from its
   register (`mtc1 s0; cvt.s.w` - s0 = 100 set at entry), ours folds the constant into 100.0f
   (`lui 0x42C8; mtc1`), one instruction less; (2) `b &= ~0x80` keeps b in a1 and masks a copy
   for the mult (`and a1, a1, v1; andi v1, a1, 0xFF`, then `andi a1, a1, 0xFF` again for the
   switch), ours puts the cleared value in v1 and reuses one mask for both.
   What made it (83.2% -> 96.0%): the game state through cast views (`((GameState
   *)&D_004DEAB0)->pl[pl].chara`, `((GameChara *)&D_004DEAB0)[ch].fC5[0x25]`: base + index,
   then the field offset), `int b` with `(u8)b` at both uses, the bonus test as if / else into
   a T19DBool (`b == 0 ? 0 : (b & 0x80) == 0`: xor; sltiu), lv = 6 after the load of b,
   `(u8)b * D_0037A347[0]` (operand order), the two clamps in sc_ctrl.c 0x188340's u64 form
   (points `(u64)v + D_004E2FC8[0]`, money `D_004E0BF8[0] + (u64)(u32)v`).
   The function returns the new total (v0 = the stored word; the flag-0x10 exit returns the
   money word) - sc_ctrl.c / ItemModel.c declare it void (same code at their calls).
   Tried (5 runs + one pragma_variants run, --set all: nothing above 96.0%): rate updated as
   `rate += ...`, through an inline taking rate / b as arguments, `rate = 100` as a statement
   before the flag test, u8 b, the bonus test as a ternary or `&&`. Not tried: rate as a
   parameter-like local set in both branches, a float local for the product.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r66 one value in
   ours, v1 / a1 in the original; FPR r36 split too.
   Batch 294 Part C (one run, 32 versions: the `and` of `b &= ~0x80` and the two `(u8)b` uses):
   best 98.0% `b294c` - the switch on `(u32)(u8)b` (or `(u8)(u32)b`) instead of `(u8)b`: the
   front end no longer shares one `(u8)b` between the mult and the switch, so the masked b stays
   in a1 (`and a1, a1, v1; andi v1, a1, 0xFF`) and the switch re-masks it late (`andi a1, a1,
   0xFF`), as the original. `b = b & ~0x80` / `~0x80 & b`: the same; `(b & 0xFF)` in the mult
   95.0%; `switch (b & 0xFF)` 96.5%. Left: miss (1) only - the original converts rate = 100
   from s0 (`mtc1 s0; cvt.s.w`), ours folds it into 100.0f (lead: rate as a value the front end
   cannot fold - set in both branches of the flag test, or read through a volatile / an inline). */
//@ func_0019D730 0x19d730
//== b294c
int func_0019D730(int pl, int amt)
{
    int rate = 100;
    int lv;
    int ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    int b;
    T19DBool ok;
    if (D_004E2F70[0] & 0x10) {
        return D_004E0BF8[0];
    }
    b = ((GameChara *)&D_004DEAB0)[ch].fC5[0x25];
    lv = 6;
    if (b == 0) {
        ok = 0;
    } else {
        ok = (b & 0x80) == 0;
    }
    if (ok) {
        b &= ~0x80;
        rate = rate + 10.0f * (f32)(u32)((u8)b * D_0037A347[0]);
        switch ((u32)(u8)b) {
        case 1:
            lv = 1;
            break;
        case 2:
            lv = 3;
            break;
        case 3:
            lv = 4;
            break;
        case 4:
            lv = 5;
            break;
        }
    }
    switch (amt) {
    case 5:
        func_002513E0((u8)pl, 0x10, lv);
        break;
    case 25:
        func_002513E0((u8)pl, 0x11, lv);
        break;
    case 50:
        func_002513E0((u8)pl, 0x12, lv);
        break;
    case 100:
        func_002513E0((u8)pl, 0x13, lv);
        break;
    case 200:
        func_002513E0((u8)pl, 0x14, lv);
        break;
    case 500:
        func_002513E0((u8)pl, 0x15, lv);
        break;
    case 2000:
        func_002513E0((u8)pl, 0x16, lv);
        break;
    }
    if (D_004E2DC0[0] == 2) {
        int v = amt * rate / 100;
        u64 s = (u64)v + D_004E2FC8[0];
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E2FC8[0] = s;
    } else {
        int v = amt * rate / 100;
        u64 s = D_004E0BF8[0] + (u64)(u32)v;
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E0BF8[0] = s;
    }
}
//== best
int func_0019D730(int pl, int amt)
{
    int rate = 100;
    int lv;
    int ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    int b;
    T19DBool ok;
    if (D_004E2F70[0] & 0x10) {
        return D_004E0BF8[0];
    }
    b = ((GameChara *)&D_004DEAB0)[ch].fC5[0x25];
    lv = 6;
    if (b == 0) {
        ok = 0;
    } else {
        ok = (b & 0x80) == 0;
    }
    if (ok) {
        b &= ~0x80;
        rate = rate + 10.0f * (f32)(u32)((u8)b * D_0037A347[0]);
        switch ((u8)b) {
        case 1:
            lv = 1;
            break;
        case 2:
            lv = 3;
            break;
        case 3:
            lv = 4;
            break;
        case 4:
            lv = 5;
            break;
        }
    }
    switch (amt) {
    case 5:
        func_002513E0((u8)pl, 0x10, lv);
        break;
    case 25:
        func_002513E0((u8)pl, 0x11, lv);
        break;
    case 50:
        func_002513E0((u8)pl, 0x12, lv);
        break;
    case 100:
        func_002513E0((u8)pl, 0x13, lv);
        break;
    case 200:
        func_002513E0((u8)pl, 0x14, lv);
        break;
    case 500:
        func_002513E0((u8)pl, 0x15, lv);
        break;
    case 2000:
        func_002513E0((u8)pl, 0x16, lv);
        break;
    }
    if (D_004E2DC0[0] == 2) {
        int v = amt * rate / 100;
        u64 s = (u64)v + D_004E2FC8[0];
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E2FC8[0] = s;
    } else {
        int v = amt * rate / 100;
        u64 s = D_004E0BF8[0] + (u64)(u32)v;
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E0BF8[0] = s;
    }
}
