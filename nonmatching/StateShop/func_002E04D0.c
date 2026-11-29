/* func_002E04D0 (0x2E04D0, 0x700) -- PARKED, batch 75: best 86.8% (74 bad, comp 454 vs orig 446).
   State 9 (the record list of player D.f780, the only caller of func_002DFF40): u == 1 / s == 4
   rolls a new value into record D.rec[f780][f7B4] (func_002DFF40), copies it back into the
   character's item list, clears f18, pays the price (money clamp), rebuilds the list
   (func_002DFD20 / 0x2DFEB0) and starts sound 0x16; otherwise pad 0x10 back (func_002E03D0),
   0x40 the price / "full" / ok messages (D_00389130 / 44 / 40), rep 0x1000 / 0x4000 the cursor
   over D.pl[p].n (0xFF into f7AE). The pads are read through types.h pad_trig / pad_rep and
   pad1_trig / pad1_rep inside the p == 0 / 1 arms (not padn_*), no shop_busy test.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002E04D0.c --short
   Right: everything outside the s == 4 block (after the declaration order k, trig, rep, u, s:
   102 -> 76 bad; 120 orders tried).
   Left: the s == 4 block's copy back. The original computes BOTH addresses with the member
   offset added last (`addiu a1, a1, 0x464` / `addiu a0, v0, 0x2C`, as for an address `&x[i]`)
   and does NOT reload f780 / f7B4 for `f18 = 0` after the byte copy loop, i.e. the copy's
   destination is a direct member of a struct-typed D_004DEAB0, not a cast view (SGS-> is
   treated as a store through a pointer and kills D's members: ours reloads them, +8 insns).
   With a harness stand-in `extern ShopGsX D_004DEAB0x` (chara[].r[] + pl[] at 0x4340) and
   pointer arguments (`shop_cp(&X.chara[X.pl[f780].chara].r[f7B4], &D.rec[f780][f7B4].rec)`)
   the length is exact (446) but the copy's registers differ (105 bad); every other form
   (struct assignment, locals for chara / f780 / f7B4, src or dst pointer locals, inline
   shop_put) stays at 74-85 bad. Next step: give types.h GameChara the 8 item records at 0x2C
   (a 0x13-byte record type = ShopRec19 = ScenePreBattle PbItem = StatePreBattle SpbItem; an
   anonymous union with the existing `u8 f2C`) and retry with `D_004DEAB0.chara[...].r[...]`.
   12 runs. */
extern char *const D_00389140;
extern char *const D_00389144;
static inline void shop_cp(ShopRec19 *d, ShopRec19 *s) {
    *d = *s;
}
static inline void shop_cp2(ShopRec19 *s, ShopRec19 *d) {
    *d = *s;
}
static inline void shop_put(int p, int k) {
    SGS->chara[GS->pl[p].chara].r[k] = D.rec[p][k].rec;
}
static inline void shop_put2(int p, int k) {
    ShopRec19 *src = &D.rec[p][k].rec;
    SGS->chara[GS->pl[p].chara].r[k] = *src;
}
//@ func_002E04D0 0x2E04D0
//== best
void func_002E04D0(int p)
{
    int k;
    int trig;
    int rep;
    int u = 5;
    int s;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        k = 4;
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            func_002DFF40(&D.rec[D.f780][D.f7B4].rec, D.rec[D.f780][D.f7B4].f17, GS->pl[D.f780].chara);
            shop_cp(&SGS->chara[GS->pl[D.f780].chara].r[D.f7B4], &D.rec[D.f780][D.f7B4].rec);
            D.rec[D.f780][D.f7B4].f18 = 0;
            D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)(u32)D.rec[D.f780][D.f7B4].price) - (u32)D.rec[D.f780][D.f7B4].price;
            func_002DFD20(D.f780);
            func_002DFEB0(D.f780);
            D.f7AE = D.rec[D.f780][D.f7B4].f17;
            func_002ED2E0(0x16);
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
        func_002E03D0(D.f780, D.f7B4);
    } else if (trig & 0x40) {
        if (D.cnt[p] <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D_004E0BF8[0] < D.rec[D.f780][D.f7B4].price) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389130);
            func_001B5390(0, buf, 1);
            func_001B6640(0);
            func_001B6660(0, k);
        } else if (D.rec[D.f780][D.f7B4].f17 >= D.rec[D.f780][D.f7B4].rec.n) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389144);
            func_001B5390(0, buf, 1);
            func_001B6660(0, k);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389140);
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        }
    } else {
        if (D.pl[p].n > 1) {
            if (rep & 0x1000) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_002E03D0(D.f780, D.f7B4);
                D.f7B4 = (D.f7B4 + D.pl[p].n - 1) % D.pl[p].n;
                D.f7AE = 0xFF;
            } else if (rep & 0x4000) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_002E03D0(D.f780, D.f7B4);
                D.f7B4 = (D.f7B4 + 1) % D.pl[p].n;
                D.f7AE = 0xFF;
            }
        }
    }
}
