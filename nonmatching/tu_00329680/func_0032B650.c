/* func_0032B650 (0x32B650, 0x12C0) -- PARKED, batch 209: best 99.9% (1 bad, 1200 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants nonmatching/tu_00329680/func_0032B650.c --short
   Event 9 (message 48): the toll of the square under the camera. Step 1 asks func_0028A2D0(j)
   for squares (none: message 84, out); 2 the player (or the computer, func_0033E530) picks one
   with the cursor; 3 a square of kind 1 / 2 owned by another player (not price-locked, f4.b2)
   whose doubled price the player can pay: the format message 36 with the amount; 4 yes / no;
   5 the player pays 2 * price (clamped), the owner (if any) gets it, func_00289350; 6..8 the
   wait and the moves (func_00280960 / func_00280520); 9 the human player's yes / no again.
   Diff class: the operand order of one `addu`: step 5's first payment, the original adds
   `addu v1, v1(-price * 2), v0(money)`, ours `addu v1, v0, v1` in every source order.
   What decided the shape (12 runs, 70.3% -> 99.9%): the pad read (t329_trig) inside each of
   cases 2 / 3 / 4 / 9 (+150 insns, 88.0%); the bit stores of D_005C1815 before the store of
   D_005BE131 in the three blocks (perms, 92.5%); func_0028A2D0(j, NULL); D_005C1288 as an
   incomplete u8 array with the assignment in the test (`if ((D_005C1288[0] = f(j)) >= 0x50)`:
   the original compares the stored value); the money test as `(u32)(price * 2) <= (u32)money`
   (a branch compare `sltu at`); case 10 with b5 cleared before the step store; in step 5 the
   owner block re-reads the square index (`(volatile int *)D_005C1570`), indexes with
   `(T329E)` / `(u32)` so the addresses are not shared, stores the owner through
   `T329_GX->turn.f0E` (a store into D_005BE140's block: the owner is read again after it) and
   doubles the price as `q->price << 1` (that fixed this block's `addu` order; `* 2` puts money
   first).
   Next: the first payment's doubling as a shift too (`(-price << 1) + money` alone was worse
   in run 12 - try `money + (-price << 1)`, `-(price << 1)`, or the payment through
   T329_GX), then MATCH. */
//@ func_0032B650 0x32b650
//== best
int func_0028A2D0(int j, int *sq);
u8 func_0033E530(int j);
void func_00289350(int sq, int j, int a2);
extern u8 D_005BE12C[];
extern u8 D_005C1288[];
int func_0032B650(int j) {
    char buf[0x100];
    char msg[0x100];
    QVec v;
    int trig;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 48);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                if (func_0028A2D0(j, NULL) > 0) {
                    D_005C1815[0].b5 = 0;
                    func_00120C98(D_005C1610, D_00396420[49]);
                    D_005C1815[0].b4 = 1;
                    D_005C1815[0].b3 = 1;
                    D_005BE131[0]++;
                    if (!T329_GAME->pl[j].f2C.b1) {
                        D_005BE128[0] = 0xB4;
                        D_005C1288[0] = 0x50;
                    }
                } else {
                    func_00120C98(D_005C1610, D_00396420[84]);
                    D_005C1815[0].b5 = 1;
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0] = 10;
                }
            }
        }
        break;
    case 2:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0x5A) {
                    if ((D_005C1288[0] = func_0033E530(j)) >= 0x50) {
                        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        D_005C1815[0].b4 = 0;
                    }
                }
                if (D_005BE128[0] == 0) {
                    trig |= 0x40;
                }
            }
        }
        if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        } else if (trig & 0x40) {
            if (!D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0] = 20;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 0x28;
                if (!T329_GAME->pl[j].f2C.b1) {
                    if (D_005C1288[0] < 0x50) {
                        D_005C1570[0] = D_005C1288[0];
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                }
                D_005BE131[0]++;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 3:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    trig |= 0x40;
                }
            }
        }
        if (trig & 0x40) {
            if ((u32)(t329_cell(D_005C1570[0])->kind - 1) < 2) {
                if ((u32)(T329_GAME->sq[D_005C1570[0]].price * 2) <= (u32)T329_GAME->pl[j].money && j != T329_GAME->sq[D_005C1570[0]].owner && !T329_GAME->sq[D_005C1570[0]].f4.b2) {
                    func_00120C98(buf, D_00396420[36]);
                    func_00120820((u8 *)msg, buf, T329_GAME->sq[D_005C1570[0]].price * 2);
                    func_00120C98(D_005C1610, msg);
                    D_005C1815[0].b4 = 1;
                    D_005C1815[0].b3 = 1;
                    if (!T329_GAME->pl[j].f2C.b1) {
                        D_005BE128[0] = 0xB4;
                        D_005C1815[0].b4 = 1;
                    }
                    D_005BE131[0]++;
                }
            }
        } else if (trig & 0x10) {
            func_00120C98(D_005C1610, D_00396420[50]);
            D_005C1815[0].b4 = 1;
            D_005C1815[0].b3 = 1;
            D_005BE131[0] = 9;
        } else {
            func_0027C110(0);
        }
        break;
    case 4:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    trig |= 0x40;
                }
            }
        }
        if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        } else if (trig & 0x40) {
            if (!D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0] = 3;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 0xB4;
                D_005BE131[0]++;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 5:
        {
            int m = -T329_GAME->sq[D_005C1570[0]].price * 2 + T329_GAME->pl[j].money;
            T329_GAME->pl[j].money = T329_CLAMP(m);
        }
        if (T329_GAME->sq[(u32)D_005C1570[0]].owner < 4) {
            T329Sq *q = &T329_GAME->sq[(T329E)((volatile int *)D_005C1570)[0]];
            int m;
            T329_GX->turn.f0E = q->owner;
            m = (q->price << 1) + T329_GAME->pl[q->owner].money;
            T329_GAME->pl[q->owner].money = T329_CLAMP(m);
        } else {
            T329_GX->turn.f0E = 4;
        }
        func_00289350(D_005C1570[0], j, 1);
        D_005BE12C[0] = 0;
        D_005BE128[0] = 0x28;
        D_005BE131[0]++;
        break;
    case 6:
        D_005BE128[0] -= T329_MIN(D_005BE128[0], 1);
        if (D_005BE128[0] == 0) {
            if (D_005C1288[0] < 4) {
                D_005BE131[0]++;
            } else {
                D_005BE131[0] = 8;
            }
        }
        break;
    case 7:
        if (func_00280960(D_005C1570[0], D_005C1288[0], 0)) {
            D_005BE131[0]++;
        }
        break;
    case 8:
        if (func_00280520(D_005C1570[0], j, NULL, 0)) {
            D_005BE131[0] = 20;
        }
        break;
    case 9:
        trig = t329_trig(T329_CUR);
        if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        } else if (trig & 0x40) {
            if (D_005C1815[0].b4) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0] = 20;
            } else {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0] = 3;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 10:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 20;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 20) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
