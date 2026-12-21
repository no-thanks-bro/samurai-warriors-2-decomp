/* func_0023ADC0 (0x23ADC0, 0x360, DistantView) - PARKED, batch 10 (not VU0).
 * Harness: diff 98 bad, orig 213 / comp 213, 69.5%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023ADC0.c --diff)
 * Builds the GS packets of the distant view: texture handles (default 0x2000000621311320 when
 * an image is missing), two 0x390 packets of 18 STQ/RGBA/XYZ vertices and four 0x250 packets
 * of 18 RGBA/XYZ vertices from the coordinate tables D_0036A7F0/8D0 and D_0036A840/920.
 * What fixed what: #pragma opt_unroll_loops off (the 18-loops were unrolled), indexed
 * pk->v[k] (keeps the IV on the packet base with offsets 0x30..), one function-wide
 * `u32 i, j, k` reused per nest (58% -> 69.5%), lui-addressed .data u64s as arrays.
 * Residual: scheduling / register choice of the straight-line header stores between the two
 * loop nests (D_00368CA0/CA8/C98, D_00599380/90/A0); tried separate/chained stores, plain
 * arrays vs u64 *const bases. Park pattern: store scheduling.
 * study 302 Part D: `#pragma opt_serializeassignments on` around the function - no change (same
 * bad count). */
#include "common.h"
#include "linkdata.h"
#include "types.h"

extern void *D_0039C698[2];
extern u64 D_0059A410[];
void func_0023AB60(int i);
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { f32 stq[4]; u32 rgba[4]; int xyz[4]; } DvVtx3;   /* 0x30 */
typedef struct { u64 h[6]; DvVtx3 v[18]; } DvPkt3;                 /* 0x390 */
typedef struct { u32 rgba[4]; int xyz[4]; } DvVtx2;                /* 0x20 */
typedef struct { u64 h[2]; DvVtx2 v[18]; } DvPkt2;                 /* 0x250 */
extern u64 D_00599380[2];
extern u64 D_00599390[2];
extern u64 D_005993A0[2];
extern DvPkt2 D_005993B0[2][2];
extern DvPkt3 D_00599CF0[2];
extern int D_0036A7F0[18];
extern int D_0036A840[2][18];
extern int D_0036A8D0[18];
extern int D_0036A920[2][18];
extern u64 D_00368C98[];
extern u64 D_0059A418[];
extern u64 D_00368CA0[];
extern u64 D_00368CA8[];
//@ func_0023ADC0 0x23ADC0
#pragma push
#pragma opt_unroll_loops off
void func_0023ADC0(void) {
    u32 i, j, k;
    func_00102FD0(0);
    if (D_004E2DC0[0] != 2) {
        void **img;
        u64 *h;
        for (i = 0, img = D_0039C698, h = D_0059A410; i < 2; i++, img++, h++) {
            if (*img) {
                func_0023AB60(i);
                if (D_004E2DC0[0] != 3) {
                    func_00102E90(*img);
                    *img = NULL;
                }
            } else {
                *h = ((u64)0x20000006 << 32) | 0x21311320;
            }
        }
        D_00368CA0[0] = D_00368CA8[0] = D_00368C98[0] = D_0059A418[0];
        {
            u64 *const g0 = D_00599380;
            u64 *const g1 = D_00599390;
            u64 *const g2 = D_005993A0;
            g0[0] = ((u64)0x10000000 << 32) | 0x8002;
            g1[0] = 0x30003;
            g1[1] = 0x47;
            g0[1] = 0xE;
            g2[0] = 4;
            g2[1] = 8;
        }
        {
            DvPkt3 *pk;
            for (j = 0, pk = D_00599CF0; j < 2; j++, pk++) {
                pk->h[0] = ((u64)0x10000000 << 32) | 1;
                pk->h[1] = 0xE;
                pk->h[2] = D_0059A410[0];
                pk->h[3] = 6;
                pk->h[4] = ((u64)0x301E4000 << 32) | 0x8012;
                pk->h[5] = 0x412;
                for (k = 0; k < 18; k++) {
                    pk->v[k].rgba[0] = 0x80;
                    pk->v[k].rgba[1] = 0x80;
                    pk->v[k].rgba[2] = 0x80;
                    pk->v[k].rgba[3] = 0x80;
                    pk->v[k].stq[0] = 0.0f;
                    pk->v[k].stq[1] = 0.0f;
                    pk->v[k].stq[2] = 1.0f;
                    pk->v[k].stq[3] = 0.0f;
                    pk->v[k].xyz[0] = (D_0036A7F0[k] << 4) + 0x7000;
                    pk->v[k].xyz[1] = ((D_0036A8D0[k] << 4) - 0xE00) / SPR(int, 0x154) + 0x8000;
                    pk->v[k].xyz[2] = 0;
                    pk->v[k].xyz[3] = 0xFF0;
                }
            }
        }
        {
            DvPkt2 *pk;
            int (*tx)[18];
            int (*ty)[18];
            for (i = 0, pk = D_005993B0[0], tx = D_0036A840, ty = D_0036A920; i < 2; i++, pk += 2, tx++, ty++) {
                DvPkt2 *q;
                for (j = 0, q = pk; j < 2; j++, q++) {
                    q->h[0] = ((u64)0x20164000 << 32) | 0x8012;
                    q->h[1] = 0x41;
                    for (k = 0; k < 18; k++) {
                        q->v[k].rgba[0] = 0x80;
                        q->v[k].rgba[1] = 0x80;
                        q->v[k].rgba[2] = 0x80;
                        q->v[k].rgba[3] = 0x80;
                        q->v[k].xyz[0] = ((*tx)[k] << 4) + 0x7000;
                        q->v[k].xyz[1] = (((*ty)[k] << 4) - 0xE00) / SPR(int, 0x154) + 0x8000;
                        q->v[k].xyz[2] = 0;
                        q->v[k].xyz[3] = 0;
                    }
                }
            }
        }
    }
    func_00102FD0(1);
}
#pragma pop
