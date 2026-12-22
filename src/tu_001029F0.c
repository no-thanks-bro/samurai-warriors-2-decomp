/* tu_001029F0.c - 0x1029F0-0x102A50
   The game's main: start up, run the mode loop's frames until func_00100570 says the game is
   over, shut down. */

#include "common.h"

void func_001181C0(void);       /* tu_001181C0 (C runtime: static constructors) */
void func_00118200(void);       /* tu_001181C0 (C runtime: exit) */
void func_00106AE0(void);       /* tu_00106300 */
void func_00106B60(void);       /* tu_00106300 */
void func_00106BA0(void);       /* tu_00106300 */
int func_00100570(void);        /* tu_00100240: the mode loop's frame, 0 = keep going */

/* ---- this unit ---- */

//@ main 0x1029F0
int main(void)
{
    func_001181C0();
    func_00106AE0();
    /* a for (;;) with a break: a `while (!f())` is rotated (the call twice) */
    for (;;) {
        if (func_00100570()) {
            break;
        }
        func_00106BA0();
    }
    func_00106B60();
    func_00118200();
    return 0;
}
