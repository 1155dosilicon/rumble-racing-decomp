typedef struct { float x, y, z, w; } V4;
typedef struct { int x0; unsigned x4; float x8, xc; float a, b, c, d; float x20, x24, x28, x2c; float s[4]; float e[4]; float t[4]; float x60, x64, x68, x6c; float r[4]; } T;
extern T D_001E0420[]; extern int D_001EA2F4;
void func_0012ECF0(void);
inline void vmul(float *b, float *a) { asm { .set noreorder; lqc2 vf9, 0(a); lqc2 vf10, 0(b); vmul.xyzw vf10, vf9, vf10; sqc2 vf10, 0(b); .set reorder } }
static void func_0012F310(T *t) { float v[4]; v[0] = 255.0f; v[1] = 255.0f; v[2] = 255.0f; v[3] = 255.0f; vmul(t->e, v); vmul(t->s, v);
 t->x4 |= 0x80000000; t->x64 = 2.0115292f * t->x8; t->x60 = 0.0f; t->x68 = 0.0f; t->x6c = 0.0f; if (t->x8 != 0.0f) t->x4 |= 0x40000000;
 if (t->t[0] > 0.0f) t->r[0] = (t->e[0] - t->s[0]) / t->t[0]; else t->r[0] = 0.0f;
 if (t->t[1] > 0.0f) t->r[1] = (t->e[1] - t->s[1]) / t->t[1]; else t->r[1] = 0.0f;
 if (t->t[2] > 0.0f) t->r[2] = (t->e[2] - t->s[2]) / t->t[2]; else t->r[2] = 0.0f;
 if (t->t[3] > 0.0f) t->r[3] = (t->e[3] - t->s[3]) / t->t[3]; else t->r[3] = 0.0f;
}
void func_0012F4C0(void) { T *t; int i; func_0012ECF0(); t = D_001E0420; for (i = 0; i < D_001EA2F4; i++) { if (!(t->x4 & 0x80000000)) func_0012F310(t); t++; } }
