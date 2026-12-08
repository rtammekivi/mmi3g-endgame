/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int s1086700b4(char *) __asm__("FUN_08669dac");
void s2086700b4(int, int, int, int) __asm__("FUN_08663f1c");
int s3086700b4(char *, int, int, int) __asm__("FUN_0866fd20");
int f086700b4(char *self, int a, int b, int c) __asm__("FUN_086700b4");
int f086700b4(char *self, int a, int b, int c)
{
    s2086700b4(s1086700b4(self), c, b, -1);
    return s3086700b4(self, a, b, c);
}
