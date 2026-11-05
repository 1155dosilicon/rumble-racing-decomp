typedef struct N { int a; short s; unsigned char id; unsigned char act; struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
extern L D_001F3200[1],D_001F31F0[1];extern N D_001F3210[64];void func_001209B0(void*,int,int);void func_001ADBC0(L*);void func_001ADBD0(L*,N*);
void func_001AD870(void){unsigned int i;func_001209B0(D_001F3210,0,0x400);func_001ADBC0(D_001F3200);func_001ADBC0(D_001F31F0);for(i=0;i<0x40;i++){N *n=&D_001F3210[i];n->s=0;n->a=-1;n->id=i;n->act=0;func_001ADBD0(D_001F3200,n);}}
