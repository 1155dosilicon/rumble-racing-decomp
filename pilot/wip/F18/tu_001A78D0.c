typedef struct { char s[17]; } __attribute__((aligned(16))) T;extern T D_001E8DC0[];void func_0011ACD4(char*,char*);int func_0010DF30(char*,int,int);
int func_001A78D0(char *n){char buf[0x70];*(T*)buf=D_001E8DC0[0];func_0011ACD4(buf,n);if(func_0010DF30(buf,0,0)<0)return -1;return 0;}
