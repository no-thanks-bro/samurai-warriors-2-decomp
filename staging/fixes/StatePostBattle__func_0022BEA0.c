/* Builds the list of a player's new pick-ups (at most 41) after the battle.
   func_0022BEA0 (0x22BEA0, 0x540), MATCH (batch 324, Part I; was parked at 46.7%). Every kind whose value grew since the
   snapshot D_004E235C, then the battle's own eight pick-ups, merged in by kind order. The second parameter is
   never read (the caller func_0022DAF0 passes &W.b[p]).
   Edits outside the function: none (two types, one enum, one macro, two inlines in the head). No pragma.
   The two inlines are needed as they are: the shift loop's source folds into W, its destination keeps a base of its own. */
/* 0x20-byte rows of the .rodata table D_00378680 at +0x1550 (by character) */
typedef struct {
    u8 f0[3];
    u8 f3;          /* 0x3 */
    u8 pad4[0x1C];
} SpoTR2;           /* 0x20 */
typedef struct {
    u8 pad0[0x1550];
    SpoTR2 r[1];    /* 0x1550 */
} SpoTbl2;

/* a pick-up's f5: 0 when the kind was not there before the battle */
typedef enum { SPO_F0, SPO_F1 } SpoF5;
#define SPO_F5(dst, x) { SpoF5 f_ = (x) == 0 ? SPO_F0 : SPO_F1; (dst) = f_; }

static inline SpoGet *spo_get(int p, int i)
{
    return &W.b[p].e[i];
}

static inline SpoGet *spo_get_l(int p, int i)
{
    SpoGet *l = W.b[p].e;
    return &l[i];
}

//@ func_0022BEA0 0x22bea0
//== fix
void func_0022BEA0(int p, SpoB *unused)
{
    int ch = SPOGS->pl[p].chara;
    SpoB *b = &W.b[p];
    u8 *o = (u8 *)&D_004E235C.c[p].st;
    int i;
    int j;
    int id;
    int m;
    SpoGet *q;
    SpoGet *e;
    u8 c;

    e = b->e;
    for (i = 0; i < 41; i++) {
        b->e[i].id = 0xFF;
        b->e[i].f5 = 2;
        b->e[i].v = 4;
        b->n = 0;
    }
    b->n = 0;
    c = SPOGS->chara[ch].fC5[0x28] & ~0x80;
    if (o[0xC1 + 0x28] < c) {
        e->id = ((SpoTbl2 *)D_00378680)->r[SPOGS->pl[p].chara].f3 + 0x28;
        e->f5 = 0;
        e++;
        b->n++;
    }
    for (i = 0; i < 40; i++) {
        c = SPOGS->chara[ch].fC5[i] & ~0x80;
        if (o[0xC1 + i] < c) {
            e->id = i;
            e->v = c;
            SPO_F5(e->f5, o[0xC1 + e->id]);
            e++;
            b->n++;
        }
    }
    if (W.c[p].f98 != 0) {
        for (i = 0; i < 8; i++) {
            SpoGet g = SPOGS->f4480[i];
            if (g.f5 == p && SPOGS->f4480[i].f5 != 2) {
                q = W.b[p].e;
                for (j = 0;; j++) {
                    id = q->id;
                    if (!(id < g.id || (id >= 0x28 && id < 0x35))) {
                        break;
                    }
                    q++;
                }
                if (id == g.id) {
                    q->v = q->v > g.v ? q->v : g.v;
                } else {
                    for (m = b->n; m > j; m--) {
                        *spo_get_l(p, m) = *spo_get(p, m - 1);
                    }
                    q = spo_get_l(p, m);
                    q->id = g.id;
                    q->v = g.v;
                    SPO_F5(q->f5, o[0xC1 + g.id]);
                    e++;
                    b->n++;
                }
            }
        }
    }
}
