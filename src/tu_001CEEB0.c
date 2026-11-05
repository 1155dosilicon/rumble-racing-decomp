typedef struct V { void (*f0)(void); int p4; int p8; void (*fc)(void *); } V;
typedef struct { char pad[0xC]; V *v; char c; } O;
extern char *D_001EDB28; extern O *D_001ED950; extern V D_001ED900[];
extern void func_001C0530(void);
void func_001CEEB0(void) {
  O *s1; int *s0;
  s1 = D_001ED950; s0 = (int *)D_001EDB28; 
  func_001C0530();
  s1->c = 1; s1->v = D_001ED900;
  s1->v->f0(); s1->v->fc(s0);
  s0[0] = 0x18; s0[5] = 0x17; s0[3] = 0x17; s0[1] = 0x17;
  s0[7] = (int)(D_001EDB28 + 0x30); s0[9] = (int)(D_001EDB28 + 0x1230); s0[8] = (int)(D_001EDB28 + 0x16B0);
}
