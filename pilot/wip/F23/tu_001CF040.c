#pragma cplusplus on
extern "C" {
struct X { int a; X() {} }; X *g;
void func_001CF040(void) { int i; for (i = 0; i < 12; i++) { X x; } }
}
