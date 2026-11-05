typedef struct { char p[0x1c4]; } I; typedef struct { I it[256]; int n; } T;
typedef struct { char p[0x18af4]; char busy; } A;
typedef struct { char p0[0xc]; A *s[10]; T *t; int x38; float x3c, x40; int x44; char x48; char p49[0x98-0x49]; int x98, x9c, xa0, xa4; int pa8[2]; float xb0, xb4, xb8, xbc, xc0, xc4, xc8, xcc, xd0; int xd4, xd8; char xdc, xdd, xde; char pdf; float xe0, xe4, xe8, xec; char pf0[0x200-0xf0]; char x200; } D;
extern D *D_001E9AB0;
void func_00121230(void *); void func_00128F30(void *); void func_0012B380(char); void *func_00120E60(int, int, int); void func_0012B0F0(void); void func_0012B080(void *);
void func_00129070(A *); void func_00128FD0(void *); A *func_00128800(char *, D *, int); void func_001290F0(A *, int); void func_00129380(A *, I *, int); int func_00129E00(A *, int *); void func_0012C340(int, int);
float func_00129FE0(A *, float *, char *); int func_0012A060(A *, float *, int, int); void func_0012B810(int, int, int, int); void func_0012B2F0(int, char *, int);
void func_0012B190(void) { D *d; int i;
 func_00128F30(D_001E9AB0); func_0012B380(0); D_001E9AB0->t = func_00120E60(0x11A828, 2, 0x10); func_0012B0F0();
 d = D_001E9AB0; d->xb0 = 1.0f; d->xb4 = 1.0f; d->xb8 = 1.0f; d->xbc = 1.0f; d->xc0 = 0.5f; d->xd8 = 0; d->xdc = 11; d->xdd = 0; d->xd4 = 0; d->x98 = 0; d->x9c = 0; d->xa0 = 0x200; d->xa4 = 0x1c0; d->xde = 0; d->xe0 = 1.0f; d->xe4 = 0.0f; d->xe8 = 0.5f; d->xec = 0.5f; d->x48 = 0; d->x3c = 0.0f; d->x40 = 1.0f;
 func_0012B080(&d->x3c);
 for (i = 0; i < 10; i++) D_001E9AB0->s[i] = 0; }
