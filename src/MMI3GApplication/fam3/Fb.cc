/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R08675120C1EPKv=0x08609b84 _ZN9R0867516cC1EPKv=0x08609b84 _ZN9R0867b730C1EPKv=0x08656090 _ZN9R0867bb00C1EPKv=0x08609b84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R08675120 {
    R08675120(const void *);
    ~R08675120();
    int m_;
};
extern const char info08675120[] __asm__("d_09ce3c30");
R08675120 f08675120(char *self) __asm__("FUN_08675120");
R08675120 f08675120(char *self)
{
    G g(info08675120);
    return R08675120(self + 1060);
}

struct R0867516c {
    R0867516c(const void *);
    ~R0867516c();
    int m_;
};
extern const char info0867516c[] __asm__("d_09ce3c30");
R0867516c f0867516c(char *self) __asm__("FUN_0867516c");
R0867516c f0867516c(char *self)
{
    G g(info0867516c);
    return R0867516c(self + 1072);
}

struct R0867b730 {
    R0867b730(const void *);
    ~R0867b730();
    int m_;
};
extern const char info0867b730[] __asm__("d_09ce3c30");
R0867b730 f0867b730(char *self) __asm__("FUN_0867b730");
R0867b730 f0867b730(char *self)
{
    G g(info0867b730);
    return R0867b730(self + 868);
}

struct R0867bb00 {
    R0867bb00(const void *);
    ~R0867bb00();
    int m_;
};
extern const char info0867bb00[] __asm__("d_09ce3c30");
R0867bb00 f0867bb00(char *self) __asm__("FUN_0867bb00");
R0867bb00 f0867bb00(char *self)
{
    G g(info0867bb00);
    return R0867bb00(self + 952);
}
