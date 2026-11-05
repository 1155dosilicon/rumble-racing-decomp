typedef struct N { int a; short s; unsigned char id; unsigned char act; struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
void func_001ADBC0(L *l){l->head=0;l->tail=0;l->cnt=0;}
