/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern char v08689e7c[] __asm__("d_095bdc0c");
void f08689e7c(char *self) __asm__("FUN_08689e7c");
void f08689e7c(char *self)
{
    *(char **)self = v08689e7c;
    G g(*(const void **)(self + 24));
}

extern char v08689eb0[] __asm__("d_095bdc0c");
void f08689eb0(char *self) __asm__("FUN_08689eb0");
void f08689eb0(char *self)
{
    *(char **)self = v08689eb0;
    G g(*(const void **)(self + 24));
}
