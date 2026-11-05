typedef struct { char pad[0x140]; float a[4]; float b[4]; float c[4]; int d; int e; int f; } T;
extern T *D_001EDB00;
void func_001CEE10(void) {
  D_001EDB00->d = 0x70000000;
  D_001EDB00->a[0] = 1e7f; D_001EDB00->a[1] = 1e7f; D_001EDB00->a[2] = 1e7f; D_001EDB00->a[3] = 1e7f;
  D_001EDB00->b[0] = -1e7f; D_001EDB00->b[1] = -1e7f; D_001EDB00->b[2] = -1e7f; D_001EDB00->b[3] = -1e7f;
  D_001EDB00->c[0] = 0.5f; D_001EDB00->c[1] = 0.0f; D_001EDB00->c[2] = 0.5f; D_001EDB00->c[3] = 0.5f;
  D_001EDB00->f = 0;
}
