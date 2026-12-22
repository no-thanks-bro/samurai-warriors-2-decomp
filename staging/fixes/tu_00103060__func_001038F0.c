/* The pads' frame update: the libpad state machine of each pad, the read, the button words, the vibration, the soft-reset test.
   func_001038F0 (0x4E0, tu_00103060) - MATCH 312/312, batch 326 Part H (was 87.8%, two s-registers).
   What made it match: the walking pointer q is the one that reads the flags (fl, ok, the mode byte), and the
   rest goes through D_0043FA00[k] (the compiler's own pointer, a copy of q); the port and the slot written as
   k / 4 and k % 4 in each call; q++ before k++.
   Outside the function: three inlines above it that take the record (below). t103_mode and t103_analog (by index)
   have no user left in the unit and can go. */
/* t103_ok, t103_mode and t103_analog by the record */
static inline int t103_okp(T103Pad *q) {
    if (q->fl.open) {
        return q->ok == 1;
    }
    return 0;
}

static inline u8 t103_modep(T103Pad *q) {
    if (q->fl.open) {
        return q->rd[1];
    }
    return 0;
}

static inline int t103_analogp(T103Pad *q) {
    u8 m;
    if (!q->fl.open) {
        return 0;
    }
    m = t103_modep(q);
    if (m == 0x73 || m == 0x73 || m == 0x79) {
        return 1;
    }
    return 0;
}

//@ func_001038F0 0x1038F0
//== fix
void func_001038F0(void) {
    int k;
    int req;
    T103Pad *q;
    int r;
    q = D_0043FA00;
    for (k = 0; k < 5; q++, k++) {
        if (!q->fl.open) {
            continue;
        }
        q->ok = 0;
        r = func_001700F0(k / 4, k % 4);
        D_0043FA00[k].state = r;
        if (r == 1 || r == 5) {
            continue;
        }
        if (r == 0 || r == 7) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        if (D_0043FA00[k].phase != 4) {
            req = func_00170258(k / 4, k % 4);
            if (req == 2) {
                continue;
            }
        }
        if (q->fl.lock != 1) {
            if (D_0043FA00[k].phase == 4) {
                if (func_00170650(k / 4, k % 4, 1, 3) == 1) {
                    D_0043FA00[k].phase = 0;
                }
                continue;
            }
            if (D_0043FA00[k].phase == 0) {
                if (req == 1) {
                    if (func_00170650(k / 4, k % 4, 1, 3) == 1) {
                        D_0043FA00[k].phase = 0;
                    }
                    continue;
                }
                q->fl.lock = 1;
                D_0043FA00[k].phase = 4;
            }
        }
        if (q->fl.pchk != 1) {
            if (func_00170A08(k / 4, k % 4) == 1) {
                if (D_0043FA00[k].phase == 4) {
                    if (func_00170A88(k / 4, k % 4) == 1) {
                        D_0043FA00[k].phase = 2;
                    }
                    continue;
                }
                if (D_0043FA00[k].phase == 2) {
                    if (req == 1) {
                        if (func_00170A88(k / 4, k % 4) == 1) {
                            D_0043FA00[k].phase = 2;
                        }
                        continue;
                    }
                    if (t103_okp(q)) {
                        q->fl.press = 1;
                    }
                    D_0043FA00[k].phase = 4;
                }
            } else {
                if (t103_okp(q)) {
                    q->fl.press = 0;
                }
            }
            q->fl.pchk = 1;
        }
        if (q->fl.vib == 1 && q->fl.achk != 1) {
            if (D_0043FA00[k].phase == 4) {
                if (func_001707D0(k / 4, k % 4, D_0043FA00[k].align) == 1) {
                    D_0043FA00[k].phase = 1;
                }
                continue;
            }
            if (D_0043FA00[k].phase == 1) {
                if (req == 1) {
                    if (func_001707D0(k / 4, k % 4, D_0043FA00[k].align) == 1) {
                        D_0043FA00[k].phase = 1;
                    }
                    continue;
                }
                q->fl.achk = 1;
                D_0043FA00[k].phase = 4;
            }
        }
        if (func_00170078(k / 4, k % 4, D_0043FA00[k].rd) != 0x20) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        if (!t103_analogp(q)) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        func_00103430(&D_0043FA00[k]);
        if (func_00103060(k) == 0) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        q->ok = 1;
    }
    func_00103820();
}
