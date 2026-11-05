extern char D_001E9980[3][0x40];
extern char D_001F0260[8]; int func_0012A9F0(void *, int); void func_00100DC8(void *, int, int, int, int, int, int, int); void func_00109620(int); void func_001010F0(void *, void *); void func_00100AB0(int, int);
void func_00128F30(int *p) { int i; char buf[0x60]; for (i = 0; i < 3; i++) { p[i] = func_0012A9F0(D_001F0260, 1); func_00100DC8(buf, *(short *)&p[i], 1, 0, 0, 0, 8, 2); func_00109620(0); func_001010F0(buf, D_001E9980[i]); func_00100AB0(0, 0); } }
