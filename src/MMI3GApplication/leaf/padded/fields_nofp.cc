/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer */
extern "C" {
int FUN_080b6a18(int a, int b, int c) { *(int *)(b + 16) = c; *(int *)(b + 20) = 0; return b; }
void FUN_080b753c(int a, int b) { *(int *)(a + 24) = b; }
void FUN_08c8b564(int a) { *(int *)a = 0; *(int *)(a + 4) = 0; *(int *)(a + 8) = 0; }
extern char R_d_098106ec[] __asm__("d_098106ec"); void FUN_08c98390(int a) { *(int *)a = (int)R_d_098106ec; }
int FUN_08cb3a50(int a) { int t1 = *(int *)(a + 900); return t1; }
void FUN_08cc4e28(int a) { *(int *)a = 0; *(int *)(a + 4) = 0; *(int *)(a + 8) = 0; }
extern char R_d_09828718[] __asm__("d_09828718"); void FUN_08cdf794(int a) { *(int *)a = (int)R_d_09828718; }
extern char R_d_099f198c[] __asm__("d_099f198c"); void FUN_09246f88(int a) { *(int *)a = (int)R_d_099f198c; *(int *)(a + 4) = 0; }
void FUN_09251744(int a, int b, int c) { *(int *)b = 0; *(int *)c = 0; }
extern char R_d_09a26ca8[] __asm__("d_09a26ca8"); void FUN_093c2ddc(int a) { *(int *)a = (int)R_d_09a26ca8; }
}
