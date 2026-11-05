extern int D_001EEF30[4];
inline void qcpy(int *d, int *s) { asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder } }
void func_001D7630(int *s) {
    qcpy(D_001EEF30, s);
}
