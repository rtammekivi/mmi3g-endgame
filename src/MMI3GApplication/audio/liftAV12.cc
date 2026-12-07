/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern "C" {
void FUN_08424b64(char *a) { char * p4 = a + 4; *(int *)a = 255; *(int *)p4 = 255; }
extern char R_d_09ce507c[] __asm__("d_09ce507c"); int F4_FUN_08076648(int, int, int, int) __asm__("FUN_08076648"); int FUN_0860a26c(int a, int b, int c, int d) { int t1 = F4_FUN_08076648((int)R_d_09ce507c, a, c, d); return t1; }
void FUN_09074b44(int a) { int p1 = a + 1; *(signed char *)p1 = 0; *(signed char *)(p1 + 1) = 0; *(signed char *)a = 0; *(int *)(a + 4) = 0; *(int *)(a + 8) = 0; *(int *)(a + 12) = 0; }
extern char R_d_099a9d24[] __asm__("d_099a9d24"); void V1_FUN_08075b40(int) __asm__("FUN_08075b40"); void FUN_090c5590(int a, int b) { V1_FUN_08075b40(a); *(int *)a = (int)R_d_099a9d24; int t2 = *(int *)b; int t3 = *(int *)(b + 4); *(int *)(a + 20) = t2; *(int *)(a + 24) = t3; }
}
