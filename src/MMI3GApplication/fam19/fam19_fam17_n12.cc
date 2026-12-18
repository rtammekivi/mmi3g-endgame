/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char va08551988[] __asm__("d_0955a774");
extern char vb08551988[] __asm__("d_0955a7f8");
void sub08551988(char *) __asm__("FUN_0809cfb4");
void base08551988(char *) __asm__("FUN_080ab768");
void del08551988(char *) __asm__("FUN_0807e414");
void d08551988(char *self) __asm__("FUN_08551988");
void d08551988(char *self)
{
    *(char **)self = va08551988;
    register int k __asm__("r0") = 140;
    *(char **)(self + k) = vb08551988;
    sub08551988(self + 380);
    sub08551988(self + 356);
    base08551988(self);
    del08551988(self);
}

extern char va0875f8a4[] __asm__("d_095e4190");
extern char vb0875f8a4[] __asm__("d_095e4214");
void sub0875f8a4(char *) __asm__("FUN_0809cfb4");
void base0875f8a4(char *) __asm__("FUN_080ab768");
void del0875f8a4(char *) __asm__("FUN_0807e414");
void d0875f8a4(char *self) __asm__("FUN_0875f8a4");
void d0875f8a4(char *self)
{
    *(char **)self = va0875f8a4;
    register int k __asm__("r0") = 140;
    *(char **)(self + k) = vb0875f8a4;
    sub0875f8a4(self + 380);
    sub0875f8a4(self + 356);
    base0875f8a4(self);
    del0875f8a4(self);
}
