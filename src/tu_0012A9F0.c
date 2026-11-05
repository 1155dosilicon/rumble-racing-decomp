typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
N *func_0012AD20(N *, N *); void func_0012AD50(N *, N *); void func_0012AD80(N *); N *func_0012ADB0(N *, N *); N *func_0012AE00(N *, N *); N *func_0012AC00(H *); N *func_0012AC50(H *, N *, N *); void func_0012ABF0(H *, N *);
int func_0012A9F0(H *h, int size) { N *f = h->free; N *best = f; N *p = f; N *n;
 do { if (p->size == size) { best = p; break; } if (best->size < p->size) best = p; p = p->next; } while (p != f);
 if (best->size == size) { h->free = func_0012ADB0(f, best); n = best; } else { n = func_0012AC00(h); n->size = size; n->off = best->off; best->size -= size; best->off += size; }
 h->used = func_0012AE00(h->used, n); h->avail -= size; return n->off + h->base; }
