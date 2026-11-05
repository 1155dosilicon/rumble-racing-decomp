extern int D_001E9768; extern int D_001F01F0, D_001F0194; extern int D_001F0200[20], D_001F01A0[20];
int func_00127F30(void) {
    unsigned hi = ((unsigned)D_001E9768 >> 16) * 16807; unsigned lo = (D_001E9768 & 0xffff) * 16807;
    D_001E9768 = ((hi & 0x7fff) << 16) + lo + (hi >> 15);
    if (D_001E9768 < 0) D_001E9768 += 0x80000001;
    return D_001E9768;
}
void func_00127F90(int seed) {
    int i;
    D_001E9768 = seed; D_001F01F0 = 20; D_001F0194 = 20;
    for (i = 0; i < 20; i++) D_001F0200[i] = func_00127F30();
    for (i = 0; i < 20; i++) D_001F01A0[i] = func_00127F30();
}
void func_00128020(int s) { func_00127F90(s); }
void func_00128030(void) { }
