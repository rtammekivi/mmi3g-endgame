/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g0903d2e4(char *, char *) __asm__("FUN_0874bde8");
int f0903d2e4(char *self, char c) __asm__("FUN_0903d2e4");
int f0903d2e4(char *self, char c)
{
    char t = c;
    return g0903d2e4(self + 72, &t) != -1;
}