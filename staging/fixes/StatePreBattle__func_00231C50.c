/* func_00231C50 (0x231C50, 0x410) -- MATCH against src/StatePreBattle.c (batch 334 Part F; was 96.5%).
   What it is: sorts the item list of player p's character by eleven keys per item, key k first (func_00231BD0 compares), and keeps the index of the selected item.
   What made it match: the selected index stored through a byte view of the character (`((u8 *)gc)[0xC4]`,
   not the member: its address is then loaded in the loop's preheader), and the loop that adds the
   key values through a block-local record pointer.
   Outside the function: the prototype becomes static (its only caller, func_00232060, is in the unit). */
/* the record count of player p, read through the unit's first .bss object */
#define SPB_N(p) (((SpbBss *)D_00598480)->pl[p].n)
//@ func_00231C50 0x231c50
//== fix
static void func_00231C50(int p, int k)
{
    SpbRec rec[8];
    SpbRec t;
    int order[11];
    SpbChara *gc = &SPGS->chara[SPGS->pl[p].chara];
    u8 sel = gc->fC4;
    int i;
    int j;
    int n;

    order[0] = k;
    for (i = 0, j = 1; i < 11 && j < 11; i++) {
        if (i != k) {
            order[j++] = i;
        }
    }
    for (i = 0; i < SPB_N(p); i++) {
        rec[i].idx = i;
        rec[i].it = gc->f2C[i];
        for (j = 0; j < 11; j++) {
            if (j == 3) {
                rec[i].s[j] = (D_00378680 + rec[i].it.id)[0x1B18];
            } else {
                rec[i].s[j] = 0;
            }
        }
        rec[i].s[0] = (u8)(rec[i].it.id % 4);
        for (j = 0; j < 8; j++) {
            SpbRec *r = &rec[i];
            r->s[r->it.k[j] + 1] += r->it.v[j];
        }
    }
    for (i = 1; i < SPB_N(p); i++) {
        t = rec[i];
        for (j = i - 1; j >= 0 && func_00231BD0(&rec[j], &t, order, 0); j--) {
            rec[j + 1] = rec[j];
        }
        rec[j + 1] = t;
    }
    n = SPB_N(p);
    for (i = 0; i < n; i++) {
        if (sel == rec[i].idx) {
            ((u8 *)gc)[0xC4] = i;       /* gc->fC4 */
        }
        gc->f2C[i] = rec[i].it;
    }
}
