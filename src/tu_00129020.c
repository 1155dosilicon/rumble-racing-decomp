typedef struct { char p[0x18ad0]; int f; char q[0x1c]; void *m; } A; typedef struct { char p[0x414]; } T;
extern T D_001FD0B0[]; void func_00121230(void *); void func_0012AAF0(void *, int);
void func_00129020(A *a) { if (a->m) { func_00121230(a->m); a->m = 0; } }
void func_00129070(A *a) { int f = a->f; func_0012AAF0(&D_001FD0B0[(f >> 16) & 3], f & 0xFFFCFFFF); func_00129020(a); func_00121230(a); }
