typedef struct N { struct N *next, *prev; int size, off; } N;
typedef struct { N *free, *used; int avail; N nodes[64]; N *pool; int base; } H;
N *func_0012AD20(N *, N *); void func_0012AD50(N *, N *); void func_0012AD80(N *); N *func_0012ADB0(N *, N *); N *func_0012AE00(N *, N *); N *func_0012AC00(H *); N *func_0012AC50(H *, N *, N *); void func_0012ABF0(H *, N *);
N *func_0012AE00(N *head, N *n) { N *p; if (!head) return n; p = head;
 do { if (n->off < p->off) { func_0012AD50(p, n); if (p == head) head = n; return head; } p = p->next; } while (p != head);
 func_0012AD50(p, n); return head; }
