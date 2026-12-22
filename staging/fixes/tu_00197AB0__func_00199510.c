/* What it is: condition 0x9: player a[0]'s word 4 minus script value a[1], compared (op a[3]) with
 * a[2].
 * func_00199510 (tu_00197AB0, 0x90): MATCH (was 55.6%), batch 332 Part F. What made it match: the
 * player's index read into a local before the call, the difference written in the call's argument,
 * the word as `*(int *)&...pl[k].f04` (a cast of the record's address gives 75.0%), and #pragma
 * opt_propagation off around the function (without it the local changes nothing).
 */
#pragma opt_propagation off
//@ func_00199510 0x199510
//== fix
static u8 func_00199510(u16 *a) {
    u8 r = 0;
    int k = a[0];
    if (func_00198010(a[3], *(int *)&T197_GS->pl[k].f04 - T197_BLK->f1BA8[a[1]], a[2])) {
        r = (u8)(a[0] == 0 ? 1 : 2);
    }
    return r;
}
#pragma opt_propagation on
