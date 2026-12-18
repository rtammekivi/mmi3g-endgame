/* asmtree-cflags: -gcc=3.4 -Os -fno-delayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fno-rerun-cse-after-loop */
extern "C" {
void FUN_08ada8e0(int a, int b, int c) { *(int *)c = 0; *(int *)(c + 4) = 1; *(int *)(c + 16) = 0; *(int *)(c + 24) = 0; *(int *)(c + 32) = 0; *(int *)(c + 40) = 0; *(int *)(c + 52) = 126; }
int FUN_08bcc75a(int a) { int t1 = *(int *)a; int t2 = *(int *)(t1 + 52); return t2; }
}
