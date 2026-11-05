extern int D_001F01F0; extern int D_001F0200[20];
extern int D_001F0194; extern int D_001F01A0[20];
int func_00127E70(void) { int j; int i = D_001F01F0 - 1; j = i + 3; if (i < 0) i = 19; else if (j > 19) j -= 20; D_001F01F0 = i; D_001F0200[i] += D_001F0200[j]; return D_001F0200[i]; }
int func_00127ED0(void) { int j; int i = D_001F0194 - 1; j = i + 3; if (i < 0) i = 19; else if (j > 19) j -= 20; D_001F0194 = i; D_001F01A0[i] += D_001F01A0[j]; return D_001F01A0[i]; }
