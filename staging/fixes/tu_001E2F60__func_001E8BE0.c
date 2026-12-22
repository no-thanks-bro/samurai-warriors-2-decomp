/* What it is: sets up the event's side models: counts the linked ones, makes a model for every bit of the event's model mask, then gives each linked one four free model slots and makes the same model there.
 * func_001E8BE0 (0x1E8BE0, 0x5E0, tu_001E2F60) - MATCH 376/376, batch 324 Part G (was 93.9%). Stays global (tu_001DEA00.c calls it).
 *
 * After func_001E4730's fix file (address order), or with func_001E4730 still in asm: both ways the same code. No edit outside the function.
 * What matched it: func_001E4730's third parameter is u16 (the last loop's s-registers); the slot cursor w set before the model
 * count is stored; the mask bit set inside the first test of the second loop. The event record is read directly (E2_EVD), as batch 184 found. */
/* the side's event record read as a direct member (E2_EV: a cast view) */
#define E2_EVD (&D_00582340[D_0039C5C0])
u16 func_001E4150(u16 id);
void func_001E4730(u16 k, u16 id, u16 a);
int func_001DE9D0(int n);                           /* tu_001DE8B0.c */
static inline u32 e2_bit1(u16 k) {
    return 1 << k;
}
static inline u16 e2_f4(u16 k) {
    return E2_EV->fF4[k];
}
static inline u16 e2_f134(u16 k) {
    return E2_EV->f134[k];
}
//@ func_001E8BE0 0x1E8BE0
//== fix
void func_001E8BE0(E2Scr *s) {
    int n = 0;
    u16 *lk[2] = {0};
    int cnt;
    u16 k;
    u16 **w;
    u32 bit;
    u16 u;
    u16 v;
    int j;
    int c;
    if (!(s->f00 & 1)) {
        return;
    }
    cnt = func_001DE9D0(E2_EV->fF0);
    for (k = 0; k < cnt; k++) {
        if (e2_lnk(k)) {
            n++;
        }
    }
    if (n >= 3) {
        return;
    }
    w = lk;
    E2_SET->n = cnt + n * 4;
    func_001E3EE0();
    for (k = 0; k < E2_SET->n; k++) {
        if ((bit = 1 << k) & E2_EVD->fF0) {
            if (bit & E2_EVD->f68) {
                *w++ = E2_SET->f30[k];
            }
            u = func_001E4310(func_001E42A0(E2_EVD->fF4[k]));
            v = func_001E4150(E2_EVD->f134[k]);
            func_001E4730(k, u, v);
            if (bit & E2_EVD->f6C) {
                E2O10 *o = &E2_SET->f08[k];
                func_00147F60(o);
                func_00147F80(E2_EVD->f70[k], o);
                E2_SET->f14[k] = 0;
                E2_SET->f24[k] |= 0x20;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        if (lk[j] == NULL) {
            break;
        }
        c = 0;
        for (k = 0; k < E2_SET->n; k++) {
            u32 m = e2_bit1(k);
            if (!(m & E2_EVD->fF0)) {
                lk[j][c] = k;
                c++;
                E2_EVD->fF0 |= m;
                if (c >= 4) {
                    break;
                }
            }
        }
    }
    for (k = 0; k < E2_SET->n; k++) {
        if (e2_lnk(k)) {
            u = func_001E4310(func_001E42A0(e2_f4(k)));
            v = func_001E4150(e2_f134(k));
            for (j = 0; j < 4; j++) {
                func_001E4730(E2_SET->f30[k][j], u, v);
            }
        }
    }
    D_0039C5C8[0] = 0x20;
    D_0039C5C8[3] = 0x50;
    D_0039C5C8[1] = 0x20;
    D_0039C5C8[2] = 0x20;
    func_001E8B70();
}
