/* Unpacks an LZ file into a new buffer and returns the buffer.
   func_002A9360 (SceneTitle, 0x40): MATCH, study 328 Part D (was 33.3%).
   Needs the four fix files SceneTitle__func_002A8F10 / 9000 / 90F0 / 91E0 in the same step (static C above it:
   the buffer stays in v0 across func_002A92D0) and one EDIT OUTSIDE THE FUNCTION, the size word unsigned as
   the parameter of func_00102D80 (92.9% without it: the conversion changes the order of the arguments).
   Before check_fixes.py --apply:
     sed -i 's|^    int size;       /[*] 0x04 unpacked size|    u32 size;       /* 0x04 unpacked size|' src/SceneTitle.c
   The unit is all C with the five. */
//@ func_002A9360 0x2a9360
//== fix
void *func_002A9360(StLz *h)
{
    u8 *d = func_00102D80(0x10, h->size);

    func_002A92D0(h, d);
    return d;
}
