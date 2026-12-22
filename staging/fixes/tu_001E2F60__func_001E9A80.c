/* What it is: the event's draw - puts every shown model of the side on the ground with its lights and shadow, then draws them.
 * func_001E9A80 (0x1E9A80, 0x600, VU0, tu_001E2F60) - MATCH 384/384, batch 324 Part H (was 85.2%).
 *
 * No edit outside the function; the head adds two types, two externs, six prototypes and one inline.
 * What matched it: the id range 61 to 63 as an inline of three `==` tests; the model count in a local read before the vector is
 * set (the stores to v end the reuse of the loop test's count); g declared before v; the model read before the kind test;
 * the resource index read from the table each time (a `u16 id` local gives one more `daddu`). */
typedef struct {
    u8 pad00[0x99];
    u8 f99;             /* 0x99 */
    u8 pad9A[6];
} E2Par;                /* 0xA0 */
typedef struct {
    u8 b[0x240];
} E2Cam;
extern E2Par *D_0039C4F4;   /* .sbss */
extern E2Cam D_00581E90[];  /* .bss one camera per side */
void func_00150080(void *cam);
void func_00150280(void);
void func_00150590(void);
void func_00150330(void *cam);
void func_001504B0(int n);
int func_001F8190(int a);
/* the resource ids 61 to 63 are not drawn here */
static inline int e2_id61(u16 id) {
    return id == 61 || id == 62 || id == 63;
}
//@ func_001E9A80 0x1E9A80
//== fix
void func_001E9A80(E2Scr *s) {
    E2Gnd g;
    QVec v;
    u16 k;
    u32 *q;
    func_001E7A80();
    q = PKT_SP;
    *q++ = 0x10000001;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0);
    PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(PKT_SP, &D_00484300);
    PKT_SP += 4;
    func_00150080(&D_00581E90[D_0039C5C0]);
    func_00150280();
    func_00150590();
    for (k = 0; k < E2_SET->n; k++) {
        int n = E2_SET->n;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        if ((k < n ? E2_SET->f00[k] != NULL : 0) ? E2_SET->f24[k] & 2 : 0) {
            if (!e2_id61(E2_SET->f18[k])) {
                E2Mi *m = E2_SET->f00[k];
                vu0ApplyMatrix(&v, m->m1A0, &v);
                vu0ScaleVector(&v, &v, 1.0f / v.w);
                g.pos = &v;
                func_001FA780(&g);
                v.y = g.h - 1.0f;
                func_001E4920(m, &v, g.f1D);
                func_001E8020(k, g.f1D);
                if (E2_SET->f24[k] & 0x10) {
                    func_001E86F0(k);
                }
                if (!(E2_SET->f24[k] & 4) && !(E2_SET->f24[k] & 8)) {
                    func_0014F880(m, (QVec *)&D_00582660, &g.f30, &v, D_0039C5C8);
                    func_001E8290(k, (QVec *)&D_00582660, &g.f30, &v, D_0039C5C8);
                }
            }
        }
    }
    func_00150330(&D_00581E90[D_0039C5C0]);
    for (k = 0; k < E2_SET->n; k++) {
        if (E2_VALID(k) ? E2_SET->f24[k] & 2 : 0) {
            if (!e2_id61(E2_SET->f18[k])) {
                E2Mi *m;
                int fr;
                int id;
                int last;
                func_001504B0(D_0039C4F4[E2_SET->f18[k]].f99);
                id = E2_SET->f18[k];
                fr = func_001F8190(E2_SET->f20[k]);
                last = D_0051F8A0[id].f1A - 1;
                fr = fr < last ? fr : last;
                m = E2_SET->f00[k];
                if (e2_valid(k) ? E2_SET->f18[k] == 60 : 0) {
                    func_001E8540(k);
                } else {
                    func_001E8640(k, m, (void *)fr, 0x80);
                    if (E2_SET->f24[k] & 0x10) {
                        func_001504B0(0);
                        func_001E8840(k, (void *)fr);
                        func_001504B0(100);
                    }
                }
                q = PKT_SP;
                *q++ = 0x10000000;
                *q++ = 0;
                PKT_SP = q;
                PKT32(0x13000000);
                PKT32(0);
            }
        }
    }
    func_001E3970();
}
