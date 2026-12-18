/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1SC1EPKc=0x08078040 _ZN1SD1Ev=0x08077774 */
struct S {
    char b[4];
    S(const char *);
    ~S();
};
extern const char str08158ee4[] __asm__("s_093ff154");
void *alloc08158ee4(int) __asm__("FUN_0807e738");
void ctor08158ee4(void *, const S &, int, const S &, int, int, const int &) __asm__("FUN_08158e20");
void *f08158ee4(int, int b, int c) __asm__("FUN_08158ee4");
void *f08158ee4(int, int b, int c)
{
    S x(str08158ee4);
    S y(str08158ee4);
    int k = 4;
    void *p = alloc08158ee4(432);
    if (p)
        ctor08158ee4(p, x, b, y, c, 1, k);
    return p;
}
