/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int F5_FUN_0845422c(int, int, int, int, int) __asm__("FUN_0845422c"); int FUN_087b5a00(int a, int b) { *(int *)((a + 124) + 36) = 1; int t1 = *(int *)((a + 124) + 12); int t2 = F5_FUN_0845422c(t1, (a + 4), (a + 164), b, 0); return t2; }
}
