typedef struct { char p[0x400]; int q[12][4]; char p2[0x600-0x4c0]; unsigned long long f; } K; extern K *D_001E9BA0;
typedef struct { char p[0x4f0]; int a[6][4]; int b[6][4]; } M;
inline void qcpy(int *d, int *s) { asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder } }
void func_0012DDA0(M *m) { qcpy(D_001E9BA0->q[0], m->a[0]); qcpy(D_001E9BA0->q[1], m->b[0]); qcpy(D_001E9BA0->q[2], m->a[1]); qcpy(D_001E9BA0->q[3], m->b[1]); qcpy(D_001E9BA0->q[4], m->a[2]); qcpy(D_001E9BA0->q[5], m->b[2]); qcpy(D_001E9BA0->q[6], m->a[3]); qcpy(D_001E9BA0->q[7], m->b[3]); qcpy(D_001E9BA0->q[8], m->a[4]); qcpy(D_001E9BA0->q[9], m->b[4]); qcpy(D_001E9BA0->q[10], m->a[5]); qcpy(D_001E9BA0->q[11], m->b[5]); D_001E9BA0->f |= 0x800; }
