typedef struct O {char p[0x166];short h;char q[0x10];struct O *n;} O;extern O *D_001F36E4;extern int D_001F3AEC;void func_001ADAF0(int);void func_00121720(int);
void func_001ADD10(void){O *p;for(p=D_001F36E4;p;p=p->n){if(p->h>=0)func_001ADAF0(p->h);}func_00121720(D_001F3AEC);D_001F3AEC=0;}
