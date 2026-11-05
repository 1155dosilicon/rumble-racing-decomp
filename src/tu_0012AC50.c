typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
N *func_0012AD20(N *, N *); void func_0012AD50(N *, N *); void func_0012AD80(N *); N *func_0012ADB0(N *, N *); N *func_0012AE00(N *, N *); N *func_0012AC00(H *); N *func_0012AC50(H *, N *, N *); void func_0012ABF0(H *, N *);
N *func_0012AC50(H *h, N *list, N *n) { N *p = n->prev; N *q; int i;
 for (i = 0; i < 2; i++) { if (list->next == list) return list; q = p->next; if (q->off == p->off + p->size) { p->size += q->size; list = func_0012ADB0(list, q); func_0012ABF0(h, q); } else p = q; }
 return list; }
