typedef int V[4];
typedef struct { char p[0x60]; V a; V b; float x80, x84, x88, x8C; char q[4]; float x94, x98, x9C; } A;
extern void func_00120330(void *, void *, int); extern int func_001D7650(char *); extern void func_001D5A50(char *); extern char *func_001D5A80(char *);
inline void vsub(V *r, V *y, V *x) { asm { lqc2 vf9, 0(x); lqc2 vf10, 0(y); vsub.xyzw vf10, vf9, vf10; sqc2 vf10, 0(r) } }
inline void vmul(V *r, V *a, float f) { asm { .set noreorder; lqc2 vf9, 0(a); mfc1 t0, f; qmtc2.ni t0, vf11; vmulx.xyzw vf12, vf9, vf11x; .set reorder; sqc2 vf12, 0(r) } }
void func_001D6600(char *o, A *a) {
  char *r; float f;
  if (func_001D7650(o) == 20) func_001D5A50(o + 0x60);
  r = func_001D5A80(o + 0x60);
  func_00120330(r, a, 0xB0);
  *(int *)(r + 0xD0) = 0; *(int *)(r + 0xCC) = 0;
  f = 1.0f / a->x9C;
  *(float *)(r + 0xC8) = f * (a->x98 - a->x94);
  *(float *)(r + 0xC0) = f * (a->x88 - a->x80);
  *(float *)(r + 0xC4) = f * (a->x8C - a->x84);
  vsub((V *)(r + 0xB0), &a->a, &a->b);
  vmul((V *)(r + 0xB0), (V *)(r + 0xB0), f);
}
