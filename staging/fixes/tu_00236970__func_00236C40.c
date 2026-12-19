/* func_00236C40 (tu_00236970, 0xD0) - MATCH, batch 288 Part C (study): the entry pointer as a two-definition local e, e = s->c->f4; e += i * 16; before p = &s->n[i] (tools/regwhatif.py: the node IV s + i * 16 (r38) after the offset IV i * 16 (r39) - with e not forward-substituted the offset IV is made first). A single-definition e (block or function scope, before p) changes nothing; e = e + i * 16 matches too, every place of the declarations of e / p.  Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants staging/fixes/tu_00236970__func_00236C40.c */
//@ func_00236C40 0x236C40
//== fix
void func_00236C40(TuSet *s, XY8 *to) {
    if (s->ok == 0 && s->c != NULL) {
        u8 *e;
        u32 i;
        u32 n;
        TuNode **tail;
        
        
        tail = &s->head;
        n = s->c->f0->f1D;
        for (i = 0; i < n; i++) {
            TuNode *p;
            e = s->c->f4;
            e += i * 16;
            p = &s->n[i];
            func_00236AE0(p, e, to);
            *tail = p;
            tail = &p->next;
        }
        *tail = NULL;
        s->ok = 1;
    }
}
