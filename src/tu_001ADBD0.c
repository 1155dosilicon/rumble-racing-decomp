typedef struct N { int a; short s; unsigned char id; unsigned char act; struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
void func_001ADBD0(L *l,N *n){if(l->cnt)l->tail->next=n;else l->head=n;n->prev=l->tail;n->next=0;l->tail=n;l->cnt++;}
