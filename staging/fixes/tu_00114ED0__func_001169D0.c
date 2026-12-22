/* What it is: the movie player's draw step: the frame registers of the two draw environments go
 * into the GS packet, the packet is sent, then the buffer's draw environment is set.
 * func_001169D0 (tu_00114ED0, 0x240): MATCH (was 25.2%), batch 332 Part E. What made it match: the
 * two frame registers are plain struct assignments; MWCC copies a struct of u64 bitfields field by
 * field in registers when the destination is an element of a declared array at a constant index
 * (`pk[5].frame = x.frame1;`, no cast on either side).
 *
 * Edits outside the function, before the fix file goes in (the frame's fields become u64 as in
 * libgraph, T114Frame64 goes, the packet gets its type; no other function changes):
 *   sed -i -e '/^} T114PMode;/,/^} T114Frame;/s/^    u32 /    u64 /' \
 *          -e '/^\/\* the frame register of a GS packet in .data/,/^} T114Frame64;$/d' \
 *          -e '/^extern T114Frame64 D_0035/d' \
 *          -e 's/^extern u64 D_0035DF60\[\];.*$/typedef struct {\n    T114Frame frame;\n    u64 addr;\n} T114FrameAd; \/* 0x10 *\/\nextern T114FrameAd D_0035DF60[];  \/* a GS packet: the draw frames at [5] and [10] *\//' src/tu_00114ED0.c
 */
//@ func_001169D0 0x1169D0
//== fix
void func_001169D0(void)
{
    D_0035DF60[5].frame = D_00471C30.draw0.frame1;
    D_0035DF60[10].frame = D_00471C30.draw1.frame1;
    FlushCache(0);
    func_00126800(0);
    func_0011B990(D_0039C3E0, 1, 0);
    func_0011B758(D_0039C3E0, D_0035DF60, 0xF);
    sceGsSyncPath(0, 0);
    func_00126420(D_0035D6F8.f58 ? (void *)D_00471C30.giftag1 : (void *)D_00471C30.giftag0);
    sceGsSyncPath(0, 0);
}
