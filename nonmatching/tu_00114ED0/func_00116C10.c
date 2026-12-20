/* func_00116C10 - NON-MATCHING (batch 272): best 46.4% (37 bad, orig 56 / compiled 51 insns)
 * against staging/tu_00114ED0.c (a --variants file: the version below replaces the
 * function's placeholder there). The movie player's swap callback: GS CSR, the double
 * buffer swap (func_001267A0), then DISPFB / DISPLAY of context k with DBY + 1 and DH - 1
 * written to 0x12000070 / 0x12000080.
 * Diff class: copy form. The original copies dispfb and display of D_00471C30.disp[k] into
 * stack locals with integer `lw / sw` pairs, each from its own folded address
 * (`%lo(D_00471C40)` / `%lo(D_00471C48)` + k * 0x28), and reuses the loaded words for the
 * field updates. A C struct assignment folds the addresses the same way but copies through
 * `lwc1 / swc1` and re-reads the words (34.5%); u32 word copies give lw but one shared base
 * with offsets 0x10..0x1C (46.4%, this version).
 * Tried (5 runs + the full pragma sweep on this form, none better): struct assignment,
 * through a sceGsDispEnv pointer (37.5%), a volatile source (37.5%), word copies with the
 * pointers taken before / between the copies.
 * Lead: the libgraph types with a u64 member (or a union with the u64 register word) may
 * make MWCC copy through integer registers; the harness also reports "inconsistent:
 * D_00471C30" for the folded member addresses, so separate label externs may be needed.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00114ED0.c --variants staging/nonmatching/tu_00114ED0/func_00116C10.c --short
 */
//@ func_00116C10 0x116C10
//== best
void func_00116C10(int k)
{
    T114DispFb fb;
    T114Display dp;
    u32 *s;
    u32 *t;

    *(volatile int *)0x10000800 = 0;
    func_001267A0(&D_00471C30, k);
    s = (u32 *)&D_00471C30.disp[k].dispfb;
    ((u32 *)&fb)[0] = s[0];
    ((u32 *)&fb)[1] = s[1];
    t = (u32 *)&D_00471C30.disp[k].display;
    ((u32 *)&dp)[0] = t[0];
    ((u32 *)&dp)[1] = t[1];
    fb.DBY = fb.DBY + 1;
    dp.DH = dp.DH - 1;
    *(volatile u64 *)0x12000070 = *(u64 *)&fb;
    *(volatile u64 *)0x12000080 = *(u64 *)&dp;
}
