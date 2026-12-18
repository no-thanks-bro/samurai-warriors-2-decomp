/* func_00102FF0 - NON-MATCHING (batch 244): best 86.7% (2 bad of 15), standalone file (the same after the promotion, batch 243);
 * diff class: one register move - the original computes the arena size into
 * v0 (subu v0, v0, a0) and copies it to a1 in the jal's delay slot (daddu a1, v0, zero);
 * MWCC here writes a1 at once (subu a1, v0, a0), one instruction shorter.
 * Tried (8 runs + the full pragma sweep, none better): the size as an int / u32 local, as
 * one expression in the call, the base as a local pointer / (u32)D_615000 + 0x1000 /
 * D_615000 + 0x1000, func_00102AB0 and func_00102F90 global instead of static.
 * Untried: a wrapper inline that takes (base, size) and calls func_00102AB0; the size
 * kept in a local that is used once more after the call.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00102A50/func_00102FF0.c -f func_00102FF0 --diff
 */
/* tu_00102A50: written from scratch as a staging file (batch 244). The file map's row
   tu_00102A50 (0x102A50-0x103060, 13 functions).

   The game's memory allocator. The free memory from the end of .bss (+ 0x1000) to the
   top of memory (func_00102F90's 0x1FFF000) is one arena with two heaps over it: heap 0
   (D_0043F4A0) hands out blocks from the bottom up, heap 1 (D_0043F4B4) from the top down;
   D_0043F4D8 says which heap func_00102D00 / func_00102D80 take from (func_00102FD0 sets
   it). The arena is a doubly linked list of blocks, each with a 0x10-byte header; a free
   block has data == 0. func_00102B50 marks the heaps' state (called by the CD / DMA set-up
   in tu_00106300_cdvd_dma).

   Data used:
     .sbss   0x39C400           the "arena made" flag D_0039C400 - extern
     .bss    0x43F4A0-0x43F4DC  the two heaps and the arena's words - extern
     D_615000                   the end of .bss (the linker's end symbol) */

#include "common.h"
#include "linkdata.h"   /* func_00102D00 / func_00102D80 / func_00102E90 / func_00102FD0 */

/* ---- types ---- */

/* a block header; the block's memory follows it */
typedef struct T102Blk {
    struct T102Blk *prev;   /* 0x00 the block below (heap 0) / above (heap 1) */
    struct T102Blk *next;   /* 0x04 */
    void *data;             /* 0x08 the user's pointer; 0 = free */
    u32 size;               /* 0x0C bytes, the header included */
} T102Blk; /* 0x10 */

/* a heap */
typedef struct {
    T102Blk *base;          /* 0x00 the arena's first block (heap 0) / last block (heap 1) */
    T102Blk *first;         /* 0x04 the first free block */
    T102Blk *last;          /* 0x08 the end of the used part */
    T102Blk *mfirst;        /* 0x0C first / last at the mark (func_00102B30) */
    T102Blk *mlast;         /* 0x10 */
} T102Heap; /* 0x14 */

/* the arena */
typedef struct {
    T102Heap h[2];          /* 0x00 heap 0 (bottom up), 0x14 heap 1 (top down; D_0043F4B4) */
    u32 size;               /* 0x28 (D_0043F4C8) the arena's size */
    u32 free;               /* 0x2C (D_0043F4CC) the free bytes */
    u32 msize;              /* 0x30 (D_0043F4D0) size at the mark */
    u32 mfree;              /* 0x34 (D_0043F4D4) free at the mark */
    int mode;               /* 0x38 (D_0043F4D8) the heap in use: 0 / 1 */
} T102Arena; /* 0x3C */

/* ---- data (all extern) ---- */

extern int D_0039C400;          /* .sbss 1 = the arena is made */
extern T102Arena D_0043F4A0;     /* .bss the two heaps and the arena's words */
extern u8 D_615000[];           /* the end of .bss */

/* ---- prototypes ---- */

void *func_0011E320(u32 size);  /* libc: malloc */
void func_0011E378(void *p);    /* libc: free */

//@ func_00102A50 0x102A50
static T102Heap *func_00102A50(void) {
    if (D_0043F4A0.mode == 0) {
        return &D_0043F4A0.h[0];
    }
    if (D_0043F4A0.mode == 1) {
        return &D_0043F4A0.h[1];
    }
    func_00102FD0(1);
    return func_00102A50();
}

//@ func_00102AB0 0x102AB0
static void func_00102AB0(T102Blk *base, u32 size) {
    T102Heap *const hb = &D_0043F4A0.h[1];
    T102Blk *top;
    u32 n;
    D_0043F4A0.h[0].base = base;
    top = (T102Blk *)((u8 *)base + ((size - 0x10) & ~0xF));
    n = size & 0xF;
    n = size - 0x20 - n;
    base->prev = top->prev = 0;
    base->next = top->next = 0;
    base->data = top->data = 0;
    base->size = top->size = n;
    D_0043F4A0.h[0].first = D_0043F4A0.h[0].last = base;
    D_0043F4A0.size = size;
    D_0043F4A0.free = n;
    hb->base = hb->first = hb->last = top;
}

//@ func_00102B30 0x102B30
static void func_00102B30(T102Heap *h) {
    h->mfirst = h->first;
    h->mlast = h->last;
}

//@ func_00102B50 0x102B50
void func_00102B50(void) {
    func_00102B30(&D_0043F4A0.h[0]);
    func_00102B30(&D_0043F4A0.h[1]);
    D_0043F4A0.msize = D_0043F4A0.size;
    D_0043F4A0.mfree = D_0043F4A0.free;
}

//@ func_00102BA0 0x102BA0
static T102Blk *func_00102BA0(u32 *size) {
    T102Heap *h = func_00102A50();
    T102Blk *b = h->first;
    T102Blk *n;
    T102Blk *l;
    do {
        if (b->data == 0) {
            if (*size < b->size) {
                if (D_0043F4A0.mode == 0) {
                    n = (T102Blk *)((u8 *)b + *size);
                } else {
                    n = (T102Blk *)((u8 *)b - *size);
                }
                n->size = b->size - *size;
                n->prev = b;
                n->next = b->next;
                n->data = 0;
                if (n->next) {
                    n->next->prev = n;
                }
                b->size = *size;
                b->next = n;
                b->data = D_0043F4A0.mode == 0 ? b + 1 : n + 1;
                if (h->first == b) {
                    h->first = n;
                }
                goto found;
            }
            if (*size == b->size) {
                b->size = *size;
                n = b->next;
                b->data = D_0043F4A0.mode == 0 ? b + 1 : n + 1;
                for (;;) {
                    if (n->data == 0) {
                        break;
                    }
                    n = n->next;
                }
                h->first = n;
                goto found;
            }
        }
        b = b->next;
    } while (b);
    return 0;
found:
    l = h->last;
    if (D_0043F4A0.mode == 0 ? l < n : n < l) {
        h->last = n;
    }
    return b;
}

//@ func_00102D00 0x102D00
void *func_00102D00(u32 size) {
    T102Blk *b;
    if (size == 0) {
        return 0;
    }
    size = (size + 0x2F) & ~0xF;
    if (D_0043F4A0.free < size) {
        return 0;
    }
    b = func_00102BA0(&size);
    if (b == 0) {
        return 0;
    }
    D_0043F4A0.free -= size;
    return b->data;
}

//@ func_00102D80 0x102D80
void *func_00102D80(u32 align, u32 size) {
    T102Blk *b;
    u32 p, r;
    if (size == 0) {
        return 0;
    }
    size += align - 1;
    size = (size + 0x2F) & ~0xF;
    if (D_0043F4A0.free < size) {
        return 0;
    }
    b = func_00102BA0(&size);
    if (b == 0) {
        return 0;
    }
    D_0043F4A0.free -= size;
    p = (u32)b->data;
    r = p % align;
    if (r) {
        r = align - r;
    }
    p += r;
    b->data = (void *)p;
    return (void *)p;
}

//@ func_00102E40 0x102E40
static void func_00102E40(T102Heap *h, T102Blk *b) {
    T102Blk *n = b->next;
    T102Blk *t;
    if (n && n->data == 0) {
        b->size += n->size;
        n->size = 0;
        n->prev = 0;
        t = n->next;
        b->next = t;
        if (t) {
            t->prev = b;
        } else {
            h->last = b;
        }
    }
}

//@ func_00102E90 0x102E90
void func_00102E90(void *p) {
    T102Heap *h;
    T102Blk *b, *pr, *t;
    u32 s;
    if (p == 0) {
        return;
    }
    h = func_00102A50();
    for (b = h->last->prev; ; b = b->prev) {
        if (p == b->data) {
            b->data = 0;
            break;
        }
    }
    if (h->last->prev == b) {
        h->last = b;
    }
    s = b->size;
    D_0043F4A0.free += s;
    pr = b->prev;
    if (pr && pr->data == 0) {
        pr->size += s;
        t = b->next;
        pr->next = t;
        if (t) {
            t->prev = pr;
        } else {
            h->last = pr;
        }
        b = pr;
    }
    func_00102E40(h, b);
    t = h->first;
    if (D_0043F4A0.mode == 0 ? b < t : t < b) {
        h->first = b;
    }
}

//@ func_00102F90 0x102F90
static u32 func_00102F90(void) {
    u32 n = 0x2000000 - ((u32)D_615000 + 0x1000);
    func_0011E378(func_0011E320(n - 0x10));
    return 0x1FFF000;
}

//@ func_00102FD0 0x102FD0
int func_00102FD0(int mode) {
    int old = D_0043F4A0.mode;
    if ((u32)mode < 2) {
        D_0043F4A0.mode = mode;
    }
    return old;
}

//@ func_00102FF0 0x102FF0
static void func_00102FF0(void) {
    int n;
    func_00102FD0(1);
    n = func_00102F90();
    n -= (u32)D_615000 + 0x1000;
    func_00102AB0((T102Blk *)((u32)D_615000 + 0x1000), n);
}
