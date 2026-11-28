/* func_002B5960 (0x2B5960, 0x1D0) -- PARKED, batch 66: best 63.8% (56 bad, comp 116 vs orig 116).
   Re-run (in staging: put a stub `//@ func_002B5960 0x2b5960` + `u8 func_002B5960(int k) { return
   0; }` in place of the placeholder in a scratch copy of staging/SceneStageSel.c (checked so,
   63.8%); after the promotion against the INCLUDE_ASM line of src/SceneStageSel.c):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneStageSel.c --variants nonmatching/SceneStageSel/func_002B5960.c --short
   The stage list of story k (record k of D_00378680 + 0x1400, 14 bytes: six stage ids, the
   bonus stage at 6; the game state's item record f254A[k]: [0] = progress index, [1] = count,
   [2] = the entry the cursor starts on): list[0] = 0x54 (none), then the story's stages (0x54 =
   locked after index e[0]), then the bonus stage when it is open and e[0] >= its position.
   What is solved (exact in the best form):
   - the record as a struct view (`((SsTbl *)D_00378680)->r[k].id`: base + 14k, then +0x1400);
   - the search as an inline with an `int` id whose not-found exit compares `(u8)id == t[6]`
     (t[6] is CSE'd with the bonus-stage load, so MWCC emits the original's odd
     `andi v1, t0, 0xFF; bne v1, t0` and keeps j, else j = -1);
   - the bonus test as ONE `&&` condition (the two "0x54" tails are one block in the original),
     with `p = e[0]` evaluated before the inline (comma operator) so the load is hoisted above
     the search loop (`lbu a2, 0(v1)` before `j = 0`), as in the original;
   - the tail (cursor / count stores) and `e[1]` through `SGS->f254A[k][1]` (`0x254B(t3)`).
   Residual = colouring of the entry and the first loop: the original has the 0x54 constant in
   t1, e[0]-at-entry (a) in t2, D_004DEAB0 + 4k in t3, the flag f (sharing the constant 1 of
   W.n = 1) in a2, the stage s in t0, the list address temp a3; ours t0 / t1 / t2 / t3 / a3 / a2
   (every register one step "down"). Also `slt at` vs the original's `slt v1` for the bonus
   compare in this form (the `!(p < pos)` spelling gives v1 but loses the hoist).
   Tried (8 runs): declaration orders of w / t / e / a / b / i / s / f / p (isf best; f first or
   s first 40-45%); `f = 1;` as a statement; one counter for both loops; a u8 id inline (the
   andi moves above the loop); goto forms; `||` instead of `&&`; an inline taking e[0] by value
   (17%). Ideas left: a u8 local for s; the first loop's two stores as one ternary
   `w->list[w->n] = f ? s : 0x54`; `int f` replaced by a test on i > a; a (u8 *) pointer for the
   list address. */
typedef struct { u8 id[14]; } SsStory;
typedef struct { u8 pad0[0x1400]; SsStory r[1]; } SsTbl;
static inline int ss_posc(u8 *t, int id)
{
    int j;
    for (j = 0; j < 6; j++) {
        if (t[j] >= 0x54) {
            break;
        }
        if (t[j] == id) {
            return j;
        }
    }
    if ((u8)id == t[6]) {
        return j;
    }
    return -1;
}
//@ func_002B5960 0x2b5960
//== best
u8 func_002B5960(int k)
{
    SsWork *const w = &W;
    u8 *t = ((SsTbl *)D_00378680)->r[k].id;
    u8 *e = SGS->f254A[k];
    int a = SGS->f254A[k][0];
    int b = SGS->f254A[k][2];
    int i;
    int s;
    int f = 1;
    int p;

    W.list[0] = 0x54;
    W.n = 1;
    for (i = 0; i < 6; i++) {
        s = t[i];
        if (s >= 0x54) {
            break;
        }
        if (!f) {
            w->list[w->n] = 0x54;
        } else {
            w->list[w->n] = s;
        }
        if (a == i) {
            f = 0;
        }
        if (b == i) {
            w->cur = w->n;
            w->old = w->cur;
        }
        w->n++;
    }
    if (SGS->f254A[k][1] < 2) {
        return w->n;
    }
    s = t[6];
    if (SGS->st[s].f8 > 0 && (p = e[0], ss_posc(t, s) <= p)) {
        w->list[w->n] = s;
    } else {
        w->list[w->n] = 0x54;
    }
    if (b + 1 == w->n) {
        w->cur = w->n;
        w->old = w->cur;
    }
    w->n++;
    return w->n;
}
