/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g086c24e4(char *, int) __asm__("FUN_086c20ec");
void f086c24e4(char *self, int *a) __asm__("FUN_086c24e4");
void f086c24e4(char *self, int *a)
{
    char *s = self + 124;
    *(int *)(s + 40) = *a;
    g086c24e4(self, 0xc0000008);
}
