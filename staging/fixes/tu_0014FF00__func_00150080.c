/* Sends the camera block to VU1: the .data chain by a DMA ref tag, the depth scale (0x00), the camera's vector and matrix (0x02).
 * func_00150080 - MATCH (batch 334 Part M, study; was 91.5%). Replaces nonmatching/tu_0014FF00/func_00150080.c.
 * One edit outside the function, before this file goes in: D_0047C0D0 (only this function uses it) becomes const:
 *   sed -i 's|^extern QVec D_0047C0D0; |extern const QVec D_0047C0D0; |' src/tu_0014FF00.c
 * What made it match: in the original the vector is a function-local static (a real `static QVec v;` matches too, but
 * .bss cannot come from C yet), so its store is not tied to the packet stores and sinks below them; an extern
 * declared const, written through a cast, is scheduled the same way. */
//@ func_00150080 0x150080
//== fix
void func_00150080(T14FCam *cam) {
    T14F_PKTDMA(0x30000004, (u32)D_00362D80);
    T14F_PKT32(0x13000000);
    T14F_PKT32(0);
    /* const: the static's store is scheduled free of the packet stores */
    ((QVec *)&D_0047C0D0)->w = 65525.0f * cam->f210;
    T14F_PKTDMA(0x10000001, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C010000);
    vu0CopyVector(T14F_PKT, (QVec *)&D_0047C0D0);
    T14F_PKT += 4;
    T14F_PKTDMA(0x10000005, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C050002);
    vu0CopyVector(T14F_PKT, &cam->v1C0);
    T14F_PKT += 4;
    vu0CopyMatrix(T14F_PKT, &cam->m100);
    T14F_PKT += 16;
}
