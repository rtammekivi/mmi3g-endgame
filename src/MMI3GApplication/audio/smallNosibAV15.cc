/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */
extern "C" {
void F_FUN_08078b38(char *, char *) __asm__("FUN_08078b38");
void F_FUN_08577e08(char *, char *) __asm__("FUN_08577e08");
void FUN_090e4c58(char *a, char *b) { *(int *)a = *(int *)b; F_FUN_08577e08(a + 4, b + 4); F_FUN_08078b38(a + 144, b + 144); }
void FUN_090e4fc4(char *a, char *b) { *(int *)a = *(int *)b; F_FUN_08577e08(a + 4, b + 4); F_FUN_08078b38(a + 144, b + 144); }
}
