typedef struct {char c;char b;short s;int k;int x,y,z,u,v;} C;C *func_001ABFB0(int);
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001AD9E0(int a,int b,float *p,float u,float v,int c){C *e=func_001ABFB0(0x1C);if(e){e->b=a;e->s=b;e->k=c;if((char)a<2){e->x=F(4096.0f*p[0]);e->y=F(4096.0f*p[1]);e->z=F(4096.0f*p[2]);e->u=F(65536.0f*u);e->v=F(65536.0f*v);}}}
