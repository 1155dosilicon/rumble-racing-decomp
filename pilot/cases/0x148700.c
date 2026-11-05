typedef int V[4]; asm void fn(V *a, V *b) { lqc2 vf9, 0(a1); lqc2 vf10, 0(a0); vadd.xyzw vf10, vf9, vf10; sqc2 vf10, 0(a0); jr ra; nop }
