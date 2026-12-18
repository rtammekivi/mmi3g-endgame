/* asmtree-cflags: -gcc=3.4 -Os -fno-delayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer */
extern "C" {
int FUN_08a36f94(int r4, int r5) { int r0, r1, t; r1 = *(int *)(r4); r0 = r5; r0 <<= 2; r0 += r1; r1 = 136; r0 = *(int *)(r1 + r0);  return r0; }
int FUN_08b2ae5c(int r4) { int r0, r1, r2, t; r2 = 0; r1 = *(int *)(r4 + 44); t = (r1 & r1) == 0; if (t) goto L8b2ae74; r0 = 1260; r1 = *(int *)(r1 + r0); t = (r1 & r1) == 0; if (t) goto L8b2ae74; r2 = *(int *)(r1 + 8); L8b2ae74:; r0 = r2;  return r0; }
}
