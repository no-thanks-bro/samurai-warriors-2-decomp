/* Places the troops of the stage's set-up block: for each record its soldiers around its point.
 * func_0019C050 (0x19C050, 0x3A0, tu_0019BA20) - MATCH, batch 332 Part I (was 82.8%, batch 238).
 * Edit outside the function: the unit's prototype `void func_0019C050(int m);` gets the u32
 * parameter:
 *   sed -i 's/^void func_0019C050(int m);/void func_0019C050(u32 m);/' src/tu_0019BA20.c
 * Check, on a copy with that line: tools/dk.sh python3 tools/check_fixes.py --unit-file COPY
 *   staging/fixes/tu_0019BA20__func_0019C050.c
 * What made it: m is u32 (an int is converted for func_0019BC50, and the converted copy is hoisted
 * and spilled elsewhere); the ids read as ids[k]; set-up order n, w, u, stop; k declared before w
 * before u. */
/* the per-side counters behind the unit list (tu_001BF8E0.c's T1BFSide) */
typedef struct {
    u8 pad00000[0x168E0];
    int mx[3];          /* 0x168E0 (= D_004FC4C0) */
    int n[3];           /* 0x168EC (= D_004FC4CC) */
} T19BSide;
#define T19B_SIDE   ((T19BSide *)&D_004E5BE0)
//@ func_0019C050 0x19c050
//== fix
void func_0019C050(u32 m)
{
    Sc4C794C *const s = &D_004C794C;
    u32 n;
    u32 i;
    int stop;       /* no unit slot is left */
    u32 k;
    T19BW *w;
    T19BU *u;
    u32 f;
    u32 c;
    s16 x;
    s16 z;
    int side;
    int ids[12];    /* the soldiers' tile ids */
    n = *s->p - 4;
    w = (T19BW *)s->f4;
    u = T19B_U(D_004FC480[0]);
    stop = 0;
    for (i = 0; i < n; i++, w++) {
        if (T19B_U(w->f14)->flags & 0x30) {
            continue;
        }
        if (T19B_ON(w->f18)) {
            continue;
        }
        if (stop) {
            w->f0F = 0;
            continue;
        }
        f = func_0019BF30(w, 0x252, 0);
        c = func_0019BC50(w, ids, m);
        z = w->f04;
        x = w->f02;
        for (k = 0; k < c; k++) {
            if (ids[k] != 0x1E2 && !func_0019A780(w, k, x, z)) {
                continue;
            }
            func_001C2770(w, u, ids[k], f);
            side = u->f79;
            {
                int v = ++T19B_SIDE->n[side];
                if (T19B_SIDE->mx[side] < v) {
                    T19B_SIDE->mx[side] = v;
                }
            }
            func_001C1E70(w, u, &D_004E5BE0.grp[u->f00->f10]);
            func_001F9FC0(u);
            if ((u8)side) {
                D_004CA8B8[0] += u->f74 + 1;
            }
            u++;
            if ((u32)(u - T19B_U(0)) >= 0x184) {
                break;
            }
        }
        w->f02 = T19B_CLAMP(x);
        w->f04 = T19B_CLAMP(z);
        w->f0F = k;
        if (k < c) {
            stop = 1;
        }
    }
    D_004FC4C0[0] = D_004FC4C0[0] * 7 / 5;
}
