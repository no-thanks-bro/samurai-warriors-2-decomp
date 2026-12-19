/* func_0020D840 (tu_0020A1F0, 0x50) - MATCH, batch 288 Part C (study): the parked best with vu0SubVector written as an asm statement whose operand list is (b, a, d) - T20A_SUBV(&d, &e->f20, &e->f14->f40) with "r"(b), "r"(a), "r"(d) - so &e->f20 and the e->f14 load come before &d (tools/regwhatif.py: an order question, the instructions in the original's order give every register). The asm text is vu0SubVector's; of the six operand orders only (b, a, d) matches ((d, b, a) / (b, d, a) keep 88.2%). The "not tried" lead of batch 126. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0020A1F0.c --variants staging/fixes/tu_0020A1F0__func_0020D840.c */
/* vu0SubVector(d, a, b) with the asm operands listed b, a, d (func_0020D840) */
#define T20A_SUBV(d, a, b) __asm__ __volatile__(VU0_NR \
        "lqc2 $vf1, 0x0(%1)\n" \
        "lqc2 $vf2, 0x0(%0)\n" \
        "vsub.xyzw $vf3, $vf1, $vf2\n" \
        "sqc2 $vf3, 0x0(%2)\n" \
        VU0_RE : : "r"(b), "r"(a), "r"(d) : "memory")
//@ func_0020D840 0x20D840
//== fix
void func_0020D840(T20AE *e, int k) {
    QVec d;
    T20A_SUBV(&d, &e->f20, &e->f14->f40);
    d.y = 0.0f;
    func_00150660(e->f14, &d, k);
}
