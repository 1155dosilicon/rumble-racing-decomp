typedef struct N { int a; short s; unsigned char id; unsigned char act; struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
extern N D_001F3210[64];extern L D_001F3200[1],D_001F31F0[1];void func_001ADC10(L*,N*);void func_001ADBD0(L*,N*);void func_001AD9E0(int,int,float*,int,float,float);
void func_001ADAF0(int i){float v[3];N *n=&D_001F3210[i];if(n->act){n->act=0;func_001ADC10(D_001F31F0,n);func_001ADBD0(D_001F3200,n);func_001AD9E0(2,0,v,i,0.0f,0.0f);}}
