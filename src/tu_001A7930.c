void func_0010B980(void);
void func_001A7930(void){unsigned int st;do{asm { nop; di; sync.p; mfc0 st, $12; }}while(st&0x10000);func_0010B980();asm { ei; }}
