unsigned int func_00127ED0(void);
inline float R(void) { unsigned int r = func_00127ED0(); float f; asm { sll r, r, 9; srl r, r, 9; lui t0, 0x3F80; or r, r, t0; mtc1 r, f; mtc1 t0, f4; nop; sub.s f, f, f4; } return f; }
float func_001ADE10(int a){if(a<0)return 6.2831855f*R();return 0.017453292f*(0.0625f*(float)a);}
