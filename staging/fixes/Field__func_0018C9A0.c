/* What it is: loads the stage's Field object: all five in game mode 2 (one per f432C id), else the current one.
 * func_0018C9A0 (Field, 0x1A0): MATCH (batch 330 Part E; was 85.4%).
 * The pointer just stored to D_0039C4E8 is read back through a cast into a local (that is the original's
 * `dsll32; dsra32` of the stored register), and the record of D_004C7844 is taken through a pointer local.
 * No edit outside the function needed. */
//@ func_0018C9A0 0x18c9a0
//== fix
extern int D_00377320[];            /* .rodata file index per stage texture set (Info64.f2) */
extern int D_00377390[];            /* .rodata file index per f432C id, read as [id - 0x20] */

void func_0018C9A0(void)
{
    u32 i;
    StageHdr *h = D_004CA8D0;
    D_0039C4E8 = h;
    if (D_004E2DC0[0] == 2) {
        for (i = 0; i < 5; h++, i++) {
            func_0018C930(h, D_00377390[D_004DEAB0.f432C[i] - 0x20]);
            func_0018E5C0(h, D_004DEAB0.f432C[i]);
        }
    } else {
        StageHdr *cur;
        Info64 *r;
        int k = stg_cur();
        if (D_004E2DC0[0] == 2) {
            k = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            k = 0x55;
        }
        cur = *(StageHdr **)&D_0039C4E8;    /* the cast keeps the read-back's sign extension */
        r = &D_004C7844[0][k];
        func_0018C930(cur, D_00377320[r->f2]);
        func_0018E5C0(cur, stg_dd());
    }
    func_0018EC20();
}
