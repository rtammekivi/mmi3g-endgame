/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt086e40b8[] __asm__("d_095ce6f8");
void base086e40b8(char *) __asm__("FUN_0807d4c8");
void f086e40b8(char *self) __asm__("FUN_086e40b8");
void f086e40b8(char *self)
{
    *(char **)self = vt086e40b8;
    *(char **)(self + 4) = vt086e40b8 + 48;
    base086e40b8(self);
}
