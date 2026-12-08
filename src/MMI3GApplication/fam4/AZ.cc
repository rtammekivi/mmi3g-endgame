/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
void f08689f8c(char *self, int a) __asm__("FUN_08689f8c");
void f08689f8c(char *self, int a)
{
    G g(*(const void **)(self + 24));
    *(int *)(self + 4) = a;
}

void f08689fec(char *self, int a) __asm__("FUN_08689fec");
void f08689fec(char *self, int a)
{
    G g(*(const void **)(self + 24));
    *(int *)(self + 16) = a;
}

void f0868a04c(char *self, int a) __asm__("FUN_0868a04c");
void f0868a04c(char *self, int a)
{
    G g(*(const void **)(self + 24));
    *(int *)(self + 20) = a;
}
