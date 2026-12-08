/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const char info0867b7b8[] __asm__("d_09ce3c30");
void f0867b7b8(char *self, int v) __asm__("FUN_0867b7b8");
void f0867b7b8(char *self, int v)
{
    G g(info0867b7b8);
    *(char *)(self + 945) = v;
}

extern const char info0867bb98[] __asm__("d_09ce3c30");
void f0867bb98(char *self, int v) __asm__("FUN_0867bb98");
void f0867bb98(char *self, int v)
{
    G g(info0867bb98);
    *(char *)(self + 944) = v;
}

extern const char info0867cba8[] __asm__("d_09ce3c30");
void f0867cba8(char *self, int v) __asm__("FUN_0867cba8");
void f0867cba8(char *self, int v)
{
    G g(info0867cba8);
    *(char *)(self + 728) = v;
}
