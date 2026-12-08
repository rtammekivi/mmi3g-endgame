/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int s10867010c(char *) __asm__("FUN_08669dac");
void s20867010c(int, int, int, int) __asm__("FUN_08663f1c");
int s30867010c(char *, int, int, int) __asm__("FUN_0866fd20");
int f0867010c(char *self, int a, int b, int c) __asm__("FUN_0867010c");
int f0867010c(char *self, int a, int b, int c)
{
    s20867010c(s10867010c(self), c, -1, b);
    return s30867010c(self, a, b, c);
}
