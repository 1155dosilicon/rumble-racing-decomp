typedef struct N { struct N *a; struct N *b; } N; typedef struct { N *t; N *f; N *h; int n; int x10; int x14; } O;
extern unsigned char func_001D5E30(O *, N *, char *, float);
void func_001D5F50(O *o, char *q, float x) {
  N *s = o->f; int i = o->x10; 
  for (; i > 0; i--) {
    unsigned char r = func_001D5E30(o, s, q, x); N *n = s;
    s = s->a;
    if (r) {
      if (n == s) { o->f = 0; } else { if (n == o->f) o->f = s; n->b->a = n->a; n->a->b = n->b; n->b = n; n->a = n; }
      o->x10--;
      if (o->h) { n->a = o->h; n->b = o->h->b; if (o->h->b) o->h->b->a = n; o->h->b = n; }
      o->h = n; o->x14++;
    }
  }
}
