/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void pre086d43ac(void *p) __asm__("FUN_086b1bd4");
void post086d43ac(void *p) __asm__("FUN_086db000");
struct T086d43ac {
    char pad[356];
    void *m356;
    void f() __asm__("FUN_086d43ac");
};
void T086d43ac::f()
{
    pre086d43ac(this);
    if (m356)
        post086d43ac(m356);
}
