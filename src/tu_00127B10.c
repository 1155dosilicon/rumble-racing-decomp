typedef struct N { int x0, x4, x8; struct N *prev, *next; } N;
extern N *D_001F018C, *D_001F0190;
void func_00127B10(N *n)
{
    n->prev = 0;
    n->next = 0;
    if (D_001F018C != 0) {
        n->next = D_001F018C;
        D_001F018C->prev = n;
        D_001F018C = n;
    } else {
        D_001F018C = n;
        D_001F0190 = n;
    }
}
