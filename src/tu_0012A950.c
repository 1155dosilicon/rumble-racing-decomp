typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
N *func_0012AD20(N *, N *); void func_0012AD50(N *, N *); void func_0012AD80(N *); N *func_0012ADB0(N *, N *); N *func_0012AE00(N *, N *); N *func_0012AC00(H *); N *func_0012AC50(H *, N *, N *); void func_0012ABF0(H *, N *);
void func_0012A950(H *h, int size, int base) { int i; N *n; h->base = base; h->avail = size - base; h->pool = h->nodes; h->nodes[0].next = h->nodes; h->nodes[0].prev = h->nodes;
 for (i = 1; i < 64; i++) func_0012AD20(h->pool, &h->nodes[i]);
 h->used = 0; n = func_0012AC00(h); n->size = h->avail; n->off = 0; h->free = n; }
void func_0012A9E0(void) { }
