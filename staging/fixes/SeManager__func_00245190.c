/* What it is: reads the stage's sound-effect list (position, id per entry), registers each entry as a
 * sound object from 0x8F on, sets its kind and puts the loaded bank into its id; 0 when the objects run out.
 *
 * func_00245190 (0x245190, 0x250, SeManager) - MATCH (145/145), study 334 Part J. Was 77.2%.
 *  - the object number is the member of a one-member struct local: MWCC keeps it in a register and
 *    reads it back sign-extended (dsll32; dsra32) before every use, and the frame keeps its 16 bytes;
 *  - its increment is the last statement of the body, not in the for's third part;
 *  - i and n declared before the three stepping pointers; q a const pointer.
 * One edit outside the function, FIRST (the callee's real first parameter is u32, src/tu_002E9440.c; without it 99.3%):
 *   sed -i 's/func_002EA130(long, SeEnt16/func_002EA130(u32, SeEnt16/' src/SeManager.c
 */
//@ func_00245190 0x245190
//== fix
int func_00245190(void) {
    SeQueue *const q = &D_0059AAB8;
    struct { u32 no; } obj;
    u32 i;
    u32 n;
    SeEnt16 *e;
    int *ids;
    u8 *fl;
    int id;
    int bank;

    e = q->p3C;
    ids = q->p40;
    fl = q->p44;
    obj.no = 0x8F;
    n = func_0031DEE0();
    for (i = 0; i < n; i++, e++, ids++, fl++) {
        if (obj.no >= 0xF3) {
            return 0;
        }
        func_0031DEF0(i, e, ids);
        func_002EA130(obj.no, e, *ids);
        switch (*ids) {
        case 0x404:
        case 0x405:
        case 0x407:
            *fl = 1;
            break;
        case 0x40A:
        case 0x40B:
        case 0x40C:
            *fl = 2;
            break;
        case 0x400:
        case 0x401:
        case 0x408:
        case 0x409:
        case 0x40D:
        case 0x40F:
            *fl = 3;
            break;
        case 0x60B:
            *fl = 4;
            break;
        default:
            *fl = 0;
            break;
        }
        id = *ids;
        bank = id >> 8;
        switch (bank) {
        case 4:
            bank = q->f2C;
            break;
        case 5:
            bank = q->f30;
            break;
        case 6:
            bank = q->f34;
            break;
        case 7:
            bank = q->f38;
            break;
        }
        *ids = (bank << 8) + (id & 0xFF);
        obj.no++;
    }
    return 1;
}
