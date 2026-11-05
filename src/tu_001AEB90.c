typedef struct O {char p[0x130];float a,b,c,d;char q[0x34];struct O *n;} O;extern O *D_001F36E8;void func_0016BA20(void*,int);
void func_001AEB90(float *v){float x=v[0];float z=v[2];O *p;for(p=D_001F36E8;p;p=p->n){if(p->a<=x&&x<=p->c&&p->b<=z&&z<=p->d)func_0016BA20(p->p+0xA0,-1);}}
