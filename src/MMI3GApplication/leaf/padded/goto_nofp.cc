/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer */
extern "C" {
extern char R_FUN_0809323c[] __asm__("FUN_0809323c"); extern char R_FUN_08c89bec[] __asm__("FUN_08c89bec"); extern char R_s_0980aabc[] __asm__("s_0980aabc"); int C5_FUN_0809323c(int, int, int, int, int) __asm__("FUN_0809323c"); int FUN_08c896cc(int r4, int r5, int r6, int r7) { int r0, r1, t, o0; r0 = (int)R_FUN_0809323c; r1 = 1; r5 = r4; o0 = r1; r4 = (int)R_s_0980aabc; r6 = (int)R_FUN_08c89bec; r7 = 1; r0 = C5_FUN_0809323c(r4, r5, r6, r7, o0);  return r0; }
int FUN_08cc7230(int r4, int r5, int r6, int r7) { int r0, r1, t;  r0 = ((int (*)(int, int, int, int))r1)(r4, r5, r6, r7);  return r0; }
int FUN_08cc73e4(int r4) { int r0, r1, r2, r3, t; r0 = 208; r3 = *(int *)(r4); r2 = *(short *)(r4 + r0); r0 += -4; r1 = *(int *)(r4 + r0); r2 = (unsigned short)r2; r1 += r2; t = (unsigned)r1 > (unsigned)r3; r0 = t; return r0; }
}
