/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int F4_FUN_084ac0f4(int, int, int, int) __asm__("FUN_084ac0f4");
int FUN_084ac1f4(int a, int b, int c, int d) { return F4_FUN_084ac0f4(a, *(int *)a, 1, b); }
}
