/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char va0874d660[] __asm__("d_095e1048");
extern char vb0874d660[] __asm__("d_095e10cc");
void s10874d660(char *) __asm__("FUN_0809b908");
void s20874d660(char *) __asm__("FUN_0809cfb4");
void base0874d660(char *) __asm__("FUN_080ab768");
void del0874d660(char *) __asm__("FUN_0807e414");
void d0874d660(char *self) __asm__("FUN_0874d660");
void d0874d660(char *self)
{
    *(char **)self = va0874d660;
    register int k __asm__("r0") = 140;
    *(char **)(self + k) = vb0874d660;
    s10874d660(self + 380);
    s20874d660(self + 356);
    base0874d660(self);
    del0874d660(self);
}
