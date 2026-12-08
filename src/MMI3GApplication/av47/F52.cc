/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
void sub08664ffc(char *) __asm__("FUN_08664fc0");
void f08664ffc(char *self) __asm__("FUN_08664ffc");
void f08664ffc(char *self)
{
    G g(*(const void **)(self + 1616));
    sub08664ffc(self + 292);
}

void sub08665ba8(char *) __asm__("FUN_08665b6c");
void f08665ba8(char *self) __asm__("FUN_08665ba8");
void f08665ba8(char *self)
{
    G g(*(const void **)(self + 1616));
    sub08665ba8(self + 416);
}

void sub086660d4(char *) __asm__("FUN_08666098");
void f086660d4(char *self) __asm__("FUN_086660d4");
void f086660d4(char *self)
{
    G g(*(const void **)(self + 1616));
    sub086660d4(self + 776);
}
