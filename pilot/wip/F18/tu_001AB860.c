extern volatile int D_001F31D8, D_001F31DC;
extern unsigned char D_001F369C, D_001F369D, D_001F369E;
extern unsigned char D_001F36C4, D_001F36C6, D_001F36C9, D_001F36CB, D_001F36C0;
typedef struct { int n; unsigned char b4; char p5[3]; unsigned char b8, b9, bA, bB, bC, bD, bE, bF; } H;
extern H *D_001F36A0;
void func_001ACA50(void); void func_001B68E0(void); void func_001B68B0(void); void func_001B6960(void); void func_001B6940(void); void func_001B6910(void);
void func_001B66E0(int, int);
int func_001AB860(void)
{
    H *h;
    unsigned char *c;
    int i;
    if (D_001F31D8) {
        while (!D_001F31DC) {}
    }
    D_001F31D8 = 0;
    D_001F31DC = 0;
    if (D_001F369C == 3) {
        if (D_001F369D == 5) {
            h = D_001F36A0;
            i = 0;
            c = (unsigned char *)h + 0x40;
            D_001F36C4 = h->b8;
            D_001F36C6 = h->bA;
            D_001F36C9 = h->bD;
            D_001F36CB = h->bF;
            D_001F36C0 = h->b4;
            for (; i < h->n; i++, c += 0x40) {
                switch (*c) {
                case 2: func_001ACA50(); break;
                case 6: func_001B68E0(); break;
                case 7: func_001B68B0(); break;
                case 12: func_001B6960(); break;
                case 13: func_001B6940(); break;
                case 8: func_001B6910(); break;
                }
            }
        }
        D_001F369C = 0;
        func_001B66E0(D_001F369E, 0);
        return 1;
    }
    return 0;
}
