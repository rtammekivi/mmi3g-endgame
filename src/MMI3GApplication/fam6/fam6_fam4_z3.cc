/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */


struct B0895a85c { char b[-(-12)]; };

void c0895a85c(B0895a85c *) __asm__("FUN_0907a860");
void g0895a85c(char *, int, B0895a85c *) __asm__("FUN_0895a7dc");
void d0895a85c(B0895a85c *) __asm__("FUN_0871bb10");
void f0895a85c(char *self) __asm__("FUN_0895a85c");
void f0895a85c(char *self)
{
    B0895a85c b;
    c0895a85c(&b);
    g0895a85c(self, 0, &b);
    d0895a85c(&b);
}
