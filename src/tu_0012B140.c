typedef struct { char p[0xc]; int s[4]; } D; extern D *D_001E9AB0; extern char D_001DC7C0[];
int func_00128800(void *, void *, int);
void func_0012B140(int i) { D_001E9AB0->s[i] = func_00128800(D_001DC7C0, D_001E9AB0, 0); }
