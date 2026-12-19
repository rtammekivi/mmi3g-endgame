/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void base08319460(char *self, int a, int b, int c, int d) __asm__("FUN_08320ed4");
void init08319460(char *p) __asm__("FUN_08324248");
void f08319460(char *self, int a, int b, int c, int d) __asm__("FUN_08319460");
void f08319460(char *self, int a, int b, int c, int d)
{
    base08319460(self, a, b, c, d);
    *(int *)self = 0x9487cd4;
    init08319460(self + 20);
}

void base08319c20(char *self, int a, int b, int c, int d) __asm__("FUN_08320ed4");
void init08319c20(char *p) __asm__("FUN_08324444");
void f08319c20(char *self, int a, int b, int c, int d) __asm__("FUN_08319c20");
void f08319c20(char *self, int a, int b, int c, int d)
{
    base08319c20(self, a, b, c, d);
    *(int *)self = 0x9487d74;
    init08319c20(self + 20);
}
