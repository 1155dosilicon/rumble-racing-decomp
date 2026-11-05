typedef struct N { char p[0xc]; struct N *prev; char q[0xc]; int x1c, x20; } N;
extern N *D_001F0190;
int func_00127B50(N *n)
{
    N *p = D_001F0190;
    while (p != 0) {
        if (p->x1c == n->x1c && p->x20 == n->x20) {
            break;
        }
        p = p->prev;
    }
    return p != 0;
}
