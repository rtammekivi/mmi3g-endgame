/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
extern char vt087368c8[] __asm__("d_09a31390");
int g087368c8(char **) __asm__("FUN_0873688c");
void f087368c8(char **self) __asm__("FUN_087368c8");
void f087368c8(char **self)
{
    self[0] = vt087368c8;
    self[1] = vt087368c8;
    g087368c8(self);
}

