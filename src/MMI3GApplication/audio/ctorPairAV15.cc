/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int F_FUN_0806a1b8(char *, char *) __asm__("FUN_0806a1b8");
extern char D998c648[] __asm__("d_0998c648");
extern char D998c64c[] __asm__("d_0998c64c");
struct Pair { int a, b; };
void FUN_090730b8(char *p) { Pair z = {0, 0}; *(Pair *)p = z; *(int *)(p + 8) = 0; F_FUN_0806a1b8(p + 12, D998c648); *(int *)(p + 16) = -1; F_FUN_0806a1b8(p + 20, D998c648); *(int *)(p + 24) = 0; }
void FUN_090732c0(char *p) { Pair z = {0, 0}; *(Pair *)p = z; int e = 0; *(int *)(p + 8) = e; *(int *)(p + 12) = e; F_FUN_0806a1b8(p + 16, D998c64c); *(int *)(p + 24) = e; *(int *)(p + 20) = -1; *(int *)(p + 28) = e; *(int *)(p + 32) = e; }
}
