typedef struct { unsigned char c; unsigned char b; short s; unsigned char w; } C;
C *func_001ABFB0(int);
extern int D_001F31CC,D_001F31C8;extern char D_001F36C2;void func_001AD500(void);
void func_001AB760(int a){C *e=func_001ABFB0(0x1F);if(e){e->b=a;D_001F31C8=D_001F31CC=1;D_001F36C2=a;func_001AD500();}}
