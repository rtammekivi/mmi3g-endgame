/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct P8 { int a, b; };
void f081212aa(P8 *d, const P8 *s) __asm__("FUN_081212aa");
void f081212aa(P8 *d, const P8 *s)
{
    d->a = s->a;
    d->b = s->b;
}
