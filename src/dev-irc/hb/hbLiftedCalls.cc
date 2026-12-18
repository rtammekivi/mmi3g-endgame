/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern char D_08076c28[] __asm__("d_08073794");
extern char D_08076fb8[] __asm__("d_08072bf0");
extern char T_08043e94[] __asm__("FUN_0806bfc0");
extern "C" {
void V1_FUN_08043bc4_08043fdc(int) __asm__("FUN_0806bda4"); void V1_FUN_08043f2c_08043fdc(int) __asm__("FUN_0806c088"); void V1_FUN_08043fc4_08043fdc(int) __asm__("FUN_0806bf90"); void V4_FUN_08043bc4_08043fdc(int, int, int, int) __asm__("FUN_0806bda4"); int FUN_0806c3c0(int a, int b, int c, int d) { V4_FUN_08043bc4_08043fdc((a + 188), b, c, d); V1_FUN_08043bc4_08043fdc((a + 172)); ((void (*)(int))(int)T_08043e94)((a + 144)); V1_FUN_08043fc4_08043fdc((a + 116)); V1_FUN_08043f2c_08043fdc((a + 88)); V1_FUN_08043f2c_08043fdc((a + 60)); ((void (*)(int))(int)T_08043e94)((a + 32)); int t8 = ((int (*)(int))(int)T_08043e94)((a + 4)); return t8; }
int F2_FUN_0805e054_08050870(int, int) __asm__("FUN_0806cbe8"); int F4_FUN_0805d8f0_08050870(int, int, int, int) __asm__("FUN_0806c8c0"); int FUN_080688e4(int a, int b, int c, int d) { *(short *)(a + 8) = 0; int t1 = F4_FUN_0805d8f0_08050870(a, b, c, d); int t2 = F2_FUN_0805e054_08050870(t1, a); return t2; }
void V4_FUN_08054724_08050cc4(int, int, int, int) __asm__("FUN_08069e2c"); void FUN_0806ccf8(int a, int b, int c, int d) { V4_FUN_08054724_08050cc4(a, b, c, d); *(int *)a = (int)D_08076c28; *(int *)(a + 4) = ((int)D_08076c28 + 44); }
void V4_FUN_0805d8a8_0805d8c8(int, int, int, int) __asm__("FUN_0806c878"); void FUN_0806c898(int a, int b, int c, int d) { V4_FUN_0805d8a8_0805d8c8(a, 100, c, d); *(int *)(a + 16) = 0; *(int *)(a + 20) = 1; }
}
