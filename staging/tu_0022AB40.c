/* tu_0022AB40: written from scratch as a staging file (batch 270). The file map's row
   tu_0022AB40 (0x22AB40-0x22AF30, 6 functions), between src/im_manager.c and
   src/StatePostBattle.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_0022AB40".

   Game mode 0x10: an im (event picture script) scene. The mode table entry at .rodata
   0x374540 holds the first five (start / end / update / draw / after-draw), tu_00100240.c's
   mode loop calls them; func_0022AF20 picks the scene (tu_00278E50 calls it). The start loads
   im file 0x945 + scene (im_main.c's func_00223270) and the stage tune; the update runs the
   script until it ends or START is pressed after one second, marks the scene seen in the bit
   array D_004E18A7, fades out and, once the tune has stopped, takes mode 0x11. No data of its
   own (the three .sbss words below are extern). */

#include "common.h"
#include "types.h"          /* D_0039C894, MODE_NONE, D_004E5BCE, D_004E5BCC, the stage words,
                               pad_trig, func_001BF590 */
#include "SeManager.h"      /* func_002445C0 */
#include "tu_0017BFE0.h"    /* func_0017C020, func_0017C0E0, func_0017C150 */

extern u8 D_0039C67C;       /* .sbss: the fade-out has started */
extern int D_0039C680;      /* .sbss: frames since the start */
extern u8 D_0039C684;       /* .sbss: the scene (im file 0x945 + scene, bit in D_004E18A7) */
extern u8 D_004E18A7[];     /* .bss: one bit per scene seen */

void func_00223270(int idx);        /* im_main.c */
void func_00223340(void);           /* im_main.c */
void func_002233B0(void);           /* im_main.c */
int func_002233D0(f32 dt);          /* im_main.c */
void func_00223410(void);           /* tu_00223410 (staging/tu_00223410.c) */
void func_00223430(void);           /* tu_00223410 (staging/tu_00223410.c) */
void func_00244AD0(int bank, int wait);     /* SeManager.c */
void func_00244920(void);           /* SeManager.c */
void func_0017C2F0(int a, int b, int c);    /* tu_0017C2F0 (staging): the stage tune */

/* ---- helpers ---- */

/* request mode m unless one is pending (tu_0023C8C0.c's t23_mode_req) */
static inline void t22a_mode_req(int m)
{
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* take the requested mode (tu_0023C8C0.c's t23_mode_step) */
static inline void t22a_mode_step(void)
{
    if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.req;
        D_0039C894.next = MODE_NONE;
    } else {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.next;
        D_0039C894.next = D_0039C894.req;
    }
}

/* the stage tune (start a = 0 / end a = 1). stg_cur() written out with the language word
   read first: as `func_0017C2F0(a, D_004E2DC4[0], stg_cur())` its load comes after the
   stage lookup (95.1%) */
static inline void t22a_tune(int a)
{
    int b, c;

    b = D_004E2DC4[0];
    if (D_004E2DC0[0] == 2) {
        c = D_004E2DC8[D_004E2FA8[0] % 5];
    } else {
        c = D_004E2DC8[0];
    }
    func_0017C2F0(a, b, c);
}

/* ---- this unit ---- */

//@ func_0022AB40 0x22AB40
void func_0022AB40(void)
{
    func_0017C150();
    func_00244AD0(8, 1);
    func_00223270(D_0039C684 + 0x945);
    D_004E5BCE[0] = 0;
    D_0039C680 = 0;
    D_004E5BCC[0] = 1;
    D_0039C67C = 0;
    t22a_tune(0);
}

//@ func_0022ABF0 0x22ABF0
void func_0022ABF0(void)
{
    func_002445C0();
    func_00223340();
    func_00244920();
    D_0039C684 = 0;
    D_0039C67C = 0;
    t22a_tune(1);
}

//@ func_0022AC80 0x22AC80
int func_0022AC80(f32 dt)
{
    int r = 1;

    if (D_0039C67C) {
        if (!func_0017C020()) {
            t22a_mode_req(0x11);
            t22a_mode_step();
        }
        return 0;
    }
    if (!func_002233D0(dt)) {
        if (!(D_004E18A7[D_0039C684 >> 3] & (u8)(1 << (D_0039C684 % 8)))) {
            D_004E18A7[D_0039C684 >> 3] |= (u8)(1 << (D_0039C684 % 8));
        }
        r = 0;
    }
    if ((u32)D_0039C680 > 60) {
        if (pad_trig() & 0x800) {
            func_00223430();
            r = 0;
        }
    }
    D_004E18A7[D_0039C684 >> 3] |= (u8)(1 << (D_0039C684 % 8));
    if (!r) {
        func_0017C0E0(1);
        D_004E5BCE[0] = 0;
        D_004E5BCC[0] = 1;
        func_001BF590(0, 6, 0xFF);
        D_0039C67C = 1;
    }
    D_0039C680++;
    return r;
}

//@ func_0022AED0 0x22AED0
void func_0022AED0(void)
{
    func_002233B0();
}

//@ func_0022AEF0 0x22AEF0
void func_0022AEF0(void)
{
    if (!D_0039C67C) {
        func_00223410();
    }
}

//@ func_0022AF20 0x22AF20
void func_0022AF20(u8 k)
{
    D_0039C684 = k;
}
