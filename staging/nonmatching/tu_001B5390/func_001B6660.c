/* func_001B6660 (0x1B6660, 0x1A4) -- PARKED, batch 192: best 93.3% (7 bad, 104 insns, orig 105).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001B5390.c --variants staging/nonmatching/tu_001B5390/func_001B6660.c --short
   Diff class: scheduling (delay slot) - the only miss.
   Opens window i (st = 1, the pad k): the open time per slot (1, 10 / 20 by the slot-2 style,
   10); slot 3 also starts sound 0xC (func_00244890) and, unless the layout flag D_004E5BD8 is 1,
   puts the window under the mini map: y = 0x98 when the map is small (bit 3 of D_0058DE23),
   else 32 + max(100, map height f24C) (MiniMap.c's map block D_0058DBA0).
   What decided the shape: the map y as an inline taking &e->y (with the NULL test the original
   keeps: `addiu v1, s0, 4; beqz v1`), max.s from a one-instruction asm (t1b5_fmax, as SceneTitle's
   st_fmax): 81.7% -> 93.3%.
   Residual: slot 3's `e->time = 0` - the original keeps `sb zero, 0x122(s0)` right after the
   jal and leaves `beq a0, v1; nop` on the flag test; ours fills that delay slot with the store
   (one instruction less, so every later branch offset is one off).
   Tried (7 runs + the pragma sweep): the store volatile (`*(volatile u8 *)&e->time`, a volatile
   T1B5Ent view), the flag read `*D_004E5BD8` / through a local pointer / an s8 view / volatile,
   the test inside the inline, `if (flag == 1) break;`, `W.e[i].time` (80.7%), `&W.e[i].y`
   (67.5%); the 57 settings of tools/pragma_variants.py (none better; schedule off 53.8%).
   Same class as SceneCharaSel 0x2AD970 (guide "Scheduling order of independent chains": the
   original `beq; nop`, ours fills the slot - not solved).
   Next: a different statement between the call and the store (e.g. the flag read into a local
   that is defined twice), or the slot-3 block as its own inline. */
//@ func_001B6660 0x1b6660
static inline f32 t1b5_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline void t1b5_mapy(int *y) {
    T1B5Mn *m = (T1B5Mn *)D_0058DBA0;
    if (y != NULL) {
        if (((T1B5MnFl *)&D_0058DE23)->b3) {
            *y = 0x98;
        } else {
            *y = 32.0f + t1b5_fmax(100.0f, m->f24C);
        }
    }
}
//== best
void func_001B6660(int i, int k) {
    T1B5Ent *e = &W.e[i];
    switch (i) {
    case 0:
    case 1:
        e->time = 1;
        break;
    case 2:
        if (t1b5_sub(i)->f1 == 0) {
            e->time = 10;
        } else {
            e->time = 20;
        }
        break;
    case 3:
        func_00244890(0xC, 0, 0, 0x3FFF, 0x1000);
        e->time = 0;        if (D_004E5BD8[0] != 1) {
            t1b5_mapy(&e->y);
        }        break;
    case 4:
        e->time = 10;
        break;
    }
    e->st = 1;
    e->pad = k;
}
