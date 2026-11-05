typedef struct {int a;int n;} H;void func_001B6290(int,H*,int,int);
int func_001AC7D0(H *p){if(p->n%64)return 0;func_001B6290(4,p,p->n,0);return 1;}
