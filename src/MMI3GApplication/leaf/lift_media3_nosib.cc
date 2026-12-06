/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */
extern "C" {
extern char R_d_0960c480[] __asm__("d_0960c480"); void V1_FUN_087b444c(int) __asm__("FUN_087b444c"); void V1_FUN_08f5b1f4(int) __asm__("FUN_08f5b1f4"); void V4_FUN_087b4814(int, int, int, int) __asm__("FUN_087b4814"); void FUN_087b4964(int a, int b, int c, int d) { *(int *)a = (int)R_d_0960c480; V4_FUN_087b4814(a, b, c, d); V1_FUN_087b444c((a + 8)); V1_FUN_08f5b1f4(a); }
extern char R_d_0961398c[] __asm__("d_0961398c"); void V1_FUN_08f5b1f4(int) __asm__("FUN_08f5b1f4"); void V4_FUN_087a4f20(int, int, int, int) __asm__("FUN_087a4f20"); void FUN_087b7cb8(int a, int b, int c, int d) { *(int *)a = (int)R_d_0961398c; V4_FUN_087a4f20(a, b, c, d); V1_FUN_08f5b1f4(a); }
}
