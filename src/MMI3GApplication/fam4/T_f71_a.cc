/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt086f9350[] __asm__("d_095d3060");
void base086f9350(int *) __asm__("FUN_086f5ef8");
void f086f9350(int *self) __asm__("FUN_086f9350");
void f086f9350(int *self)
{
    *(char **)self = vt086f9350;
    self[4 / 4] = 0;
    base086f9350(self);
}
