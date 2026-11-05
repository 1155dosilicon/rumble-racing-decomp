extern char *func_00120E60(int, int, int); 
typedef struct N { struct N *a; struct N *b; char p[0x1838]; } N; typedef struct { N *t; int x4; N *h; int n; int x10; int x14; } O;
extern void func_001D6070(O *, N *);
void func_001D6080(O *o) {
  N *p; int i; N *q; int n;
  o->n = 40; o->t = (N *)func_00120E60(0x3CA00, 2, 0x10); o->x4 = 0; o->h = 0; p = o->t;
  for (i = 0; i < 40; i++) { p->a = p; p->b = p; if (o->h) { p->a = o->h; p->b = o->h->b; if (o->h->b) o->h->b->a = p; o->h->b = p; } o->h = p; p++; }
  o->x14 = 40; o->x10 = 0;
  q = o->h;
  for (n = o->x14; n > 0; n--) { func_001D6070(o, q); q = q->a; }
}
