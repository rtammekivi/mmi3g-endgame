/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */
extern "C" {
extern char R_d_08072694[] __asm__("d_08072694"); void V2_FUN_08068430(int, int) __asm__("FUN_08068430"); void V4_FUN_0806b820(int, int, int, int) __asm__("FUN_0806b820"); void FUN_08066dd4(int a, int b, int c, int d) { V4_FUN_0806b820(a, c, c, d); *(int *)a = (int)R_d_08072694; V2_FUN_08068430((a + 44), b); }
void V1_FUN_0806d444(int) __asm__("FUN_0806d444"); void V4_FUN_0806d3cc(int, int, int, int) __asm__("FUN_0806d3cc"); void FUN_0806d454(int a, int b, int c, int d) { V4_FUN_0806d3cc(a, b, c, d); *(int *)(a + 24) = b; V1_FUN_0806d444((a + 28)); }
}
