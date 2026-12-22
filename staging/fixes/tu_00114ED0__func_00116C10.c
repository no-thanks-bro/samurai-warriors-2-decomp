/* What it is: the movie player's buffer swap: shows buffer k one line lower and one line shorter
 * (DISPFB1's DBY + 1, DISPLAY1's DH - 1).
 * func_00116C10 (tu_00114ED0, 0xE0): MATCH (was 46.4%), batch 332 Part E. What made it match: the
 * two registers copied by a two-pass word loop (an inline; a struct assignment uses lwc1 / swc1),
 * each from an address made of the first element's member plus k records (so that the member's
 * offset stays in the lui / addiu pair), and each updated right after its copy.
 * No edit outside the function.
 */
/* an 8-byte display register of context k, copied as words */
static inline void T114CopyReg(u32 *d, u32 *s)
{
    int i;

    for (i = 0; i < 2; i++) {
        d[i] = s[i];
    }
}

//@ func_00116C10 0x116C10
//== fix
void func_00116C10(int k)
{
    T114DispFb fb;
    T114Display dp;

    *(volatile int *)0x10000800 = 0;
    func_001267A0(&D_00471C30, k);
    T114CopyReg((u32 *)&fb, (u32 *)((T114DispEnv *)&D_00471C30.disp[0].dispfb + k));
    fb.DBY = fb.DBY + 1;
    T114CopyReg((u32 *)&dp, (u32 *)((T114DispEnv *)&D_00471C30.disp[0].display + k));
    dp.DH = dp.DH - 1;
    *(volatile u64 *)0x12000070 = *(u64 *)&fb;
    *(volatile u64 *)0x12000080 = *(u64 *)&dp;
}
