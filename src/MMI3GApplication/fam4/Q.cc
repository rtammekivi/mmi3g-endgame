/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
void f08689fc4(char *self) __asm__("FUN_08689fc4");
void f08689fc4(char *self)
{
    G g(*(const void **)(self + 24));
}

void f0868a024(char *self) __asm__("FUN_0868a024");
void f0868a024(char *self)
{
    G g(*(const void **)(self + 24));
}
