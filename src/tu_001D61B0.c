typedef struct N { struct N *a; struct N *b; } N; typedef struct { N *t; N *f; N *h; int n; int x10; int x14; } O;
extern void func_00120330(void *, void *, int); extern void func_001D5AC0(char *);
static void func_001D61B0(char *p, int x) { *(int *)(p + 0x638) = x; *(int *)(p + 0x608) = x; }
static void func_001D6780(char *p) { p[0x610] = 0; p[0x611] = 0; }
char *func_001D6510(O *o, char *a) {
  N *n = o->h;
  if (n == n->a) { o->h = 0; } else { if (n == o->h) o->h = n->a; n->b->a = n->a; n->a->b = n->b; n->b = n; n->a = n; }
  o->x14--;
  if (o->f) { n->a = o->f; n->b = o->f->b; if (o->f->b) o->f->b->a = n; o->f->b = n; }
  o->f = n; o->x10++;
  func_00120330((char *)n + 8, a, 0x50);
  func_001D61B0((char *)n + 0x11F0, *(int *)(a + 0x48));
  func_001D6780((char *)n + 0x11F0);
  func_001D5AC0((char *)n + 0x60);
  return (char *)n;
}
