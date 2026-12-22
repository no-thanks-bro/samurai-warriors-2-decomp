/* func_001EB700 (StateConfig) - MATCH (study 318 Part G).
 * What it is: the option screen's input step, the cursor over the five rows, the on / off rows and the leave / cancel keys.
 * What made it match: the two screen-position bytes stored as members of the settings block (D_004E18F0.pad[3] / pad[4],
 * as tu_001A1EB0.c func_001A6E30 does), not through their own volatile symbols, with p->fC in a local first.
 */

//@ func_001EB700 0x1EB700
//== fix
void func_001EB700(void)
{
    int t = pad_trig();
    int r = pad_rep();
    CfgOpt *const p = (CfgOpt *)&D_00582950;

    if (D_00582A3C[0]) {
        if (++D_00582A28[0] > 0xF) {
            func_001EADA0(1);
            D_00582A28[0] = 0;
            D_00582A3C[0] = 0;
        }
        return;
    }
    if (t & 0x40) {
        switch (D_00582A2B[0] + 0xD) {
        case 0x10:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(8);
            break;
        case 0x11:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(1);
            func_001EA670(p);
            break;
        }
    } else if (t & 0x10) {
        int x;

        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (func_001EA7C0(p)) {
            D_00582A28[0] = 0;
            D_00582A3C[0] = 1;
        } else {
            D_00582A28[0] = 0xF;
            D_00582A3C[0] = 1;
        }
        func_001EACF0();
        x = p->fC;
        D_004E18F0.pad[3] = p->f8;
        D_004E18F0.pad[4] = x;
        func_00100EA0(&p->f8, &p->fC);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2B[0] = (D_00582A2B[0] + 4) % 5;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2B[0] = (D_00582A2B[0] + 1) % 5;
    } else if (r & 0x8000) {
        switch (D_00582A2B[0] + 0xD) {
        case 0xD:
            if (p->f10 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f10 = 0;
            }
            break;
        case 0xE:
            if (p->f11 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f11 = 0;
            }
            break;
        case 0xF:
            if (p->f12 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f12 = 0;
            }
            break;
        case 0x10:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A2B[0] + 0xD) {
        case 0xD:
            if (p->f10 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f10 = 1;
            }
            break;
        case 0xE:
            if (p->f11 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f11 = 1;
            }
            break;
        case 0xF:
            if (p->f12 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f12 = 1;
            }
            break;
        case 0x10:
            break;
        }
    }
}
