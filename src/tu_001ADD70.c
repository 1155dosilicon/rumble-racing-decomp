unsigned int func_00127ED0(void);
inline float R(void) { unsigned int r = func_00127ED0(); float f; asm { sll r, r, 9; srl r, r, 9; lui t0, 0x3F80; or r, r, t0; mtc1 r, f; mtc1 t0, f4; nop; sub.s f, f, f4; } return f; }
float func_001ADD70(int a){if(a<0){float f=0.00024414062f*(float)(-a*2);return 1.0f+f*(R()-0.5f);}return 0.00024414062f*(float)a;}
