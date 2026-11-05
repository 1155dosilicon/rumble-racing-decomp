typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
void func_0012AD80(N *); N *func_0012AD20(N *, N *);
int func_0012AB90(H *h) { N *p, *best, *f; if (!h->avail) return 0; f = h->free; best = f; p = f;
 do { if (p->size > best->size) best = p; p = p->next; } while (p != f); return best->size; }
void func_0012ABF0(H *h, N *n) { func_0012AD20(h->pool, n); }
