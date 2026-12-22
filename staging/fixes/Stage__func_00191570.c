/* What it is: writes one side's cell rectangle (x0, z0, x1, z1) into the scratchpad and returns its address.
 *
 * func_00191570 (0x191570, 0x50, Stage) - MATCH (17/17), study 330 Part H. Was 70.6%.
 *  - the returned row is indexed with an unsigned index, the four stores with the int one: the address of the return is
 *    then a sum of its own (`lui at; ori at; addu`). An enum index does the same; the plain int index shares the stores'
 *    address (29.4%), and `i * 4 + 0x70000B90` as an int sum gives 70.6%.
 * No edit outside the function, no data range, stays global (its only caller is func_00195D40 of the unit).
 */
//@ func_00191570 0x191570
//== fix
u8 *func_00191570(int i, int x0, int z0, int x1, int z1) {
    ((u8 (*)[4])0x70000B90)[i][0] = x0;
    ((u8 (*)[4])0x70000B90)[i][1] = z0;
    ((u8 (*)[4])0x70000B90)[i][2] = x1;
    ((u8 (*)[4])0x70000B90)[i][3] = z1;
    return ((u8 (*)[4])0x70000B90)[(u32)i];
}
