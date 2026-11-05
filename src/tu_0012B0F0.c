typedef struct { char p[0x1c400]; int f; } T; typedef struct { char p[0x34]; T *t; } D; extern D *D_001E9AB0; extern char D_001DC7C0[];
int func_00128800(void *, void *, int);
void func_0012B0F0(void) { int i; T *t = D_001E9AB0->t; for (i = 0; i < 10; i++) { t[i].f = 0; } }
