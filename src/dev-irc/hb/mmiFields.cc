/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern char vt_08046594[] __asm__("d_0806f558");
extern char vt_080466b0[] __asm__("d_0806f56c");
extern "C" {
void FUN_08046594(int a) { *(int *)a = (int)vt_08046594; *(int *)(a + 4) = 0; *(int *)(a + 8) = 0; *(int *)(a + 12) = 0; }
void FUN_080466b0(int a) { *(int *)a = (int)vt_080466b0; *(int *)(a + 4) = (int)(vt_080466b0 + 24); *(int *)(a + 8) = -1; *(int *)(a + 12) = 0; *(int *)(a + 16) = 0; *(int *)(a + 20) = 0; }
void FUN_080488bc(int a) { *(int *)a = 0; *(int *)(a + 4) = 0; *(int *)(a + 8) = 0; *(short *)(a + 12) = 0; }
}
