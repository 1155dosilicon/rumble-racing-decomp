typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
N *func_0012AD20(N *, N *); void func_0012AD50(N *, N *); void func_0012AD80(N *); N *func_0012ADB0(N *, N *); N *func_0012AE00(N *, N *); N *func_0012AC00(H *); N *func_0012AC50(H *, N *, N *); void func_0012ABF0(H *, N *);
void func_0012AAF0(H *h, int ptr) { N *head = h->used; N *n = head; int off = ptr - h->base;
 do { if (n->off == off) { h->avail += n->size; h->used = func_0012ADB0(h->used, n); h->free = func_0012AE00(h->free, n); h->free = func_0012AC50(h, h->free, n); return; } n = n->next; } while (n != head); }
