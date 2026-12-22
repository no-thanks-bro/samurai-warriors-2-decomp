/* What it is: event mode 1, the entry walks to the best of the nearest items on the field.
 * func_0033B6D0 (0x33B6D0, 0x3E0): MATCH 248/248 (batch 334 Part L; was 57.3%).
 * Edits outside the function: none (the view T33B5SqTbl and its macro stand above the tag, both are part of this file).
 * What made it match: the start table through a view with the 0x780 in the struct (it stays in the load's
 * displacement); one f32 for the distance of both loops; the best item's variable preset to 5 (the number
 * of slots, the original copies it for the priority 5); the slot read through an integer address
 * (`addiu 0x70; lw 0`); the goal's reach added to the distance before the item's address is taken; the
 * two coordinates read before both stores; a counter of its own for the insertion loop. */

/* the square tables D_0038C9F0 seen from 0x780: 3-byte rows (tu_001BF8E0.c's T1BFSq) */
typedef struct {
    u8 pad[0x780];
    u8 r[1][3];
} T33B5SqTbl;
#define T33B5_SQ ((T33B5SqTbl *)D_0038C9F0)

/* walk to the point x / z */
static inline void t33b5_go(T33B5E *e, f32 x, f32 z) {
    T33B5U *u = e->f10;
    u->f38.x = x;
    u->f38.z = z;
    u->f84 |= 0x10;
}

//@ func_0033B6D0 0x33b6d0
//== fix
void func_0033B6D0(T33B5E *e) {
    u32 idx[5];
    QVec v;
    f32 dist[5];
    int j;
    u32 k;
    T33B5Item *it;
    int prio;
    u32 n;
    u32 best;
    QVec *pos;
    u32 i;
    int m;
    T33B5Bool side;
    u32 level;
    u32 id;
    f32 d;

    if (e->f78 > 0) {
        return;
    }
    if (e->fBC & 0x200000) {
        e->fBC &= ~0x200000;
        func_0020EC00(e);
        return;
    }
    if (e->fB8 & 4) {
        side = T33B5_FALSE;
    } else {
        side = T33B5_TRUE;
    }
    level = T33B5_SQ->r[T33B5_GS->pl[side].f00][0];
    pos = &e->f14->f40;
    /* the 5 nearest items, sorted by distance */
    for (m = 0; m < 5; m++) {
        idx[m] = 16;
        dist[m] = 125000.0f;
    }
    it = D_005A2450;
    for (k = 0; k < 16; k++, it++) {
        if (it->used) {
            d = vu0DistanceXZ(pos, &it->f150);
            for (j = 4; j >= 0; j--) {
                if (!(d < dist[j])) {
                    break;
                }
                if (j < 4) {
                    dist[j + 1] = dist[j];
                    idx[j + 1] = idx[j];
                }
                idx[j] = k;
                dist[j] = d;
            }
        }
    }
    /* the highest kind of the first 5 - level; the preset 5 and the reused d give the original's registers */
    best = 5;
    n = best - level;
    prio = 0;
    for (i = 0; i < n; i++) {
        id = *(u32 *)(u32)&idx[i]; /* the integer address keeps `addiu; lw 0` */
        if (id < 16) {
            switch (D_005A2450[id].f19D) {
            case 13:
                if (prio < 5) {
                    d = dist[i];
                    best = id;
                    prio = 5;
                }
                break;
            case 14:
                if (prio < 25) {
                    d = dist[i];
                    best = id;
                    prio = 25;
                }
                break;
            case 15:
                if (prio < 50) {
                    d = dist[i];
                    best = id;
                    prio = 50;
                }
                break;
            case 16:
                best = id;
                d = dist[i];
                prio = 100;
                i = n;
                break;
            }
        }
    }
    if (prio > 0) {
        QVec *q;
        d += 300.0f;
        q = &D_005A2450[best].f150;
        vu0SubVector(&v, q, pos);
        vu0Normalize(&v, &v);
        vu0ScaleVector(&v, &v, d);
        vu0AddVector(&v, pos, &v);
        t33b5_go(e, v.x, v.z);
        func_0020EE40(e);
        func_00210220(e);
    } else {
        t33b5_state(e, 0);
    }
}
