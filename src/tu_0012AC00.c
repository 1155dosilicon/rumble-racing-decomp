typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
void func_0012AD80(N *); N *func_0012AD20(N *, N *);
inline unsigned char single(N *n) { return n->next == n; }
N *func_0012AC00(H *h) { N *n = h->pool; if (single(n)) return 0; h->pool = n->next; func_0012AD80(n); return n; }
