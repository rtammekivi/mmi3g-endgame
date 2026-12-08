/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
int f086d7db8(char *self) __asm__("FUN_086d7db8");
int f086d7db8(char *self)
{
    char *s = self + 64;
    G g(*(const void **)(s + 12));
    return 3;
}

int f086d7f68(char *self) __asm__("FUN_086d7f68");
int f086d7f68(char *self)
{
    char *s = self + 64;
    G g(*(const void **)(s + 12));
    return 5;
}

int f086d7fa4(char *self) __asm__("FUN_086d7fa4");
int f086d7fa4(char *self)
{
    char *s = self + 64;
    G g(*(const void **)(s + 12));
    return 0;
}
