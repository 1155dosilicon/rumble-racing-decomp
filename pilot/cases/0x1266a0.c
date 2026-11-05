extern unsigned char a; void f(void); void fn(void) { if (a) { f(); a = 0; } }
