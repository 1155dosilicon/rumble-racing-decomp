typedef struct N { int a; short s; unsigned char id; unsigned char act; struct N *next; struct N *prev; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
extern L D_001F31F0[1];void func_001ADAF0(int);
void func_001ADB70(void){N *n;N *m;if(D_001F31F0[0].cnt){n=D_001F31F0[0].head;while(n){m=n->next;func_001ADAF0(n->id);n=m;}}}
