typedef struct N { char p[0x1320]; struct N *next; struct N *prev; int x1328; struct N **head; } N;
typedef struct Pl { N n[30]; struct Pl *a; struct Pl *b; N *cur; } Pl;
typedef struct { int x0; unsigned char f; char p[3]; } E; typedef struct { E e[0x101]; int x; int n; } T;
extern N **D_001EDB2C; extern void func_001CF0F0(int); extern void func_0012C290(N *, int); extern void func_0012C340(N *, int); extern void func_001CF540(int);
void func_001CF7D0(T *t, int a) {
  int i; N **h; N *n; Pl *q; N *c;
  func_001CF0F0(a);
  for (i = 0; i < t->n; i++) {
    if (t->e[i].f & 1) {
      h = &D_001EDB2C[i]; n = *h;
      if (n) do { if (n->x1328) func_0012C290(n, n->x1328 + 6); n = n->next; } while (n != *h);
    }
  }
  q = (Pl *)D_001EDB2C[0xFB];
  if (q) do { c = q->cur; if (c->x1328) func_0012C340(c, c->x1328 + 6); q = q->a; } while (q != (Pl *)D_001EDB2C[0xFB]);
  func_001CF540(a);
}
