/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
void sub08663854(char *, const int &, int) __asm__("FUN_086637f0");
void f08663854(char *self, int a, int b) __asm__("FUN_08663854");
void f08663854(char *self, int a, int b)
{
    G g(*(const void **)(self + 1616));
    sub08663854(self + 1332, a, b);
}

void sub086638a4(char *, const int &, int) __asm__("FUN_086637f0");
void f086638a4(char *self, int a, int b) __asm__("FUN_086638a4");
void f086638a4(char *self, int a, int b)
{
    G g(*(const void **)(self + 1616));
    sub086638a4(self + 1212, a, b);
}

void sub086638f4(char *, const int &, int) __asm__("FUN_086637f0");
void f086638f4(char *self, int a, int b) __asm__("FUN_086638f4");
void f086638f4(char *self, int a, int b)
{
    G g(*(const void **)(self + 1616));
    sub086638f4(self + 864, a, b);
}

void sub08663944(char *, const int &, int) __asm__("FUN_086637f0");
void f08663944(char *self, int a, int b) __asm__("FUN_08663944");
void f08663944(char *self, int a, int b)
{
    G g(*(const void **)(self + 1616));
    sub08663944(self + 612, a, b);
}
