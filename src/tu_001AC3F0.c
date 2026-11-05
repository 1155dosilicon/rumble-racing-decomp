typedef struct { unsigned char c; unsigned char b; short s; int w; int x; } C;
C *func_001ABFB0(int);
void func_001AC3F0(int a,int b){C *e=func_001ABFB0(0xA);if(e){e->b=a;((unsigned char*)e)[2]=b;}}
