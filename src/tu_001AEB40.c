typedef struct O {char p[0x174];struct O *n;} O;extern O *D_001F36EC[256];void func_0016BA20(void*,int);
void func_001AEB40(int i){O *p;for(p=D_001F36EC[i];p;p=p->n)func_0016BA20(p->p+0xA0,-1);}
