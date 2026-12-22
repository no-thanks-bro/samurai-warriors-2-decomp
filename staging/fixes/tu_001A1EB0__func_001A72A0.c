/* func_001A72A0 (tu_001A1EB0, 0x2D0) - batch 326 Part A: MATCH (was 98.3%).
 * What it is: Puts the first save copy (0x2E48) back into the game state when its first word fits, the inverse of func_001A6FD0.
 *
 * EDIT OUTSIDE THE FUNCTION, once for func_001A6FD0 / func_001A72A0 / func_001A7580 (the byte array of
 * the game state and of the save copy are arrays of a 1-byte struct; nothing else uses the two members):
 *   above T1ABuf add `typedef struct { u8 v; } T1AByte;`, then T1ABuf `u8 a[0x801]` -> `T1AByte a[0x801]`
 *   and T1AGs `u8 f25AA[0x801]` -> `T1AByte f25AA[0x801]` (sed command: docs/notes/batch326.md, Part A)
 * It has to be the members' own type: a cast of the pointer or the array makes the destination
 * a second loop pointer (76-92%). The game state side goes through the inline t1a_byte. */
extern u32 D_004E18F8[];
void func_001A7570(void);
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
/* byte i of the game state's block at 0x25AA */
static inline T1AByte *t1a_byte(int i) {
    return &GS->f25AA[i];
}

//@ func_001A72A0 0x1A72A0
//== fix
void func_001A72A0(void) {
    T1ABuf *b;
    T1ABd *d;
    int i;
    if (D_004E18F8[0] == GS->f0000) {
        b = &GS->bd.buf;
        D_004E0BF8[0] = b->money;
        D_004E0BFC[0] = b->f4;
        for (i = 0; i < 0x801; i++) {
            *t1a_byte(i) = b->a[i];
        }
        for (i = 0; i < 0x11; i++) {
            D_004DEAB0.pad2648[0x2DBE - 0x2648 + i] = b->b[i];
        }
        for (i = 0; i < 10; i++) {
            D_004DEAB0.pad2648[0x2DCF - 0x2648 + i] = b->c[i];
        }
        D_004E1889[0] = b->d[0];
        D_004E188A[0] = b->d[1];
        D_004E188B[0] = b->d[2];
        D_004E188C[0] = b->d[3];
        D_004E188D[0] = b->d[4];
        d = &GS->bd;
        for (i = 0; i < 2; i++) {
            if (d->ch[i] < 0x1A) {
                GS->chr[d->ch[i]] = GS->bd.chr[i];
            }
            if (d->of[i] < 0x36) {
                GS->off[d->of[i]] = GS->bd.off[i];
            }
        }
        func_001A7570();
    }
}
