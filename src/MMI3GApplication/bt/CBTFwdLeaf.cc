/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int F4_FUN_0849e904(int, int, int, int) __asm__("FUN_0849e904");
int FUN_0849ea70(int a, int b, int c, int d) { return F4_FUN_0849e904(a, *(int *)a, 1, b); }
int F4_FUN_084a6688(int, int, int, int) __asm__("FUN_084a6688");
int FUN_084a67f4(int a, int b, int c, int d) { return F4_FUN_084a6688(a, *(int *)a, 1, b); }
int F4_FUN_084ac0f4(int, int, int, int) __asm__("FUN_084ac0f4");
int FUN_084ac1f4(int a, int b, int c, int d) { return F4_FUN_084ac0f4(a, *(int *)a, 1, b); }
}
