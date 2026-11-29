/* func_001D8B50 (0x1D8B50, 0x3D0) -- FIX, batch 80 (VU0 pilot): MATCH (first attempt, 6 runs).
   Never attempted before (StateBattle.c's header: "1 not attempted (func_001D8B50 0x3D0 VU0)").
   Per player i (0, 1) whose camera flag (D_004C4130[i] + 0x230, bit 0 = MotionManager.h's
   D_004C4360 / D_004C45A0 .b0) is set: unless the unit flags (D_004E5BE0.e[i] + 0xB8) have 0x10
   or 2, the analog stick bytes 8 / 9 of the player's pad (-0x80, negated; |v| > 0x40 = used, / 128)
   go into a zeroed vector, flipped unless the pad's bit 3 at 0x64 is set; a squared xz length
   (vu0Distance2XZ against the scratchpad vector 0x700000C0) over 0.0001 passes it to
   func_002DBF60 (z quartered when negative and the chara's action flags have 0x20100); then
   func_001645D0(&D_004C3F50[i], t, 60.0f) for every flagged player.
   The VU0 block is vu0.h's vu0Distance2XZ, byte-exact at the first compile (a in v1 = &v, b in
   v0 = 0x700000C0, result in f1). What the C needed:
   - `QVec v = {0};` - MWCC's own aggregate zero-fill is the original's NULL-tested byte loop
     (`addiu v1,sp,0x80; beqz v1; li v0,0x10; sb zero; ...`) WITHOUT the 8-alignment pad after the
     loop; a hand-written `if (b) do { *b++ = 0; } while (--n);` (inline or macro) gives the same
     loop but a `nop` after it (the loop-exit label is padded, guide §6 label rule) and, as an
     inline, the pointer / counter registers swapped.
   - `(u32)i` for D_004E5BE0.e[i] and CH(i): the original recomputes both from i (no IVs; the
     camera, GsPlayer and Rec0F0 records are the three IVs s4 / s3 / s2).
   - the second stick read with a differently typed index, `btl_ly((u32)k)`: the original
     recomputes the pad address for it (no CSE with the first read's address, k itself is reused
     in v0); with the same `k` both reads share one address (+8 / -8 insns elsewhere).
   - the bit-3 test through a pointer to the byte formed before padn_ok (`addiu v1, a0, 0x64` in
     padn_ok's delay slot).
   Local declarations only (no shared-header change needed): the camera view BtlCam (types.h
   Rec240 has only `u8 pad[0x200]` after the matrix), the pad view BtlPad (types.h Pad68 has no
   members at 8 / 9 / a bit view of 0x64), func_0011BAB0 (abs, owner asm; im_manager.c has its own
   copy `int func_0011BAB0(int x);`), func_002DBF60 (tu_002DBD20, asm), func_001645D0
   (tu_00161620: INCLUDE_ASM in a C unit, no header declares it - add it to a tu_00161620.h line
   if one is wanted). Linkage: global (as the INCLUDE_ASM; called from func_001D9300).
   Checked against src/StateBattle.c @ 5e3fc8f (batch 77; copy scratch_vu0/b80/StateBattle.c with
   the header snapshot scratch_vu0/b80/inc, both identical to that commit) and against the live file
   itself (with batch 79's working-tree types.h), both:
     tools/dk.sh python3 tools/mwcc_try.py src/StateBattle.c --variants staging/fixes/StateBattle__func_001D8B50.c
     ->  fix   MATCH    0 bad  comp 242  100.0%
   Found with: scratch_vu0/b80/t8b50.c (gen_variants: CLR, AX, K, INV, EI parts). */
//@ func_001D8B50 0x1D8B50
/* the cameras' flag byte at 0x230 (types.h Rec240 = QVec m[4] + pad) */
typedef struct {
    QVec m[4];
    u8 pad40[0x230 - 0x40];
    Flags4C4360 f230;   /* 0x230 (MotionManager.h: D_004C4360 / D_004C45A0 for cameras 0 / 1) */
} BtlCam;
/* types.h Pad68 seen by this function: the analog stick bytes and the bits of 0x64 */
typedef struct {
    u8 b0 : 1;          /* 0x64 bit 0 (padn_ok's `f64 & 1`) */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;          /* bit 3: stick not inverted */
    u8 rest : 4;
} BtlPadBits;
typedef struct {
    u8 pad0[8];
    u8 lx;              /* 0x08 */
    u8 ly;              /* 0x09 */
    u8 pad0A[0x64 - 0xA];
    BtlPadBits bits;    /* 0x64 */
    u8 f65;             /* 0x65 */
    u8 pad66[2];
} BtlPad;
int func_0011BAB0(int x);                       /* abs (owner asm; im_manager.c has the same) */
void func_002DBF60(int a, QVec *v);             /* tu_002DBD20, asm */
void func_001645D0(Rec0F0 *r, f32 t, f32 k);    /* tu_00161620 (INCLUDE_ASM) */
/* stick bytes of pad k, 0x80 = centre when the pad is not ready */
static inline u8 btl_lx(int k)
{
    if (padn_ok(k)) {
        return ((BtlPad *)&D_0043FA00[k])->lx;
    }
    return 0x80;
}
static inline u8 btl_ly(int k)
{
    if (padn_ok(k)) {
        return ((BtlPad *)&D_0043FA00[k])->ly;
    }
    return 0x80;
}
/* pad k's bit 3 of 0x64 (the byte's address is formed before padn_ok) */
static inline int btl_inv(int k)
{
    BtlPadBits *b = &((BtlPad *)&D_0043FA00[k])->bits;
    if (padn_ok(k)) {
        return b->b3 == 1;
    }
    return 0;
}
//== fix
void func_001D8B50(f32 t)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (((BtlCam *)&D_004C4130[i])->f230.b0) {
            u32 f = *(u32 *)&D_004E5BE0.e[(u32)i].data[0xB8];
            if (!(f & 0x10) && !(f & 2)) {
                QVec v = {0};
                int x;
                int z;
                int k;
                k = D_004DEAB0.pl[i].f42;
                x = -(btl_lx(k) - 0x80);
                z = -(btl_ly((u32)k) - 0x80);
                if (func_0011BAB0(x) > 0x40) {
                    v.x = (f32)x / 128.0f;
                }
                if (func_0011BAB0(z) > 0x40) {
                    v.z = (f32)z / 128.0f;
                }
                if (!btl_inv(D_004DEAB0.pl[i].f42)) {
                    v.x *= -1.0f;
                    v.z *= -1.0f;
                }
                if (!(vu0Distance2XZ(&v, (void *)0x700000C0) <= 0.0001f)) {
                    if ((CH((u32)i)->m.f30->f18 & 0x20100) && v.z < 0.0f) {
                        v.z *= 0.25f;
                    }
                    func_002DBF60(D_004C3F50[i].f0, &v);
                }
            }
            func_001645D0(&D_004C3F50[i], t, 60.0f);
        }
    }
}
