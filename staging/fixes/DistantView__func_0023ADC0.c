/* What it does: uploads the two images of the distant view and builds its GS packets: the
   register packet D_00599380, two textured strips of 18 vertices (D_00599CF0) and four plain
   ones (D_005993B0) from the coordinate tables.
   MATCH (batch 332; was 69.5%). A counter of its own (n) for the last nest; the three small
   packets through const pointers, each opened where its first store stands; the texture word
   in the first nest read as a one-member struct, so that only the back end takes the load out
   of the loop (as a plain u64 it is taken out earlier and gets another register).
   Outside the function: the types and externs below; #pragma opt_unroll_loops off around it. */
#define DV_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { f32 stq[4]; u32 rgba[4]; int xyz[4]; } DvVtx3;    /* 0x30 */
typedef struct { u64 h[6]; DvVtx3 v[18]; } DvPkt3;                  /* 0x390 */
typedef struct { u32 rgba[4]; int xyz[4]; } DvVtx2;                 /* 0x20 */
typedef struct { u64 h[2]; DvVtx2 v[18]; } DvPkt2;                  /* 0x250 */
typedef struct { u64 v; } DvTex0;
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
extern u64 D_00368CA0[];
extern u64 D_00368CA8[];
#pragma push
#pragma opt_unroll_loops off
//@ func_0023ADC0 0x23ADC0
//== fix
void func_0023ADC0(void) {
    u32 i, j, k, n;

    func_00102FD0(0);
    if (D_004E2DC0[0] != 2) {
        for (i = 0; i < 2; i++) {
            if (D_0039C698[i]) {
                func_0023AB60(i);
                if (D_004E2DC0[0] != 3) {
                    func_00102E90(D_0039C698[i]);
                    D_0039C698[i] = NULL;
                }
            } else {
                D_0059A410[i] = ((u64)0x20000006 << 32) | 0x21311320;
            }
        }
        D_00368CA8[0] = D_00368CA0[0] = D_00368C98[0] = D_0059A410[1];
        {
            u64 *const tag = D_00599380;

            tag[0] = ((u64)0x10000000 << 32) | 0x8002;
            {
                u64 *const test = D_00599390;

                test[0] = 0x30003;
                test[1] = 0x47;
                tag[1] = 0xE;
                {
                    u64 *const clamp = D_005993A0;

                    clamp[0] = 4;
                    clamp[1] = 8;
                }
            }
        }
        for (j = 0; j < 2; j++) {
            D_00599CF0[j].h[0] = ((u64)0x10000000 << 32) | 1;
            D_00599CF0[j].h[1] = 0xE;
            D_00599CF0[j].h[2] = ((DvTex0 *)D_0059A410)->v;
            D_00599CF0[j].h[3] = 6;
            D_00599CF0[j].h[4] = ((u64)0x301E4000 << 32) | 0x8012;
            D_00599CF0[j].h[5] = 0x412;
            for (k = 0; k < 18; k++) {
                D_00599CF0[j].v[k].rgba[0] = 0x80;
                D_00599CF0[j].v[k].rgba[1] = 0x80;
                D_00599CF0[j].v[k].rgba[2] = 0x80;
                D_00599CF0[j].v[k].rgba[3] = 0x80;
                D_00599CF0[j].v[k].stq[0] = 0.0f;
                D_00599CF0[j].v[k].stq[1] = 0.0f;
                D_00599CF0[j].v[k].stq[2] = 1.0f;
                D_00599CF0[j].v[k].stq[3] = 0.0f;
                D_00599CF0[j].v[k].xyz[0] = (D_0036A7F0[k] << 4) + 0x7000;
                D_00599CF0[j].v[k].xyz[1] = ((D_0036A8D0[k] << 4) - 0xE00) / DV_SPR(int, 0x154) + 0x8000;
                D_00599CF0[j].v[k].xyz[2] = 0;
                D_00599CF0[j].v[k].xyz[3] = 0xFF0;
            }
        }
        for (n = 0; n < 2; n++) {
            for (j = 0; j < 2; j++) {
                D_005993B0[n][j].h[0] = ((u64)0x20164000 << 32) | 0x8012;
                D_005993B0[n][j].h[1] = 0x41;
                for (k = 0; k < 18; k++) {
                    D_005993B0[n][j].v[k].rgba[0] = 0x80;
                    D_005993B0[n][j].v[k].rgba[1] = 0x80;
                    D_005993B0[n][j].v[k].rgba[2] = 0x80;
                    D_005993B0[n][j].v[k].rgba[3] = 0x80;
                    D_005993B0[n][j].v[k].xyz[0] = (D_0036A840[n][k] << 4) + 0x7000;
                    D_005993B0[n][j].v[k].xyz[1] = ((D_0036A920[n][k] << 4) - 0xE00) / DV_SPR(int, 0x154) + 0x8000;
                    D_005993B0[n][j].v[k].xyz[2] = 0;
                    D_005993B0[n][j].v[k].xyz[3] = 0;
                }
            }
        }
    }
    func_00102FD0(1);
}
#pragma pop
