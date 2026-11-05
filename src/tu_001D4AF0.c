typedef struct { float x, y, z, w; } V __attribute__((aligned(16)));
typedef struct { char p0[0x3C0]; V arr[24]; char p1[0x5D0-0x540]; V a; V b; } S;
inline void vsub(V *r, V *y, V *x) { asm { lqc2 vf9, 0(x); lqc2 vf10, 0(y); vsub.xyzw vf10, vf9, vf10; sqc2 vf10, 0(r) } }
inline void vadd(V *r, V *y, V *x) { asm { lqc2 vf9, 0(x); lqc2 vf10, 0(y); vadd.xyzw vf10, vf9, vf10; sqc2 vf10, 0(r) } }
inline void vmul(V *r, V *a, float f) { asm { .set noreorder; lqc2 vf9, 0(a); mfc1 t0, f; qmtc2.ni t0, vf11; vmulx.xyzw vf12, vf9, vf11x; sqc2 vf12, 0(r); .set reorder } }
inline void qcpy(int *d, int *s) { asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder } }
static void func_001D4AF0(S *p) {
  V step, value;
  V *q;
  int i;
  vsub(&step, &p->a, &p->b);
  vmul(&step, &step, 1.0f / 12.0f);
  q = p->arr;
  vadd(&value, &step, &p->a);
  for (i = 0; i < 12; i++) {
    qcpy((int *)q, (int *)&value);
    q++;
    qcpy((int *)q, (int *)&value);
    q++;
    vadd(&value, &step, &value);
  }
}
void func_001D4BA0(S *p, V *a, V *b) { qcpy((int *)&p->a, (int *)a); qcpy((int *)&p->b, (int *)b); func_001D4AF0(p); }
