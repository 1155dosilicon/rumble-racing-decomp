typedef struct { int k; int v; } K;
typedef struct { char pad[0x44C]; int n; K *tab; } G;
extern G *D_001F28FC;
int func_001A75A0(int key)
{
    int idx;
    int step;
    int n;
    G *g;
    K *t;
    K *e;
    g = D_001F28FC;
    n = g->n;
    if (key < 0) key = 0;
    step = n / 2;
    idx = step;
    t = g->tab;
    do {
        e = &t[idx];
        if (key == e->k) return e->v;
        step /= 2;
        if (step <= 0) step = 1;
        if (key < g->tab[idx].k) idx -= step; else idx += step;
    } while (idx < n);
    return 0;
}
