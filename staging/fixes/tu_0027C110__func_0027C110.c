/* func_0027C110: moves the board game's square cursor of the current player by his pad and keeps
   the camera target on it.

   Fix file of study 306 Part C: MATCH (677 / 677) in src/tu_0027C110.c.
   Outside the function: the unit's row needs the .data range 0x36C9B0-0x36C9F0 (the template of
   the local table tbl). It stays global (func_0027FCE0, func_00285670 and tu_00329680 call it).
   Its head adds the types T27Ps and T27E, two labels and the prototypes of func_00299650 (asm),
   func_00288190 (parked) and func_0029A280.

   a0 != 0 also draws the arrows. For a human player whose input func_00299650 does not take:
   trig 0x10 puts the cursor on his own square and D_005BE129 on the turn slot; rep 8 / 4 step
   D_005BE129 to the next / previous slot (the second indexes the players with the slot itself,
   not ord[slot], as the original does) and show that player's square. Then the eight neighbours
   of the cursor square, the arrows, and a direction (rep & 0xF000 with the held buttons, by the
   table tbl) moves the cursor to a neighbour.

   What matched it (from 66.8%): no local for the player index (T27_CUR at each pad inline, all
   with an enum parameter); the camera move as one inline with its own vector (t27_look); the
   cell inlines with the big table's step as a second assignment of the pointer; the square read
   inside the arrows' condition; f17 / f18 through int getters in the two compares. */

/* the camera work block of PartsSugo6.c (PsSub at D_005C1310 = PsWork + 0x80): its f260 is
   D_005C1570, the square the camera follows */
typedef struct {
    u8 pad[0x260];
    int f260;           /* 0x260 = D_005C1570 */
} T27Ps;
extern T27Ps D_005C1310;
extern u8 D_005BE129[];             /* the turn slot the cursor shows */
extern u8 D_005C127E[];             /* = D_005C127A.turn as its own label */
int func_00299650(void);                                    /* PartsSugo6, asm */
void func_00288190(int sq, int *out, int prev, int more);   /* tu_0027C110 (parked) */
void func_0029A280(QVec *pos, int *d);                      /* PartsSugo6.c */
typedef enum { T27_E0 } T27E;

//@ func_0027C110 0x27c110
//== fix
/* the pad values of player j (trig / auto-repeat / held) with an enum index: from T27_CUR each
   call computes the player record again */
static inline int t27_trige(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}
static inline int t27_repe(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(T27_GAME->pl[j].f04);
}
static inline u16 t27_padbtn(int k) {
    if (padn_ok(k)) {
        return D_0043FA00[k].btn;
    }
    return 0;
}
static inline int t27_btne(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return t27_padbtn(T27_GAME->pl[j].f04);
}
/* t27_cells / t27_cellsu with the step to the big board's table (80 cells) added to the pointer:
   one value less in the caller's colouring; x is read with the int square, z with the u32 one */
static inline T27Cell *t27_cellp(int s, int sq) {
    T27Cell *c;
    if (s == 1) {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
    } else {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
        c += 80;
    }
    return c;
}
static inline T27Cell *t27_cellpu(int s, u32 sq) {
    T27Cell *c;
    if (s == 1) {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
    } else {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
        c += 80;
    }
    return c;
}
/* the square of player j and the one before it */
static inline int t27_f17(int j) {
    return T27_GAME->pl[j].f17;
}
static inline int t27_f18(int j) {
    return T27_GAME->pl[j].f18;
}
/* the position of board square sq */
static inline void t27_cellpos(QVec *v, int sq) {
    v->x = 330.0f * t27_cellp(D_005C127A.size, sq)->x;
    v->y = 0.0f;
    v->z = 330.0f * t27_cellpu(D_005C127A.size, sq)->z;
    v->w = 1.0f;
}
/* move the camera target to square sq */
static inline void t27_look(int sq) {
    QVec v;
    v.x = 330.0f * t27_cellp(D_005C127A.size, sq)->x;
    v.y = 0.0f;
    v.z = 330.0f * t27_cellpu(D_005C127A.size, sq)->z;
    v.w = 1.0f;
    vu0CopyVector(&D_005C1550, &v);
}
void func_0027C110(int a0) {
    int trig = t27_trige(T27_CUR);
    int rep = t27_repe(T27_CUR);
    int btn = t27_btne(T27_CUR);
    int list[8];
    int out[8];
    QVec q;
    T27Ps *ps = &D_005C1310;
    int tbl[8][2] = {
        {0x1000, 0x1000}, {0x2000, 0x1000}, {0x2000, 0x2000}, {0x2000, 0x4000},
        {0x4000, 0x4000}, {0x8000, 0x4000}, {0x8000, 0x8000}, {0x8000, 0x1000},
    };
    int sq;
    int i;
    if (SG_GAME->pl[(int)T27_CUR].f24.b1 && !func_00299650()) {
        if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = D_005C127A.turn;
            sq = T27_GAME->pl[T27_CUR].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            t27_look(T27_GAME->pl[D_005C127A.ord[D_005C127E[0]]].f17);
        } else if (rep & 8) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = (D_005BE129[0] + 1) % 4;
            sq = T27_GAME->pl[D_005C127A.ord[D_005BE129[0]]].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            t27_look(ps->f260);
        } else if (rep & 4) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = (D_005BE129[0] + 3) % 4;
            sq = T27_GAME->pl[D_005BE129[0]].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            t27_look(ps->f260);
        }
        func_00288190(ps->f260, list, 0x50, 1);
        for (i = 0; i < 8; i++) {
            if (list[i] == t27_f18(T27_CUR)) {
                out[i] = 0x50;
            } else {
                out[i] = list[i];
            }
        }
        if (a0 != 0 && (sq = ps->f260) == t27_f17(T27_CUR)) {
            t27_cellpos(&q, sq);
            func_0029A280(&q, out);
        } else {
            func_002E8770();
        }
        if (rep & 0xF000) {
            for (i = 0; i < 8; i++) {
                if ((rep & tbl[i][0]) && (btn & tbl[i][1]) && list[i] != 0x50) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    sq = list[i];
                    if (sq < 0x50) {
                        D_005C1570[0] = sq;
                    }
                    break;
                }
            }
        }
        t27_look(ps->f260);
    }
}
