extern char D_001E83D0[];
extern char *D_001EB080;
extern char *D_001EB084;
extern char *D_001EB088;
extern char *D_001EB08C;
extern char *D_001EB090;
extern char *D_001EB094;
extern char *D_001EB098;
extern char *D_001EB09C;
extern char *D_001EB0A0;

extern char *D_001F2054;
extern char *D_001F2058;
extern char *D_001F205C;
extern char *D_001F2060;
extern char *D_001F2064;
extern char *D_001F2068;
extern char *D_001F206C;
extern char *D_001F2070;
extern char *D_001F2074;
extern char *D_001F2078;

struct s8 {
    long a;
};
extern char D_001E83E0[];
extern struct s8 D_001F29B0;

void func_001676C0(int a0)
{
    D_001F2054 = D_001E83D0;
    D_001F2058 = D_001EB080;
    D_001F205C = D_001EB084;
    D_001F2060 = D_001EB088;
    D_001F2064 = D_001EB08C;
    D_001F2068 = D_001EB090;
    D_001F206C = D_001EB094;
    D_001F2070 = D_001EB098;
    D_001F2074 = D_001EB09C;
    D_001F2078 = D_001EB0A0;
    D_001F29B0 = *(struct s8 *)D_001E83E0;
}
