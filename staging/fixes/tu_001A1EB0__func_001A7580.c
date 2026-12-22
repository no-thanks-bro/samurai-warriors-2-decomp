/* func_001A7580 (tu_001A1EB0, 0x400) - batch 326 Part A: MATCH (was 98.4%).
 * What it is: Saves the board block into the second save copy of the game state (0x38AC), as func_001A6FD0 does into the first.
 *
 * EDIT OUTSIDE THE FUNCTION, once for func_001A6FD0 / func_001A72A0 / func_001A7580 (the byte array of
 * the game state and of the save copy are arrays of a 1-byte struct; nothing else uses the two members):
 *   above T1ABuf add `typedef struct { u8 v; } T1AByte;`, then T1ABuf `u8 a[0x801]` -> `T1AByte a[0x801]`
 *   and T1AGs `u8 f25AA[0x801]` -> `T1AByte f25AA[0x801]` (sed command: docs/notes/batch326.md, Part A)
 * It has to be the members' own type: a cast of the pointer or the array makes the destination
 * a second loop pointer (76-92%). The game state side goes through the inline t1a_byte. */
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
/* byte i of the game state's block at 0x25AA */
static inline T1AByte *t1a_byte(int i) {
    return &GS->f25AA[i];
}

//@ func_001A7580 0x1A7580
//== fix
void func_001A7580(void) {
    T1ASnap *s = &GS->sn2;
    int i;
    s->bd.buf.money = D_004E0BF8[0];
    s->bd.buf.f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        s->bd.buf.a[i] = *t1a_byte(i);
    }
    for (i = 0; i < 0x11; i++) {
        s->bd.buf.b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        s->bd.buf.c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    s->bd.buf.d[0] = D_004E1889[0];
    s->bd.buf.d[1] = D_004E188A[0];
    s->bd.buf.d[2] = D_004E188B[0];
    s->bd.buf.d[3] = D_004E188C[0];
    s->bd.buf.d[4] = D_004E188D[0];
    for (i = 0; i < 2; i++) {
        s->bd.ch[i] = GS->pl[i].chara;
        if (s->bd.ch[i] < 0x1A) {
            s->bd.chr[i] = GS->chr[s->bd.ch[i]];
            {
                int j;
                for (j = 0; j < 8; j++) {
                    s->bd.chr[i].st.v[j] = GS->chr[s->bd.ch[i]].st.v[j];
                }
            }
        }
        s->bd.of[i] = GS->mine[i].f0;
        if (s->bd.of[i] < 0x36) {
            s->bd.off[i] = GS->off[s->bd.of[i]];
        }
    }
    s->f0 = GS->f0000;
}
