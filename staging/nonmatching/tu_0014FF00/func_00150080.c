/* func_00150080 - NON-MATCHING (batch 256): best 91.5% (11 bad of 82) against
 * staging/tu_0014FF00.c as it is now. The camera block: the DMA ref tag to the .data chain
 * D_00362D80, the depth scale D_0047C0D0.w = 65525 * cam->f210 sent to VU1 0x00, the camera
 * vector (+0x1C0) and matrix (+0x100) sent to VU1 0x02.
 * Diff class: instruction scheduling only - the original sinks the mul.s below the second
 * DMA tag's first store and the swc1 of D_0047C0D0.w below all three of its stores (the two
 * write-pointer updates included); ours keeps the store above the tag (the store as written
 * here), or, with the load at this place and the store after the tag's PKT32(0) (82.9%),
 * gets that half exact but schedules the first tag's registers differently.
 * Tried (12 runs): the store at each of the 7 places between the statements, with and without
 * a float local (one load / one product), the local block-scoped, an inline DMA-tag helper,
 * D_0047C0D0 as f32[4] (extern / static aligned), static QVec, `cam->f210 * 65525.0f`, and
 * the full pragma sweep (--set all): best stays 91.5%.
 * Untried: the packet written through one local u32 * for the whole function; the chain's
 * address as a u128 * / struct array.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0014FF00.c --variants staging/nonmatching/tu_0014FF00/func_00150080.c --short
 */
//@ func_00150080 0x150080
//== best
void func_00150080(T14FCam *cam) {
    T14F_PKTDMA(0x30000004, (u32)D_00362D80);
    T14F_PKT32(0x13000000);
    T14F_PKT32(0);
    D_0047C0D0.w = 65525.0f * cam->f210;
    T14F_PKTDMA(0x10000001, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C010000);
    vu0CopyVector(T14F_PKT, &D_0047C0D0);
    T14F_PKT += 4;
    T14F_PKTDMA(0x10000005, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C050002);
    vu0CopyVector(T14F_PKT, &cam->v1C0);
    T14F_PKT += 4;
    vu0CopyMatrix(T14F_PKT, &cam->m100);
    T14F_PKT += 16;
}
