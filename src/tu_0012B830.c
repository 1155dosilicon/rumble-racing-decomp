typedef struct { char p[0x428]; float a, b; char q[8]; float c, e; } C;
void func_0012B810(int, int, int, int);
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_0012B830(C *c) { func_0012B810(F(c->c), F(c->e), F(c->a), F(c->b)); }
