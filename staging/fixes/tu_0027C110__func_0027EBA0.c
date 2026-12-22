/* func_0027EBA0: the "go back" box of the board game - waits for the player's move, asks yes / no,
   and takes back the last square of the walked path or ends the move on it.

   Fix file of study 306 Part B: MATCH (759 / 759) in src/tu_0027C110.c.
   Outside the function: nothing (no data, no linkage change; it stays global, func_00285E50 calls
   it and the unit's prototype list has it). Its head adds the types T27Walk, T27WGame and T27E,
   the macro T27_WG and the prototype of func_0027DF30 (asm).

   Called with T27_CUR; 1 = done. Step D_005BE12C: 0 - func_0027DF30(j) until it returns nonzero;
   1 - the box of player j's pad (0x8000 / 0x2000 move the cursor bit b4 of D_005C1815; 0x40 on
   "yes" or 0x10 takes the last square off the path: the cursor D_005C1570, the camera target
   D_005C1550 and die 0 go there; 0x40 on "no" goes to step 2); 2 - waits D_005BE128 frames, then
   the path's last square becomes the player's square and func_002890D0 takes its side piece;
   10 - hides both dice.

   What matched it (from 93.5%): the path is read and written through the two inlines t27_pg /
   t27_ps with D_005BE12A[0] as the argument (no local for the index) and the ++ after the store;
   the board size in step 2 is read as a byte offset of the game block (it stays below the two
   stores into the block) before the square; the player's block is t27_gb(j) at each use, not a
   local. `rep` is never used, but the original has the read. */

/* a player record seen from 0x2E48 with the squares it walked (SgPl.pad16, 0x2E66 + 0x30 * j):
   twelve squares, 0x50 = empty */
typedef struct {
    u8 pad[0x1E];
    u8 path[12];        /* 0x1E */
    u8 pad2A[6];
} T27Walk;
typedef struct {
    u8 pad[0x2E48];
    T27Walk pl[4];      /* 0x2E48 */
} T27WGame;
#define T27_WG ((T27WGame *)D_005BE140)
typedef enum { T27_E0 } T27E;
int func_0027DF30(int j);                   /* tu_0027C110, asm */

//@ func_0027EBA0 0x27eba0
//== fix
/* the pad trig of player j with an int index (t27_trig has a u8 one) */
static inline int t27_trigi(int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}
/* the game block offset by player j: his record is pl[0] of it */
static inline u8 *t27_gb(int j) {
    return D_005BE140 + (u32)j * 0x30;
}
/* the auto-repeat buttons of player j read through t27_gb */
static inline int t27_repg(T27Game *g, int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(g->pl[0].f04);
}
/* square i of player j's path, 0xA0 past its end; the clear of one (step 2's loops) */
static inline int t27_pathd(int j, u32 i) {
    if (i < 12) {
        return T27_WG->pl[j].path[i];
    }
    return 0xA0;
}
static inline void t27_pathclr(T27E j, u32 i) {
    T27_WG->pl[j].path[i] = 0x50;
}
/* the same through the record as a pointer (step 1): read and write of square n */
static inline T27Walk *t27_walke(T27E j) {
    return &T27_WG->pl[j];
}
static inline int t27_pg(int j, int n) {
    return (u32)n < 12 ? t27_walke(j)->path[n] : 0xA0;
}
static inline void t27_ps(int j, int n, int v) {
    t27_walke(j)->path[n] = v;
}
int func_0027EBA0(int j) {
    QVec b1;
    QVec b2;
    QVec c;
    QVec a1;
    QVec a2;
    int i;
    int k;
    int trig = t27_trigi(j);
    int rep = t27_repg((T27Game *)t27_gb(j), j);
    switch (D_005BE12C[0]) {
    case 0:
        if (func_0027DF30(j)) {
            func_002E8770();
            D_005BE12C[0]++;
        }
        break;
    case 1:
        if (trig & 0x40) {
            D_005C1815[0].b3 = 0;
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                {
                    T27ObjA *o;
                    k = t27_pg(j, D_005BE12A[0]);
                    if (k < 0x50) {
                        D_005C1570[0] = k;
                    }
                    t27_ps(j, D_005BE12A[0], 0x50);
                    D_005BE12A[0]++;
                    k = D_005C1570[0];
                    a1.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                    a1.y = 0.0f;
                    a1.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                    a1.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &a1);
                    b1.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                    b1.y = 0.0f;
                    b1.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                    b1.w = 1.0f;
                    b1.x += 100.0f;
                    b1.y -= 100.0f;
                    o = D_005C5C30.a[0];
                    vu0CopyVector(&o->pos, &b1);
                    o->f180.x = 0.0f;
                    o->f180.y = 0.0f;
                    o->f180.z = 0.0f;
                    o->f180.w = 0.0f;
                    o->f1D0 = 0;
                    D_005BE12C[0] = 0;
                }
            } else {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 6;
                D_005BE12C[0]++;
            }
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1815[0].b3 = 0;
            {
                T27ObjA *o;
                k = t27_pg(j, D_005BE12A[0]);
                if (k < 0x50) {
                    D_005C1570[0] = k;
                }
                t27_ps(j, D_005BE12A[0], 0x50);
                D_005BE12A[0]++;
                k = D_005C1570[0];
                a2.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                a2.y = 0.0f;
                a2.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                a2.w = 1.0f;
                vu0CopyVector(&D_005C1550, &a2);
                b2.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                b2.y = 0.0f;
                b2.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                b2.w = 1.0f;
                b2.x += 100.0f;
                b2.y -= 100.0f;
                o = D_005C5C30.a[0];
                vu0CopyVector(&o->pos, &b2);
                o->f180.x = 0.0f;
                o->f180.y = 0.0f;
                o->f180.z = 0.0f;
                o->f180.w = 0.0f;
                o->f1D0 = 0;
                D_005BE12C[0] = 0;
            }
        } else if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                for (i = 11; i >= 0; i--) {
                    if (t27_pathd(j, i) != 0x50) {
                        break;
                    }
                }
                if (i < 0 && D_005C1570[0] == T27_GAME->pl[j].f17) {
                    D_005BE12C[0] = 10;
                }
            }
        } else {
            for (i = 11; i >= 0; i--) {
                k = t27_pathd(j, i);
                if (k != 0x50) {
                    t27_pathclr(j, i);
                    break;
                }
            }
            if (k == 0x50) {
                k = D_005C1570[0];
            }
            func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            ((T27Game *)t27_gb(j))->pl[0].f18 = ((T27Game *)t27_gb(j))->pl[0].f17;
            ((T27Game *)t27_gb(j))->pl[0].f17 = k;
            {
                int z = *(u8 *)(D_005BE140 + 0x313F);   /* D_005C127A.size */
                int m = ((T27Game *)t27_gb(j))->pl[0].f17;
                c.x = 330.0f * t27_cells(z, m)->x;
                c.y = 0.0f;
                c.z = 330.0f * t27_cellsu(z, m)->z;
            }
            c.w = 1.0f;
            vu0CopyVector(&D_005C1550, &c);
            D_005BE128[0] = 6;
            if (func_002890D0(k, j, 1)) {
                if (SG_GAME->pl[(T27E)j].f24.b4 && SG_GAME->pl[(T27E)j].f24.b5 && SG_GAME->pl[(T27E)j].f24.b6) {
                    if (k != (D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[(T27E)j].f15].big
                                                   : (int)T27_HT->h[T27_GAME->pl[(T27E)j].f15].small)) {
                        func_002879C0(3, 1, j);
                    }
                }
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}
