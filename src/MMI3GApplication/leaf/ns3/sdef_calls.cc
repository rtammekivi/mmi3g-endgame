/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
void FUN_080dd19c(int a, int b, int c, int d) { int t1 = *(int *)b; int t2 = *(int *)(t1 + 16); ((void (*)(int, int, int, int))t2)(b, (236 + a), c, d); }
int FUN_088839f0(int a, int b, int c, int d) { int t1 = *(int *)(a + 36); int t2 = *(int *)t1; int t3 = *(int *)(236 + t2); int t4 = ((int (*)(int, int, int, int))t3)(t1, b, c, d); return t4; }
void FUN_08894640(int a, int b, int c, int d) { int t1 = *(int *)(a + 1100); int t2 = *(int *)t1; int t3 = *(int *)(t2 + 60); ((void (*)(int, int, int, int))t3)(t1, b, c, d); }
int FUN_088a6670(int a, int b, int c, int d) { int t1 = *(int *)(a + 28); int t2 = *(int *)(220 + a); ((void (*)(int, int, int, int))t1)(t2, b, c, d); *(int *)(a + 16) = 0; *(int *)(a + 280) = 0; return 280; }
int FUN_08f785f0(int a, int b, int c, int d) { int t1 = *(int *)(a + 316); int t2 = *(int *)t1; int t3 = *(int *)(192 + t2); int t4 = ((int (*)(int, int, int, int))t3)(t1, b, c, d); return t4; }
void FUN_0923a374(int a, int b, int c) { int t1 = *(int *)a; int t2 = *(int *)(336 + t1); ((void (*)(int, int, int, int))t2)(a, b, c, 0); }
}
