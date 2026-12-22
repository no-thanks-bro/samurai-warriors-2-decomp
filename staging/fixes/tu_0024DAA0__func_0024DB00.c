/* func_0024DB00 - MATCH (batch 330 Part I; was 83.0% with opt_propagation off).
 * What it is: gives a player a random buff by the item's level: draws the kind, sets the flag bit and the longest time, shows the item name.
 * No pragma: the time in a `const int` local that is computed before the flag is written (it stops the forward substitution);
 * in the case of all three buffs the value first, then the flag word's address from the array, then the player's pointer.
 * Edits outside the function: none (the macro goes in with it). No data range.
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0024DAA0__func_0024DB00.c
 */
/* a buff's time in frames, D_0036C370 is in seconds */
#define T24DB_FRAMES(LV, K) (60.0f * D_0036C370[LV][K] / 60.0f)
/* one buff: its flag bit in WORD, its time TM = max(TM, V); V is computed before the flag is written */
#define T24DB_BUFF(WORD, TM, FLAG, V) \
    { \
        const int v = V; \
        u32 *tm; \
        WORD |= FLAG; \
        tm = &(TM); \
        if (*tm < v) { \
            *tm = v; \
        } \
    }

//@ func_0024DB00 0x24DB00
//== fix
void func_0024DB00(Chara *c, T24DBItem *t) {
    int side;
    int r;
    int k;
    int lv;
    side = c->f14E;
    r = t24db_rand() % 100;
    if (t->f2C & 0x20) {
        if (r < 50) {
            k = 0;
        } else if (r < 80) {
            k = 1;
        } else if (r < 95) {
            k = 2;
        } else {
            k = 3;
        }
        lv = 2;
    } else if (t->f2C & 0x10) {
        if (r < 20) {
            k = 0;
        } else if (r < 70) {
            k = 1;
        } else {
            k = 2;
        }
        lv = 1;
    } else {
        if (r < 15) {
            k = 0;
        } else if (r < 50) {
            k = 1;
        } else {
            k = 2;
        }
        lv = 0;
    }
    switch (k) {
    case 0:
        T24DB_BUFF(T24DB_GS->pl[side].f1C, T24DB_GS->pl[side].f24, 2, T24DB_FRAMES(lv, 0))
        func_002513E0(c->f14E, 9, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
        }
        break;
    case 1:
        T24DB_BUFF(T24DB_GS->pl[side].f1C, T24DB_GS->pl[side].f28, 4, T24DB_FRAMES(lv, 1))
        func_002513E0(c->f14E, 0xB, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 1);
        }
        break;
    case 2:
        T24DB_BUFF(T24DB_GS->pl[side].f1C, T24DB_GS->pl[side].f30, 0x10, T24DB_FRAMES(lv, 2))
        func_002513E0(c->f14E, 0xF, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 2);
        }
        break;
    case 3: {
        const int v = T24DB_FRAMES(lv, 0);
        u32 *flags = &T24DB_GS->pl[side].f1C;
        T24DBPl *p = &T24DB_GS->pl[side];
        u32 *tm;

        *flags |= 2;
        tm = &p->f24;
        if (*tm < v) {
            *tm = v;
        }
        func_002513E0(c->f14E, 9, 6);
        T24DB_BUFF(*flags, p->f28, 4, T24DB_FRAMES(lv, 1))
        func_002513E0(c->f14E, 0xB, 6);
        T24DB_BUFF(*flags, p->f30, 0x10, T24DB_FRAMES(lv, 2))
        func_002513E0(c->f14E, 0xF, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
            func_00352BB0(c->f14E, 1);
            func_00352BB0(c->f14E, 2);
        }
        break;
    }
    }
}
