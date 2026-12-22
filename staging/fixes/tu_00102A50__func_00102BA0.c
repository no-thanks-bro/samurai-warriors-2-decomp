/* Takes the first free block that holds *size bytes: splits a larger one, or takes one of the exact size whole.
 * func_00102BA0 (0x102BA0, 0x160, tu_00102A50) - MATCH, batch 332 Part I (was 94.3%, batch 244).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00102A50__func_00102BA0.c
 * What made it: the loop is `for (b = h->first; ; b = b->next)` and its body ends with
 * `if (b->next == 0) return 0;`. The step block goes away late, but the label after it keeps the
 * padding nop of a label that follows loop code. No edit outside the function. */
//@ func_00102BA0 0x102BA0
//== fix
static T102Blk *func_00102BA0(u32 *size) {
    T102Heap *h = func_00102A50();
    T102Blk *b;
    T102Blk *n;
    T102Blk *l;
    for (b = h->first; ; b = b->next) {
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
                break;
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
                break;
            }
        }
        if (b->next == 0) {
            return 0;
        }
    }
    l = h->last;
    if (D_0043F4A0.mode == 0 ? l < n : n < l) {
        h->last = n;
    }
    return b;
}
