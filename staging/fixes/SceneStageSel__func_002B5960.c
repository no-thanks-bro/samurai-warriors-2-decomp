/* Builds the stage list of story k: none, its stages up to the progress index, then the bonus stage when it is open.
 * func_002B5960 - MATCH (batch 332 Part J, study; was 63.8%). Replaces
 * nonmatching/SceneStageSel/func_002B5960.c. No edit outside the function but the two types and
 * the inline below.
 * What made it match: i, s and f declared before the pointers, `f = 1;` straight after the story's
 * record is taken, and the bonus test written `p >= ss_posc(t, s)`.
 * The story record (D_00378680 + 0x1400, 14 bytes): six stage ids, the bonus stage at 6; 0x54 = none /
 * locked. The item record f254A[k]: [0] progress index, [1] count, [2] the entry the cursor starts on. */
typedef struct { u8 id[14]; } SsStory;
typedef struct { u8 pad0[0x1400]; SsStory r[1]; } SsTbl;
/* the place of stage id in the story's list, 6 or the list's end for the bonus stage, else -1 */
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
//== fix
u8 func_002B5960(int k)
{
    SsWork *const w = &W;
    int i;
    int s;
    int f;      /* 0 = past the progress index: the stage is shown as locked */
    u8 *t;
    u8 *e;
    int a;
    int b;
    int p;

    t = ((SsTbl *)D_00378680)->r[k].id;
    f = 1;
    e = SGS->f254A[k];
    a = SGS->f254A[k][0];
    b = SGS->f254A[k][2];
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
    if (SGS->st[s].f8 > 0 && (p = e[0], p >= ss_posc(t, s))) {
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
