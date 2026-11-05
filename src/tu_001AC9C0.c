typedef struct {unsigned char c,b;short s;int a;int k;} C;C *func_001ABFB0(int);typedef struct {char p[0x158];unsigned char *q;} O;
void func_001AC9C0(int a,O *o){C *e=func_001ABFB0(0x16);if(e){e->a=a;if(o)e->k=*o->q;else e->k=-1;}}
