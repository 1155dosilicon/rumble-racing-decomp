typedef struct B { struct B *next; int x4, x8, xC; } B;
extern B *D_001EFBB0;
extern B *D_001EFBA8, *D_001EFBAC;

static void func_001234C0(B *n)
{
    B *p;

    n->xC = 0;
    p = D_001EFBB0;
    if (p == 0) {
        D_001EFBB0 = n;
        return;
    }
    while (p->next != 0) {
        p = p->next;
    }
    p->next = n;
}

void func_00123B60(void)
{
    B *n = D_001EFBAC;
    B *p;
    D_001EFBAC = n->next;
    n->next = 0;
    n->x8 = 0;
    if (n->xC > 0) {
        p = D_001EFBA8;
        if (p == 0) {
            D_001EFBA8 = n;
            return;
        }
        while (p->next != 0) {
            p = p->next;
        }
        p->next = n;
    } else {
        func_001234C0(n);
    }
}

typedef struct { B *x0; } H;

void func_00125090(H *h)
{
    B *n = h->x0;
    B *p;
    n->xC--;
    p = D_001EFBA8;
    if (p != 0) { } else { return; }
    while ((n = p->next) != 0) {
        if (n->xC == 0) {
            p->next = n->next;
            n->next = 0;
            func_001234C0(n);
        } else {
            p = n;
        }
    }
    n = D_001EFBA8;
    if (n->xC == 0) {
        D_001EFBA8 = n->next;
        n->next = 0;
        func_001234C0(n);
    }
}
