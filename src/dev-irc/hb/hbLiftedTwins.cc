/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
extern char R_FUN_080433d0_0805e5dc[] __asm__("FUN_08042ce4"); extern char R_FUN_0805b30c_0805e5dc[] __asm__("FUN_0806bc78"); extern char R_s_08078314_0805e5dc[] __asm__("s_08073850"); int C4_FUN_080433d0_0805e5dc(int, int, int, int) __asm__("FUN_08042ce4"); void C2v_FUN_0805b30c_0805e5dc(int, int) __asm__("FUN_0806bc78"); void FUN_0806d1d4(int r4, int r5, int r6, int r7) { int r0, r1, t; r0 = (int)R_FUN_080433d0_0805e5dc;  r0 = C4_FUN_080433d0_0805e5dc(r4, r5, r6, r7); t = (r0 & r0) == 0; { int c = t; r4 = 68; if (c) goto L8095ee4; } r5 = (int)R_s_08078314_0805e5dc; r1 = (int)R_FUN_0805b30c_0805e5dc;  C2v_FUN_0805b30c_0805e5dc(r4, r5); return; L8095ee4:;  return; }
}
