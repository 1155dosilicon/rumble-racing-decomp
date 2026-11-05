extern char D_00241A40[];
extern char *D_001F4A90;
extern char D_00228874[];
extern char D_001E83E8[];
extern char D_001E83F0[];
extern char *D_001F2054;
extern char *D_001F2058;
extern void *D_001F207C;
extern char *D_001F2080;
extern void *D_001F2084;
extern int D_001F2088;
extern int D_001F2B1C;
extern int D_0022AC80[];
extern char D_0022AC7E[];
extern char D_0022B1DB[];
extern char D_0022B1DA[];
extern char D_0022B1D9[];
extern char D_0022B1CC[];
extern char *D_001F28FC;
extern int D_001F22B8;

void func_0016AFE0(int, int, int);
void func_001B6990(void);
void func_00182FF0(void);
void func_001676C0(int);
void func_0011ACD4(char *, char *);
void *func_001223A0(char *, int *);
int func_001A83A0(void *, int);
void *func_00120E60(int, int, int);
void func_001C4C80(void);

void func_00167730(void)
{
    char buf[64];
    char *src;

    func_0016AFE0(2, 2, 0);
    func_001B6990();
    D_001F4A90 = D_00241A40;
    D_00228874[0] = 0;
    func_00182FF0();
    func_001676C0(0);
    src = D_001E83E8;
    *(float *)buf = *(float *)src;
    *(short *)(buf + 4) = *(short *)(src + 4);
    *(unsigned char *)(buf + 6) = *(unsigned char *)(src + 6);
    func_0011ACD4(buf, D_001E83F0);
    func_0011ACD4(buf, D_001F2054);
    D_001F2084 = func_001223A0(buf, &D_001F2088);
    if (D_001F2084 == 0) {
        D_001F2B1C = 0;
    }
    D_001F2B1C = func_001A83A0(D_001F2084, D_001F2088);
    D_001F207C = func_00120E60(300, 2, 16);
    D_0022AC80[0] = -1;
    D_0022AC7E[0] = 2;
    D_0022B1DB[0] = 0;
    D_0022B1DA[0] = 0;
    D_0022B1D9[0] = 0;
    D_0022B1CC[0] = 0;
    D_001F2080 = D_001F2058;
    D_001F28FC[0x978] = 0;
    *(int *)(D_001F28FC + 0xC8) = 1;
    *(int *)(D_001F28FC + 0xCC) = 1;
    func_001C4C80();
    D_001F22B8 = 0;
}
