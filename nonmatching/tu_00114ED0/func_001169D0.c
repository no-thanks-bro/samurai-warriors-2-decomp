/* func_001169D0 - NON-MATCHING (batch 272): best 25.2% (orig 143 / compiled 41 insns)
 * against staging/tu_00114ED0.c (a --variants file: the version below replaces the
 * function's placeholder there). The movie player's draw-environment callback: the FRAME
 * registers of the two draw environments (D_00471C30.draw0 / draw1) into a .data GS packet
 * (D_0035DFB0 / D_0035E000, inside the packet at D_0035DF60), FlushCache, sceGsSyncV, the
 * GIF channel's sync and send (15 qwords), then the giftag of buffer 0 or 1 by the movie
 * configuration's word at 0x35D750 (D_0035D6F8.f58).
 * Diff class: copy form. The original copies the frame register field by field (FBP, the
 * padding p0, FBW, p1, PSM, p2, FBMSK - every field, in that order) with ONE `ld` of the
 * source and ONE `ld` of the destination, inserts each field in registers (64-bit masks, the
 * last one built with pcpyld) and stores with one `sd`. Everything after the two copies
 * (calls, the giftag select) is already the original's.
 * Tried (3 runs + the full pragma sweep on the struct-copy form, none better): a u64
 * bitfield struct assignment (25.2%, this version: one ld / sd per copy, no field inserts);
 * explicit field copies through pointers (25.0%: MWCC narrows each field to lhu / lbu / sb);
 * the same through stack locals (14.8%).
 * Also tried (1 run): the field inserts on u64 locals (`u64 d = *(u64 *)&D_0035DFB0; u64 s =
 * ...; ((T114Frame64 *)&d)->FBP = ((T114Frame64 *)&s)->FBP; ...`, guide "Inserting a field
 * into a u64") - 22.9%, the locals stay in memory.
 * Lead: an inline helper taking the frame by value, or Sony's own copy macro of the
 * draw environment (sceGsSetDefDrawEnv's callers) - the whole-register field moves look
 * like code that never had the value in memory.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00114ED0.c --variants staging/nonmatching/tu_00114ED0/func_001169D0.c --short
 */
//@ func_001169D0 0x1169D0
//== best
void func_001169D0(void)
{
    D_0035DFB0 = *(T114Frame64 *)&D_00471C30.draw0.frame1;
    D_0035E000 = *(T114Frame64 *)&D_00471C30.draw1.frame1;
    FlushCache(0);
    func_00126800(0);
    func_0011B990(D_0039C3E0, 1, 0);
    func_0011B758(D_0039C3E0, D_0035DF60, 0xF);
    sceGsSyncPath(0, 0);
    func_00126420(D_0035D6F8.f58 ? (void *)D_00471C30.giftag1 : (void *)D_00471C30.giftag0);
    sceGsSyncPath(0, 0);
}
