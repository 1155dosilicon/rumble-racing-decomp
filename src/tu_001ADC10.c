typedef struct N { int a; short s; unsigned char id; unsigned char act; struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
void func_001ADC10(L *l,N *n){if(l->cnt&&n){
if(n==l->tail){if(n->prev){l->tail=n->prev;n->prev->next=0;}else{l->tail=0;l->head=0;}}
else if(n==l->head){if(n->next){l->head=n->next;n->next->prev=0;}else{l->tail=0;l->head=0;}}
else{n->prev->next=n->next;n->next->prev=n->prev;}
l->cnt--;}}
