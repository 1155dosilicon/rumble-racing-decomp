typedef struct { short nc, nv; } C; typedef struct { char p[0x10]; int v; char q[0xc]; int f; } V;
typedef struct T { char p[0x10]; C *c; int *idx; struct T **kids; char q[0xc]; char *verts; } T;
void func_0012CEB0(T *t, int on) { int i; int *ix = t->idx; 
 if (t->c->nv) { for (i = 0; i < t->c->nv; i++) { V *v = (V *)(t->verts + *ix * 4); if (v->v != -1) { int f = v->f; v->f = on ? f | 0x10 : f & ~0x10; } ix++; } }
 for (i = 0; i < t->c->nc; i++) func_0012CEB0(t->kids[i], on); }
