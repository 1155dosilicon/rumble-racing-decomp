typedef struct N { char p[0x1320]; struct N *next; struct N *prev; int x1328; struct N **head; } N;
typedef struct { N n[30]; N *a; N *b; N *cur; int count; int tail; int headi; } P;
extern N **D_001EDB2C; 
static void func_001CF610(P *p) {
  N *n = &p->n[p->tail];
  if (n == n->next) { *n->head = 0; }
  else {
    if (n == *n->head) *n->head = n->next;
    n->prev->next = n->next; n->next->prev = n->prev; n->prev = n; n->next = n;
  }
  p->tail++; if (p->tail == 30) p->tail = 0; p->count--;
}
static N *func_001CF6E0(P *p) {
  N *n;
  if (p->count == 29) func_001CF610(p);
  n = &p->n[p->headi]; p->headi++; if (p->headi == 30) p->headi = 0; p->count++;
  n->prev = n; n->next = n; n->x1328 = 0; return n;
}
static void func_001CF7A0(P *p) { p->cur = func_001CF6E0(p); }
void func_001CF910(P *p, int i) {
  N **h = &D_001EDB2C[i]; N *c = p->cur; 
  c->head = h;
  if (*h) { c->next = *h; c->prev = (*h)->prev; if ((*h)->prev) (*h)->prev->next = c; (*h)->prev = c; }
  *h = c; func_001CF7A0(p);
}
extern char *func_00120E60(int, int, int); extern void func_001209B0(void *, int, int);
P *func_001CFD00(void) {
  P *p = (P *)func_00120E60(0x23FC0, 2, 0x10); N *n; int i; 
  p->a = (N *)p; p->b = (N *)p;
  if (D_001EDB2C[0xFB]) {
    p->a = D_001EDB2C[0xFB]; p->b = ((P *)D_001EDB2C[0xFB])->b;
    if (((P *)D_001EDB2C[0xFB])->b) ((P *)((P *)D_001EDB2C[0xFB])->b)->a = (N *)p;
    ((P *)D_001EDB2C[0xFB])->b = (N *)p;
  }
  D_001EDB2C[0xFB] = (N *)p;
  p->count = 0; p->headi = 0; p->tail = 0;
  n = p->n;
  for (i = 0; i < 30; i++) { func_001209B0(n, 0, 0x60); n++; }
  func_001CF7A0(p);
  return p;
}
