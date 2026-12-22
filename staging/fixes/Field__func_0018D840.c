/* What it is: empties the node list: all 0x40 nodes free, linked one after the other, the hash chains cut.
 * func_0018D840 (Field, 0xA0): MATCH (batch 330 Part E; was 86.8% with a pragma).
 * What made it match: `id++` between the two stores of the loop; a plain `while (--n > 0)`, no pragma.
 * No edit outside the function needed. */
//@ func_0018D840 0x18d840
//== fix
void func_0018D840(StageHdr *h)
{
    u8 id;
    u8 n;
    FldNode *p;
    func_00118BC0(h->f100, 0x800);
    func_00118950(h->f104, 0x57, 0xFF);
    h->f108 = 0;
    h->f109 = 0x3F;
    p = h->f100;
    p->f4 = &h->f108;
    n = 0x40;
    id = 1;
    while (--n > 0) {
        FldNode *q = p + 1;
        p->fD = id;
        id++;               /* before the next store: decides the loop's instruction order */
        q->f4 = &p->fD;
        p = q;
    }
    p->fD = 0xFF;
}
