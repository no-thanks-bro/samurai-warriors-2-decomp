/* Plays the sound of the record q, if it has one, at the position of the object p.
   func_001B4B70 (Bullet, 0x1B4B70, 0x54) -- MATCH, batch 322 Part C (was parked at 85.7%).
   NEEDS ONE EDIT OF THE UNIT FIRST (the member f1A of BulletOwner, in its padding) - in
   src/Bullet.c, from the repo root:
     sed -i 's|^    u8 pad18\[0xE\];$|    u8 pad18[2];\n    u8 f1A;             /* 0x1A sound id (0, 0xFF = none) *\/\n    u8 pad1B[0xB];|' src/Bullet.c
   Then: tools/dk.sh python3 tools/check_fixes.py staging/fixes/Bullet__func_001B4B70.c
   The parked file called func_0015E9D0 with one argument; it takes two (src/tu_00151020.c), and
   the second is the byte tested just before: that is why it is loaded into a1. */
int func_0015E9D0(int *out, int id);                /* tu_00151020.c */

//@ func_001B4B70 0x1b4b70
//== fix
void func_001B4B70(Bullet *p, BulletOwner *q) {
    int id;
    if (q != NULL && q->f1A != 0 && q->f1A != 0xFF) {
        func_0015E9D0(&id, q->f1A);
        func_002EACD0(id, 0, &p->f30);
    }
}
