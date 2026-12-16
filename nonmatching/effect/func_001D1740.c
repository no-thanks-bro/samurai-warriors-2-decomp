/* func_001D1740 (0x1D1740, 0x330, effect) -- PARKED, batch 219: best 96.6% (8 bad, 204 of 202 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants nonmatching/effect/func_001D1740.c --short
   (the helpers FX_TAGS / fx_view_init, D_0057E7D0 and func_001D1F60's prototype are in this
   file's shared head; effect.c has none of them yet).
   The pool init: the free counts D_0039C560 .. and start indices D_0039C55C .., every record of
   the six pools cleared (func_00118BC0) with its index, the DMA tag words of the header pools
   (FxHdr.f50[k].tag, as func_001D1F60) and the two FxSub view blocks of the node pools
   (fx_view_init), then func_001D1F60 for both D_0057E7D0 records.
   Diff class: one loop's induction variable. Everything up to the last loop matches (the
   first draft, 95.5%, 10 bad - the same with `u32 i` and `k`, declared either way).
   The last loop: the original computes `&D_0057E7D0[i]` in every iteration (`sll 3; addu;
   sll 5; addu`, no pointer IV); ours strength-reduces it to `addiu s1, s1, 0x120` with a u32 /
   int / u16 / u8 counter, `D_0057E7D0 + i`, a byte-pointer or integer-address form, an inline
   wrapper (one call or the whole loop), `<= 1`, `!= 2`, do / while forms (all 94.1-96.1%).
   Kept here: a block-local `u64 j` counter - not reduced, but with its 64-bit conversions
   (`dsll32; dsra32; daddiu`), 96.6%. Next idea: the loop in a function of its own is not it
   (the original has the call inline); look for another unit's loop that keeps an index
   multiply across a call (MWCC's SR skips some), or a pragma (opt_strength_reduction off). */
extern Fx5765A0 D_0057E7D0[2];  /* .bss (func_001D1F60 inits both) */
void func_001D1F60(Fx5765A0 *p, u32 idx);
/* the two DMA tag words of a pool record's header (FxHdr.f50[k].tag), as func_001D1F60 */
#define FX_TAGS(p)                                         \
    do {                                                   \
        ((FxHdr *)(p))->f50[0].tag[0] = 0;                 \
        ((FxHdr *)(p))->f50[0].tag[1] = 0;                 \
        ((FxHdr *)(p))->f50[0].tag[2] = 0x11000000;        \
        ((FxHdr *)(p))->f50[0].tag[3] = 0x6C040013;        \
        ((FxHdr *)(p))->f50[1].tag[0] = 0;                 \
        ((FxHdr *)(p))->f50[1].tag[1] = 0;                 \
        ((FxHdr *)(p))->f50[1].tag[2] = 0x11000000;        \
        ((FxHdr *)(p))->f50[1].tag[3] = 0x6C040013;        \
    } while (0)
/* one FxSub view block of a new node: DMA tag words, a GIF tag (A+D, 4 regs) and the 1.0f
   words of its four 0x30 blocks from 0x70 */
static inline void fx_view_init(u8 *v) {
    *(u32 *)(v + 0x0) = 0;
    *(u32 *)(v + 0x4) = 0;
    *(u32 *)(v + 0x8) = 0x11000000;
    *(u64 *)(v + 0x60) = 0x303E400000008004;
    *(u64 *)(v + 0x68) = 0x412;
    *(f32 *)(v + 0x9C) = 1.0f;
    *(f32 *)(v + 0x78) = 1.0f;
    *(int *)(v + 0x7C) = 0;
    *(f32 *)(v + 0xCC) = 1.0f;
    *(f32 *)(v + 0xA8) = 1.0f;
    *(int *)(v + 0xAC) = 0;
    *(f32 *)(v + 0xFC) = 1.0f;
    *(f32 *)(v + 0xD8) = 1.0f;
    *(int *)(v + 0xDC) = 0;
    *(f32 *)(v + 0x12C) = 1.0f;
    *(f32 *)(v + 0x108) = 1.0f;
    *(int *)(v + 0x10C) = 0;
}
//@ func_001D1740 0x1d1740
//== best
void func_001D1740(void) {
    u32 i;
    u32 k;
    D_0039C560 = 0x40;
    D_0039C55C = 0;
    D_0039C534 = 0x30;
    D_0039C558 = 0;
    D_0039C554 = 0x20;
    D_0039C550 = 0;
    D_0039C54C = 0x60;
    D_0039C548 = 0;
    D_0039C544 = 0xFF;
    D_0039C540 = 0;
    D_0039C53C = 0x80;
    D_0039C538 = 0;
    for (i = 0; i < 0x40; i++) {
        Fx579BA0 *p = &D_00579BA0[i];
        func_00118BC0(p, sizeof(Fx579BA0));
        p->idx = i;
        FX_TAGS(p);
    }
    for (i = 0; i < 0x30; i++) {
        Fx5765A0 *p = &D_005765A0[i];
        func_00118BC0(p, sizeof(Fx5765A0));
        p->idx = i;
        FX_TAGS(p);
    }
    for (i = 0; i < 0x20; i++) {
        Fx5743A0 *p = &D_005743A0[i];
        func_00118BC0(p, sizeof(Fx5743A0));
        p->idx = i;
        FX_TAGS(p);
    }
    for (i = 0; i < 0x60; i++) {
        Fx55F3A0 *p = &D_0055F3A0[i];
        func_00118BC0(p, sizeof(Fx55F3A0));
        p->idx = i;
        for (k = 0; k < 2; k++) {
            fx_view_init(((FxNodeA *)p)->sub.view[k].b);
        }
    }
    for (i = 0; i < 0xFF; i++) {
        Fx526730 *p = &D_00526730[i];
        func_00118BC0(p, sizeof(Fx526730));
        p->idx = i;
        for (k = 0; k < 2; k++) {
            fx_view_init(((FxNodeB *)p)->sub.view[k].b);
        }
    }
    for (i = 0; i < 0x80; i++) {
        Fx524F30 *p = &D_00524F30[i];
        func_00118BC0(p, sizeof(Fx524F30));
        p->idx = i;
    }
    {
        u64 j;
        for (j = 0; j < 2; j++) {
            func_001D1F60(&D_0057E7D0[j], 0x30);
        }
    }
}
