/* func_00183F40 (sc_ctrl, 0x810): sets up the players' units for a battle: the stats of each unit (and of its partner i + 2 when the player has an own item) from its base record, the partner's kind byte, the l2E12 mark into the record; then has their models and motions loaded.
 *
 * MATCH, batch 334 (was 70.2%): the record is read through its own view of the table
 * (((ScUb **)D_004C7850)[0][k]), so the second read of the table pointer is a load of its own;
 * the partner's kind byte is a u8 inline; k is declared before v in the mark loop.
 * Static (only func_00185000 calls it): the unit's prototype becomes static.
 * sc_lt16u = sc_lt16, which the unit defines further down (func_001871C0): use one of the two
 * by moving that inline up, if wanted. */
void func_0019C590(int i);      /* tu_0019BA20 */
extern s16 D_004E2FD0[];
/* a base record (UBaseRec) seen with the stat fields */
typedef struct {
    u8 pad00[8];
    u8 f08;                     /* 0x08 the l2E12 mark */
    u8 f09;                     /* 0x09 kind */
    u8 pad0A[2];
    s16 fC;                     /* 0x0C -> Unit88 f4C..f52 */
    u8 pad0E[2];
    s16 f10;                    /* 0x10 -> f54 */
    s16 f12;                    /* 0x12 -> f56 */
    u8 pad14[0x28 - 0x14];
    u32 f28;                    /* 0x28 bit 31 = f08 may be written */
} ScUb;
/* a Unit88 seen with its stats */
typedef struct {
    u8 pad00[0x4C];
    s16 f4C, f4E, f50, f52, f54, f56;
    u8 pad58[0x7D - 0x58];
    u8 f7D;
    u8 pad7E[2];
    u32 flags;                  /* 0x80 */
    u8 pad84[4];
} ScU88;
/* record k; read as ScUb *, not as UBaseRec *: the load is not shared with the other type's */
#define SC_UB(k) (&((ScUb **)D_004C7850)[0][(u32)(k)])
#define SC_LIM10000(v) ((v) > 10000 ? 10000 : (v))
static inline s16 sc_lt16u(s16 a, s16 b) {
    return a < b ? a : b;
}
static inline void sc_stats(ScU88 *u, ScUb *r) {
    s16 c = r->fC;
    u->f4C = MAX(SC_LIM1000(c), 0);
    u->f4E = MAX(sc_lt16u(u->f4C, c), 0);
    u->f50 = MAX(SC_LIM10000(c), 0);
    u->f52 = MAX(sc_lt16u(u->f50, c), 0);
    u->f54 = MAX(SC_LIM1000(r->f10), 1);
    u->f56 = MAX(SC_LIM1000(r->f12), 1);
}
static inline u8 sc_f7D(ScUb *r) {
    switch (r->f09) {
    case 0x7D:
        return 2;
    case 0x7E:
        return 3;
    default:
        return 4;
    }
}
//@ func_00183F40 0x183f40
//== fix
static void func_00183F40(void) {
    int f[2];                   /* player i has an own item */
    int show;
    int nb;
    int i;
    int two;
    int n;
    int fl = D_004E2F70[0];
    two = fl & 2;
    n = two ? 2 : 1;
    if (fl & 4) {
        show = D_004E2FA8[0] % 5 == 0;
    } else if (fl & 8) {
        show = 0;
    } else {
        show = 1;
    }
    nb = !(fl & 0xC);
    for (i = 0; i < n; i++) {
        ScUb *r;
        ScU88 *u;
        if (D_004E2F70[0] & 8) {
            f[i] = 0;
        } else if (D_004E2F70[0] & 4) {
            f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
            if (f[i] && D_004E2FA8[0] % 5 > 0 && D_004E2FD0[0] == 0) {
                f[i] = 0;
            }
        } else {
            f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
        }
        r = SC_UB(i + 0x24E);
        u = (ScU88 *)&D_004E5BE0.unit[(u32)i];
        sc_stats(u, r);
        if (f[i]) {
            ScUb *r2 = SC_UB(i + 0x250);
            ScU88 *u2 = (ScU88 *)&D_004E5BE0.unit[(u32)(i + 2)];
            func_0019C590(i);
            sc_stats(u2, r2);
            u2->f7D = sc_f7D(r2);
        }
        if (nb) {
            int k;
            u8 v = 0x10;
            for (k = 0; k < 3; k++) {
                int t;
                if (i == 1) {
                    t = (D_004DEAB0.l2E12[k] & 0x40) != 0;
                } else {
                    t = (D_004DEAB0.l2E12[k] & 0x80) != 0;
                }
                if (t) {
                    v = ((u8 *)&D_004DEAB0)[0x2E12 + k] & ~0xC0;
                    break;
                }
            }
            if (v < 0x10) {
                r->f28 |= 0x80000000;
                if (r->f28 & 0x80000000) {
                    r->f08 = v;
                }
                r->f28 &= 0x7FFFFFFF;
                u->flags |= 0x80000;
            }
        }
    }
    if (show) {
        func_002A8790();
        for (i = 0; i < n; i++) {
            func_002A8A20(D_004C7850[0][(u32)(i + 0x24E)].f09);
            if (f[i]) {
                UBaseRec *q = &D_004C7850[0][(u32)(i + 0x250)];
                func_002A8900(q->f06);
                func_002A8980(q->f07, 0);
                func_002A8A20(q->f09);
            }
        }
        func_002A8B20(two);
    }
    for (i = 0; i < n; i++) {
        func_001C1C00(&D_004E5BE0.unit[(u32)i], &D_004E5BE0.e[(u32)i]);
        if (f[i]) {
            func_001C19E0(&D_004E5BE0.unit[(u32)(i + 2)], &D_004E5BE0.e[(u32)(i + 2)]);
        }
    }
}
