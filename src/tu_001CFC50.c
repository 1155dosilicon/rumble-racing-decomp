typedef struct P { char p[0x23FA0]; struct P *a; struct P *b; } P;
extern P **D_001EDB2C; extern void func_00121230(P *);
void func_001CFC50(P *p) {
  if (p == p->a) { D_001EDB2C[0xFB] = 0; }
  else { if (p == D_001EDB2C[0xFB]) D_001EDB2C[0xFB] = p->a; p->b->a = p->a; p->a->b = p->b; p->b = p; p->a = p; }
  func_00121230(p);
}
