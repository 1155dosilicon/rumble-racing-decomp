typedef struct { char p[0x14]; int a, b, c; float d, e; float f[3]; int x34, x38; float x3c, x40; float m[12]; } Rr;
typedef struct { int a; int b; float c, e; float f[3]; float g, h, i, j; int pad; float m[12]; char z[0x20]; } T;
typedef struct { int a; char p[0x1c]; int x20, x24; } P;
extern T D_001E0420[]; extern unsigned char D_001F21BF; extern unsigned char D_00228880[];
void func_00121230(void *); char *func_00127D30(int, int, int, int);
void func_0012F530(P *p) { Rr *r = (Rr *)(func_00127D30(p->a, p->x24, 0x74414354, p->x20) - 4);
 if (!D_001F21BF || !(r->c & 0x4000)) { if (D_00228880[0] == 1) { T *t = &D_001E0420[r->a]; t->a = r->b; t->b = r->c; t->c = r->d; t->e = r->e;
  t->f[0] = 0.0009765625f * (64.0f * r->f[0]); t->f[1] = 0.0009765625f * (64.0f * r->f[1]); t->f[2] = 0.0009765625f * (64.0f * r->f[2]);
  t->g = (3.1415927f * (float)r->x34) / 2048.0f; t->h = (3.1415927f * (float)r->x38) / 2048.0f;
  t->i = r->x3c; t->j = r->x40; t->m[0] = r->m[0]; t->m[1] = r->m[1]; t->m[2] = r->m[2]; t->m[3] = r->m[3]; t->m[4] = r->m[4]; t->m[5] = r->m[5]; t->m[6] = r->m[6]; t->m[7] = r->m[7]; t->m[8] = r->m[8]; t->m[9] = r->m[9]; t->m[10] = r->m[10]; t->m[11] = r->m[11]; } }
 func_00121230(p); }
