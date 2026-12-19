/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9T0831b2d4C1Ei=0x08323508 _ZN9T0831c280C1Ei=0x08323508 _ZN9T0831d820C1Ei=0x08323508 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T0831b2d4 {
    T0831b2d4(int v);
    int v;
};
void base0831b2d4(char *self, int a, int b, const T0831b2d4 &t, int k) __asm__("FUN_08320ed4");
void lst0831b2d4(char *p, int v) __asm__("FUN_0831b288");
void str0831b2d4(char *p, const int &s) __asm__("FUN_08078b38");
static inline void init0831b2d4(char *self, int a, int b)
{
    base0831b2d4(self, a, b, T0831b2d4(0), 0x9a6b4c0);
}
void f0831b2d4(char *self, int a, int b, int c, int d, int e, int g, int h, const int &s) __asm__("FUN_0831b2d4");
void f0831b2d4(char *self, int a, int b, int c, int d, int e, int g, int h, const int &s)
{
    init0831b2d4(self, a, b);
    *(int *)self = 0x9487f98;
    *(int *)(self + 24) = c;
    *(int *)(self + 20) = e;
    lst0831b2d4(self + 28, d);
    *(int *)(self + 44) = g;
    *(int *)(self + 48) = h;
    str0831b2d4(self + 52, s);
}

struct T0831c280 {
    T0831c280(int v);
    int v;
};
void base0831c280(char *self, int a, int b, const T0831c280 &t, int k) __asm__("FUN_08320ed4");
void lst0831c280(char *p, int v) __asm__("FUN_0831b288");
void str0831c280(char *p, const int &s) __asm__("FUN_08078b38");
static inline void init0831c280(char *self, int a, int b)
{
    base0831c280(self, a, b, T0831c280(0), 0x9a6b4c0);
}
void f0831c280(char *self, int a, int b, int c, int d, int e, int g, int h, const int &s) __asm__("FUN_0831c280");
void f0831c280(char *self, int a, int b, int c, int d, int e, int g, int h, const int &s)
{
    init0831c280(self, a, b);
    *(int *)self = 0x9488134;
    *(int *)(self + 24) = c;
    *(int *)(self + 20) = e;
    lst0831c280(self + 28, d);
    *(int *)(self + 44) = g;
    *(int *)(self + 48) = h;
    str0831c280(self + 52, s);
}

struct T0831d820 {
    T0831d820(int v);
    int v;
};
void base0831d820(char *self, int a, int b, const T0831d820 &t, int k) __asm__("FUN_08320ed4");
void lst0831d820(char *p, int v) __asm__("FUN_0831b288");
void str0831d820(char *p, const int &s) __asm__("FUN_08078b38");
static inline void init0831d820(char *self, int a, int b)
{
    base0831d820(self, a, b, T0831d820(0), 0x9a6b4c0);
}
void f0831d820(char *self, int a, int b, int c, int d, int e, int g, int h, const int &s) __asm__("FUN_0831d820");
void f0831d820(char *self, int a, int b, int c, int d, int e, int g, int h, const int &s)
{
    init0831d820(self, a, b);
    *(int *)self = 0x94882ac;
    *(int *)(self + 24) = c;
    *(int *)(self + 20) = e;
    lst0831d820(self + 28, d);
    *(int *)(self + 44) = g;
    *(int *)(self + 48) = h;
    str0831d820(self + 52, s);
}
