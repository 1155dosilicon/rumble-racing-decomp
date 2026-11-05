extern char *func_00120E60(int, int, int);
typedef struct N { struct N *a; struct N *b; char p[0xB8]; } N; typedef struct { N *t; int x4; N *h; int n; int x10; int x14; } O;
void func_001D5960(O *o) {
  N *p; int i;
  o->n = 50; o->t = (N *)func_00120E60(0x2580, 2, 0x10); o->x4 = 0; o->h = 0; p = o->t;
  for (i = 0; i < 50; i++) { p->a = p; p->b = p; if (o->h) { p->a = o->h; p->b = o->h->b; if (o->h->b) o->h->b->a = p; o->h->b = p; } o->h = p; p++; }
  o->x14 = 50; o->x10 = 0;
}
