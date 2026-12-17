/* func_0019C050 (tu_0019BA20, 0x3A0): PARKED by batch 238 - best 82.8% (54 bad of 232, same
   length and frame). A --variants file against staging/tu_0019BA20.c (later the unit's C file):
   tools/dk.sh python3 tools/mwcc_try.py staging/tu_0019BA20.c --variants staging/nonmatching/tu_0019BA20/func_0019C050.c

   Best: "best" 82.8% - the shape, the calls, the hoisted side-counter bases and the 0x150 frame
   are exact; the misses are allocation only: the soldier counter k and the unit slot pointer u
   swap s5 / s3, and the spilled stop / i / m sit in other stack slots (original: stop 0xF0,
   i 0x100, m 0x11C; ours: stop 0x100, i 0x110, m 0xFC), and the prologue loads D_004FC480 after
   the record block (the original first).
   What made it (60.8% -> 82.8%): the per-side counters through a cast view of D_004E5BE0
   (T19BSide, like tu_001BF8E0.c's T1BFSide: the original hoists both bases out of the soldier
   loop and spills them with sq - plain D_004FC4CC[] / D_004FC4C0[] are not hoisted, the frame is
   0x20 smaller); `Sc4C794C *const s`; x / z as s16 locals (the paddub / dsll32 copies);
   `(u32)(u - T19B_U(0)) >= 0x184` (sltiu); `int side` with the test `(u8)side`.
   Tried (8 runs + one pragma_variants run, --set core: nothing above 82.8%): 120 orders of the
   declarations u / n / i / stop / k, 24 orders of the four set-up statements, the counter update
   as pointers / separate statements / v = n + 1, the end statement through the view (76.7%).
   Not tried: stop as a T19BBool, k / p as one pointer walk (p - ids), the soldier loop as
   while. */
//@ func_0019C050 0x19c050
//== best
typedef struct {
    u8 pad00000[0x168E0];
    int mx[3];          /* 0x168E0 (= D_004FC4C0) */
    int n[3];           /* 0x168EC (= D_004FC4CC) */
} T19BSide;
#define T19B_SIDE   ((T19BSide *)&D_004E5BE0)
void func_0019C050(int m)
{
    Sc4C794C *const s = &D_004C794C;
    T19BU *u;
    T19BW *w;
    u32 n;
    u32 i;
    int stop;
    u32 f;
    u32 c;
    u32 k;
    int *p;
    s16 x;
    s16 z;
    int side;
    int ids[12];
    u = T19B_U(D_004FC480[0]);
    w = (T19BW *)s->f4;
    stop = 0;
    n = *s->p - 4;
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
        for (k = 0, p = ids; k < c; k++, p++) {
            if (*p != 0x1E2 && !func_0019A780(w, k, x, z)) {
                continue;
            }
            func_001C2770(w, u, *p, f);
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
