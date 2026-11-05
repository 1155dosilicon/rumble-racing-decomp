extern char a; extern signed char b; void f(void); void fn(void) { a = 1; do { f(); } while (b); a = 0; }
