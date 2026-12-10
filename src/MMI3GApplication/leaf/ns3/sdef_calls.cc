/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int FUN_08f785f0(int a, int b, int c, int d) { int t1 = *(int *)(a + 316); int t2 = *(int *)t1; int t3 = *(int *)(192 + t2); int t4 = ((int (*)(int, int, int, int))t3)(t1, b, c, d); return t4; }
void FUN_0923a374(int a, int b, int c) { int t1 = *(int *)a; int t2 = *(int *)(336 + t1); ((void (*)(int, int, int, int))t2)(a, b, c, 0); }
}
