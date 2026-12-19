/* tu_00118670: written from scratch as a staging file (batch 274). The file map's row
   tu_00118670 (0x118670-0x119208, 6 functions), between tu_00118310_dma_gs and the libcdvd
   island libcdvd_00119208. Boundary: docs/notes/batch274.md, "Unit boundary: tu_00118670".

   The game's memory helpers: a sort of 16-byte records by their first float (a quicksort with
   its own stack, small ranges left to an insertion sort), a quadword clear, a byte fill, a
   clear and a copy through a 4 KB bounce buffer on the stack.

   Data of this unit:
     .bss 0x472690-0x472740  the quicksort's two range stacks D_00472690 (the upper ends) /
                             D_004726D0 (the lower ends) - kept as externs */

#include "common.h"
#include "types.h"          /* func_00118920 / 8950 / 8BC0 / 8E30: the prototypes the callers use */

/* a 16-byte quadword */
typedef int T118Q __attribute__((mode(TI)));

/* a record of the sort: the key first (im_manager.c's ImKey) */
typedef struct {
    f32 key;                /* 0x0 */
    f32 f4;                 /* 0x4 */
    f32 f8;                 /* 0x8 */
    f32 fC;                 /* 0xC */
} T118Rec; /* 0x10 */

/* .bss */
extern int D_00472690[];    /* the quicksort's stack: upper ends */
extern int D_004726D0[];    /* the quicksort's stack: lower ends */

void *func_0011EEF0(void *d, void *s, int n);   /* libc memcpy */

//@ func_00118670 0x118670
void func_00118670(int n, T118Rec *a)
{
    int i;
    int j;
    T118Rec t;

    for (i = 1; i < n; i++) {
        t = a[i];
        for (j = i - 1; j >= 0 && a[j].key > t.key; j--) {
            a[j + 1] = a[j];
        }
        a[j + 1] = t;
    }
}

//@ func_00118740 0x118740
void func_00118740(int n, T118Rec *a)
{
    int lo;
    int hi;
    int sp;
    int i;
    int j;
    f32 p;
    T118Rec t;

    lo = 0;
    hi = n - 1;
    sp = 0;
    for (;;) {
        if (hi - lo < 11) {
            if (sp == 0) {
                break;
            }
            sp--;
            lo = D_004726D0[sp];
            hi = D_00472690[sp];
        }
        p = a[(lo + hi) >> 1].key;
        i = lo;
        j = hi;
        for (;;) {
            while (a[i].key < p) {
                i++;
            }
            while (p < a[j].key) {
                j--;
            }
            if (i >= j) {
                break;
            }
            t = a[i];
            a[i] = a[j];
            a[j] = t;
            i++;
            j--;
        }
        if (i - lo > hi - j) {
            if (i - lo > 10) {
                D_004726D0[sp] = lo;
                D_00472690[sp] = i - 1;
                sp++;
            }
            lo = j + 1;
        } else {
            if (hi - j > 10) {
                D_004726D0[sp] = j + 1;
                D_00472690[sp] = hi;
                sp++;
            }
            hi = i - 1;
        }
    }
    func_00118670(n, a);
}

//@ func_00118920 0x118920
void func_00118920(void *p, u32 n)
{
    T118Q *q = p;
    int i;

    for (i = 0; i < n; i++) {
        *q++ = 0;
    }
}

//@ func_00118950 0x118950
void func_00118950(void *p, u32 n, int c)
{
    u8 *d = p;
    int i;

    if (n < 16) {
        for (i = 0; i < n; i++) {
            *d++ = c;
        }
    } else {
        T118Q *q = (T118Q *)(((u32)d + 15) & ~15);
        int head = (u8 *)q - d;
        int tail;
        int body;
        u8 buf[16];

        for (i = 0; i < head; i++) {
            *d++ = c;
        }
        n -= head;
        tail = n & 15;
        body = n - tail;
        d += body;
        for (i = 0; i < tail; i++) {
            *d++ = c;
        }
        for (i = 0; i < 16u; i++) {
            buf[i] = c;
        }
        body /= 16;
        for (i = 0; i < body; i++) {
            *q++ = *(T118Q *)buf;
        }
    }
}

//@ func_00118BC0 0x118BC0
void func_00118BC0(void *p, u32 n)
{
    u8 *d = p;
    int i;

    if (n < 16) {
        for (i = 0; i < n; i++) {
            *d++ = 0;
        }
    } else {
        T118Q *q = (T118Q *)(((u32)d + 15) & ~15);
        int head = (u8 *)q - d;
        int tail;
        int body;
        u8 buf[16];

        for (i = 0; i < head; i++) {
            *d++ = 0;
        }
        n -= head;
        tail = n & 15;
        body = n - tail;
        d += body;
        for (i = 0; i < tail; i++) {
            *d++ = 0;
        }
        for (i = 0; i < 16u; i++) {
            buf[i] = 0;
        }
        body /= 16;
        for (i = 0; i < body; i++) {
            *q++ = *(T118Q *)buf;
        }
    }
}

//@ func_00118E30 0x118e30
void func_00118E30(void *dst, void *src, u32 n)
{
    int nq;
    u8 *d;
    u8 *s;
    
    T118Q *q;
    T118Q *o;
    int head;
    int tail;
    int body;
    int k;
    int i;
    
    T118Q buf[256];

    if (n <= 0x1B800) {
        func_0011EEF0(dst, src, n);
        return;
    }
    s = src;
    d = dst;
    q = (T118Q *)(((u32)s + 15) & ~15);
    head = (u8 *)q - s;
    for (i = 0; i < head; i++) {
        *d++ = *s++;
    }
    n -= head;
    tail = n & 15;
    body = n - tail;
    s += body;
    d += body;
    for (i = 0; i < tail; i++) {
        *d++ = *s++;
    }
    k = 256;
    o = dst;
    for (nq = body / 16; nq > 0; nq -= k) {
        k = (k < nq) ? k : nq;
        for (i = 0; i < k; i++) {
            buf[i] = *q++;
        }
        for (i = 0; i < k; i++) {
            *o++ = buf[i];
        }
    }
}
