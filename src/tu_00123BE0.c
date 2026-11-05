typedef struct N { struct N *next; int x4; } N;
extern void *D_001EFB98;
extern N *D_001EFB94;
N *func_00121730(void *);
void func_00123BE0(int a)
{
        N *p;
    N *n = func_00121730(D_001EFB98);
    if (n != 0) {
        n->next = 0;
        n->x4 = a;
        p = D_001EFB94;
        if (p == 0) {
            D_001EFB94 = n;
            return;
        }
        while (p->next != 0) {
            p = p->next;
        }
        p->next = n;
    }
}
