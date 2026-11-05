typedef struct { char *name; int p[7]; int f; } O;
void func_00121230(void *); void func_0012B2F0(int, char *, unsigned char);
typedef struct { char p[0x48]; char x48; } D; extern D *D_001E9AB0;
void func_0012B920(O *o) { int v = o->f; unsigned char fl = 0; if (v & 0x80) fl = 1; func_0012B2F0(v & ~0x80, o->name, fl); func_00121230(o); }
void func_0012B970(char x) { D_001E9AB0->x48 = x; }
