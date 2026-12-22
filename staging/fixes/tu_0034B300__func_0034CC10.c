/* func_0034CC10 (tu_0034B300, 0x5D0): moves the pre-battle camera with pad k's right stick.
   Each axis counts from 0x41 off the centre. The x axis moves the camera at once; the z axis is
   tried on a copy first, kept only when the eye stays on its side of the target (in x) and less
   than h, a limit from the stage's tables, above it.

   MATCH (batch 310, 372 / 372; parked at 99.5%). What decided it: the byte read goes through a
   u8 inline that takes it by value (t34b_byte), inside the u8 inline with the 0x80 default.
   Without it the default is `addiu v0, zero, 0x80` instead of `daddiu` (99.5%); an inline that
   does the read itself (k, a pointer or the record as its parameter) gives 94.2%. t34b_byte is
   the spelling that matches; that the original had such an inline is a guess.
   Edits outside the function: none (new inlines above it; no data range, linkage, prototype or
   #include change). The unit's t34b_rx / t34b_ry and T34BPad have no user left after it. */

//@ func_0034CC10 0x34cc10
typedef struct { u8 b[4]; u8 rx; u8 ry; u8 pad6[0x62]; } T34BRd; /* 0x68: a pad record seen from its rd (+4) */
/* the pads, read through a pointer (MotionManager.c's MMP_PAD) */
#define T34B_PAD ((Pad68 *)(u8 *)D_0043FA00)
/* is pad k read? */
static inline int t34b_ok(int k)
{
    if (T34B_PAD[k].f64 & 1) {
        return (T34B_PAD[k].f65 & 1) == 1;
    }
    return 0;
}
/* a stick byte as it was read; it has to go through an inline as a value (see the header) */
static inline u8 t34b_byte(u8 v) { return v; }
/* the right stick; 0x80 = centre, also when the pad is not read */
static inline u8 t34b_sx(int k)
{
    if (t34b_ok(k) == 0) {
        return 0x80;
    }
    return t34b_byte(((T34BRd *)D_0043FA00[0].rd)[k].rx);
}
static inline u8 t34b_sy(int k)
{
    if (t34b_ok(k) == 0) {
        return 0x80;
    }
    return t34b_byte(((T34BRd *)D_0043FA00[0].rd)[k].ry);
}
//== fix
void func_0034CC10(int k)
{
    T34BCam *o = (T34BCam *)&D_005F3C70;
    f32 h;
    int x;
    int z;
    QVec d;
    QVec e;

    h = MAX(D_00399710[t34b_dd()].y * D_00399DA0[t34b_dd()].f0,
            D_00399860[t34b_dd()].y * D_00399DA0[t34b_dd()].f4);
    x = -(t34b_sx(k) - 0x80);
    z = -(t34b_sy(k) - 0x80);
    if (func_0011BAB0(x) > 0x40) {
        QVec v = {0};
        v.x = (f32)x / 128.0f;
        func_002DBF60((T2DBCam *)o, &v);
    }
    if (func_0011BAB0(z) > 0x40) {
        QVec v = {0};
        T34BCam c = *o;
        v.z = (f32)z / 128.0f;
        vu0SubVector(&d, &o->at, &o->eye);
        if (!(vu0Distance2XZ(&v, (void *)0x700000C0) <= 0.0001f)) {
            func_002DBF60((T2DBCam *)&c, &v);
            vu0SubVector(&e, &c.at, &c.eye);
            if (!(d.x * e.x <= 0.0f) && !(e.y + h <= 0.0f)) {
                *o = c;
            }
        }
    }
}
