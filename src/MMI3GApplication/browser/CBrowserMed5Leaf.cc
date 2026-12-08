/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
extern char R094ec9fc[] __asm__("d_094ec9fc");
void P0807e79c(int) __asm__("FUN_0807e79c");
void P0807e414(int) __asm__("FUN_0807e414");
void FUN_083acefc(int a) {
    *(int *)a = (int)R094ec9fc;
    int p = *(int *)(a + 4);
    if (p)
        P0807e79c(p);
    P0807e414(a);
}
}
