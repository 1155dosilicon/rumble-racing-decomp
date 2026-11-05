typedef struct { char p[0x1c4]; } I; typedef struct { I it[256]; int n; } T;
typedef struct { char p[0x18af4]; char busy; } A;
typedef struct { char p0[0xc]; A *s[10]; T *t; int x38; float x3c, x40; int x44; char x48; char p49[0x98-0x49]; int x98, x9c, xa0, xa4; int pa8[2]; float xb0, xb4, xb8, xbc, xc0, xc4, xc8, xcc, xd0; int xd4, xd8; char xdc, xdd, xde; char pdf; float xe0, xe4, xe8, xec; char pf0[0x200-0xf0]; char x200; } D;
extern D *D_001E9AB0;
void func_00121230(void *); void func_00128F30(void *); void func_0012B380(char); void *func_00120E60(int, int, int); void func_0012B0F0(void); void func_0012B080(void *);
void func_00129070(A *); void func_00128FD0(void *); A *func_00128800(char *, D *, int); void func_001290F0(A *, int); void func_00129380(A *, I *, int); int func_00129E00(A *, int *); void func_0012C340(int, int);
float func_00129FE0(A *, float *, char *); int func_0012A060(A *, float *, int, int); void func_0012B810(int, int, int, int); void func_0012B2F0(int, char *, int);
void func_0012B870(float a) { D_001E9AB0->xb0 = a; }
void func_0012B880(float a, float b) { D *d = D_001E9AB0; d->xb4 = a; d->xb8 = b; }
float func_0012B890(char *s) { D *d = D_001E9AB0; return func_00129FE0(d->s[d->xd8], &d->x3c, s); }
int func_0012B8B0(int x) { D *d = D_001E9AB0; return func_0012A060(d->s[d->xd8], &d->x3c, 0, x); }
void func_0012B8E0(char x) { D_001E9AB0->xdd = x; }
void func_0012B8F0(int x) { D_001E9AB0->xd4 = x; }
void func_0012B900(float a, float b, float c, float e) { D *d = D_001E9AB0; d->xc4 = a; d->xc8 = b; d->xcc = c; d->xd0 = e; }
