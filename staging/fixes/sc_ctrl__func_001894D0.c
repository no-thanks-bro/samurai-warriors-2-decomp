/* func_001894D0 (sc_ctrl, 0xC0): sets or clears a flag in the stage cells of the rectangle p[3], p[4] .. p[5], p[6]: bit 0x8000 for kind 0, bit `kind` of the cell's byte p[1] for kinds 1..3.
 *
 * MATCH, batch 334 (was 95.7%): func_00190B60 has a fifth parameter, `on` (its definition in
 * tu_00190780.c), so the flag lives in $t0 and case 0 copies it to $a3. Its `bits` is an int
 * here (a u8 adds an andi).
 * Static (only func_0018A5A0 calls it): the unit's prototype below becomes static. */
void func_001909B0(u8 *a, u8 *b, u32 mask, int on);             /* tu_00190780.c */
void func_00190B60(u8 *a, u8 *b, u8 k, int bits, int on);       /* tu_00190780.c */
//@ func_001894D0 0x1894d0
//== fix
static void func_001894D0(u16 *p) {
    u8 a[2];
    u8 b[2];
    int on;
    int k;
    a[0] = p[3];
    a[1] = p[4];
    b[0] = p[5];
    b[1] = p[6];
    on = p[2] == 1;
    k = p[0];
    switch (k) {
    case 0:
        func_001909B0(a, b, 0x8000, on);
        break;
    case 1:
    case 2:
    case 3: {
        u8 c = p[1];
        if (k < 0 || k >= 8) {
            k = 8;
        }
        func_00190B60(a, b, c, 1 << k, on);
        break;
    }
    }
}
