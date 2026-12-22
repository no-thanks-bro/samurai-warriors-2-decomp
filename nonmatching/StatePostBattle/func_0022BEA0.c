/* func_0022BEA0 (0x22BEA0, 0x540) -- PARKED, best 206 bad, comp 349 vs orig 333 (46.7%; batch 97,
   `//== best`); batch 83's version `//== b83`: 223 bad, comp 339 (43.4%). Builds the 41-entry pick-up list W.b[p]: init loop
   (n = 0 stored in every pass - the original's), kind 0x28 from the chara table, kinds 0..39 whose
   GameChara.fC5 byte grew during the battle (the snapshot D_004E235C), then the battle's own
   pick-ups SPOGS->f4480[8] (owner p) merged in by kind order (keep-max for an existing kind, else a
   sorted insertion with 8-byte record shifts). Only caller func_0022DAF0 (C since batch 311),
   which passes &W.b[p] in a1 as well: two parameters, the second never read by the original.
   (Batch 311: every b-> as W.b[p]. 21.2%, b as the parameter 19.6%.)
   Re-run (against the unit):
     tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants nonmatching/StatePostBattle/func_0022BEA0.c --short
   Template with all tried parts: scratch_b83/t_bea0.c (not kept; the parts are listed here).
   Exact so far: the start order (`ch`, `b`, `o` declared and initialised in that order: the
   original computes pl[p] first, then W.b[p], then the snapshot), the init loop (MWCC's 8x
   unroll), the kind-0x28 block, the 0..39 loop except f5, the k-loop head (the 8-byte record
   copy through FPRs, `g.f5 == p && SPOGS->f4480[k].f5 != 2`), the search loop shape (`for (j = 0;;
   j++) { id = X[j].id; if (!(...)) break; }` = the original's top test + `b` back; a plain `for`
   with the condition is rotated), `q->v = q->v > g.v ? q->v : g.v` (stores in both arms).
   Left, two classes (11 runs, ~150 versions):
   1. SOLVED in batch 97 (2 runs, guide §6 "StgAmbient 0x21FE00" rule): an enum-typed value,
      `SpoF5 f_ = (x) == 0 ? SPO_F0 : SPO_F1; dst = f_;` (or an inline `return x == 0 ? SPO_F0 :
      SPO_F1;`), gives the original's `bnez x, L1; nop; b J; daddu a1, zero, zero; L1: daddu a1,
      a2` at both places (only the base register differs - class 2's colouring); `(x) ? F1 : F0`,
      `!(x) ? F0 : F1` and `(x) != 0 ? ...` keep branches but with the arms the other way round
      (`beqz`); if / else into the enum: +4 instructions. The keep-max is unaffected. What is
      left is class 2 (the length difference 349 / 333 is the shift loop).
      Before (batch 83): f5 = 0 / 1 with BRANCHES (`bnez x, L1; nop; b J; daddu a1, zero, zero; L1: daddu a1, a2(=1);
      J: sb a1, 5(s0)`, twice): `x ? 1 : 0`, if / else into a temp (both senses), `x == 0 ? 0 : 1`,
      an inline returning 1 / 0, a switch - all if-converted to `sltu` (the switch adds code).
      `#pragma opt_rebuildconditionals off` gives the branches (arms the other way round, padding
      nops) but breaks the keep-max of the same function (store moves to the join) -> the original
      had rebuild-conditionals on; the spelling that survives it is unknown.
   2. The shift loop `X[m] = W.b[p].e[m - 1]` (MWCC unrolls it 8x): the original writes through a
      register t5 = &W.b[p].e[0] (materialised before the k-loop; also the search pointer's start
      and the final store's base) and reads W-based (t4 + 8m + 0x214), ONE IV each with folded copy
      offsets. X = W.b[p].e: one shared IV for both (0x21C folded); X = b->e, a local pointer
      (before the k-loop or block-local), `((SpoGet *)W.b[p].e)`, the cast view
      `((SpoWork *)&W)->b[p].e`: a separate IV per unrolled copy (s0-s7 / fp, ~450 bad);
      `(&W.b[p])->e` = W.b[p].e. The register colouring (e in s0, id / m in s1, j in s2, q in
      s3) follows from that.
   3. (small, found later in batch 83 on SceneCharaSel 0x2AABA0) the kind-0x28 id: the original
      keeps 0x1553 in the lbu displacement; `D_00378680[0x1550 + x * 0x20 + 3]` folds it into
      %lo - use a cast row view `((T *)D_00378680)->r[x].f3` (T = pad 0x1550 + 0x20-byte rows). */
//@ func_0022BEA0 0x22bea0
//== best
/* batch 97: the 0 / 1 as an enum-typed value keeps the branches (class 1 solved) */
typedef enum { SPO_F0, SPO_F1 } SpoF5;
#define SPO_F5(dst, x) { SpoF5 f_ = (x) == 0 ? SPO_F0 : SPO_F1; (dst) = f_; }

void func_0022BEA0(int p, SpoB *bArg)
{
    int ch = SPOGS->pl[p].chara;
    SpoB *b = &W.b[p];
    u8 *o = (u8 *)&D_004E235C.c[p].st;
    SpoGet *e;
    SpoGet *q;
    int i;
    int k;
    int j;
    int m;
    int id;
    u8 c;

    e = b->e;
    for (i = 0; i < 41; i++) {
        b->e[i].id = 0xFF;
        b->e[i].f5 = 2;
        b->e[i].v = 4;
        b->n = 0;
    }
    c = SPOGS->chara[ch].fC5[0x28] & ~0x80;
    if (o[0xC1 + 0x28] < c) {
        e->id = D_00378680[0x1550 + SPOGS->pl[p].chara * 0x20 + 3] + 0x28;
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
        for (k = 0; k < 8; k++) {
            SpoGet g = SPOGS->f4480[k];
            if (g.f5 == p && SPOGS->f4480[k].f5 != 2) {
                
                for (j = 0;; j++) {
                    id = W.b[p].e[j].id;
                    if (!(id < g.id || (id >= 0x28 && id < 0x35))) {
                        break;
                    }
                }
                q = &W.b[p].e[j];
                if (id == g.id) {
                    q->v = q->v > g.v ? q->v : g.v;
                } else {
                    for (m = b->n; m > j; m--) {
                        W.b[p].e[m] = W.b[p].e[m - 1];
                    }
                    W.b[p].e[m].id = g.id;
                    W.b[p].e[m].v = g.v;
                    SPO_F5(W.b[p].e[m].f5, o[0xC1 + g.id]);
                    e++;
                    b->n++;
                }
            }
        }
    }
}
//== b83
#define SPO_F5(dst, x) (dst) = (x) ? 1 : 0;

void func_0022BEA0(int p, SpoB *bArg)
{
    int ch = SPOGS->pl[p].chara;
    SpoB *b = &W.b[p];
    u8 *o = (u8 *)&D_004E235C.c[p].st;
    SpoGet *e;
    SpoGet *q;
    int i;
    int k;
    int j;
    int m;
    int id;
    u8 c;

    e = b->e;
    for (i = 0; i < 41; i++) {
        b->e[i].id = 0xFF;
        b->e[i].f5 = 2;
        b->e[i].v = 4;
        b->n = 0;
    }
    c = SPOGS->chara[ch].fC5[0x28] & ~0x80;
    if (o[0xC1 + 0x28] < c) {
        e->id = D_00378680[0x1550 + SPOGS->pl[p].chara * 0x20 + 3] + 0x28;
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
        for (k = 0; k < 8; k++) {
            SpoGet g = SPOGS->f4480[k];
            if (g.f5 == p && SPOGS->f4480[k].f5 != 2) {
                
                for (j = 0;; j++) {
                    id = W.b[p].e[j].id;
                    if (!(id < g.id || (id >= 0x28 && id < 0x35))) {
                        break;
                    }
                }
                q = &W.b[p].e[j];
                if (id == g.id) {
                    q->v = q->v > g.v ? q->v : g.v;
                } else {
                    for (m = b->n; m > j; m--) {
                        W.b[p].e[m] = W.b[p].e[m - 1];
                    }
                    W.b[p].e[m].id = g.id;
                    W.b[p].e[m].v = g.v;
                    SPO_F5(W.b[p].e[m].f5, o[0xC1 + g.id]);
                    e++;
                    b->n++;
                }
            }
        }
    }
}
