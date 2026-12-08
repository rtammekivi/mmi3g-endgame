/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */


struct B0873eff0 { char b[-(-8)]; };

void c0873eff0(B0873eff0 *) __asm__("FUN_0873dc1c");
void g0873eff0(char *, int, B0873eff0 *) __asm__("FUN_0873ef6c");
void d0873eff0(B0873eff0 *) __asm__("FUN_0873d97a");
void f0873eff0(char *self) __asm__("FUN_0873eff0");
void f0873eff0(char *self)
{
    B0873eff0 b;
    c0873eff0(&b);
    g0873eff0(self, 0, &b);
    d0873eff0(&b);
}
