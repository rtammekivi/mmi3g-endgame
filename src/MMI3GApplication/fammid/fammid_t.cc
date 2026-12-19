/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9T0831ef2cC1Ei=0x08323508 _ZN9T0831f9b0C1Ei=0x08323508 _ZN9T08321630C1Ei=0x08323508 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T0831ef2c {
    T0831ef2c(int v);
    int v;
};
void base0831ef2c(char *self, int a, int b, const T0831ef2c &t, int k) __asm__("FUN_08320ed4");
static inline void init0831ef2c(char *self, int a, int b)
{
    base0831ef2c(self, a, b, T0831ef2c(0), 0x9a6b4c0);
}
void f0831ef2c(char *self, int a, int b, int c) __asm__("FUN_0831ef2c");
void f0831ef2c(char *self, int a, int b, int c)
{
    init0831ef2c(self, a, b);
    *(int *)(self + 20) = c;
    *(int *)self = 0x948849c;
}

struct T0831f9b0 {
    T0831f9b0(int v);
    int v;
};
void base0831f9b0(char *self, int a, int b, const T0831f9b0 &t, int k) __asm__("FUN_08320ed4");
static inline void init0831f9b0(char *self, int a, int b)
{
    base0831f9b0(self, a, b, T0831f9b0(0), 0x9a6b4c0);
}
void f0831f9b0(char *self, int a, int b, int c) __asm__("FUN_0831f9b0");
void f0831f9b0(char *self, int a, int b, int c)
{
    init0831f9b0(self, a, b);
    *(int *)(self + 20) = c;
    *(int *)self = 0x94885cc;
}

struct T08321630 {
    T08321630(int v);
    int v;
};
void base08321630(char *self, int a, int b, const T08321630 &t, int k) __asm__("FUN_08320ed4");
static inline void init08321630(char *self, int a, int b)
{
    base08321630(self, a, b, T08321630(0), 0x9a6b4c0);
}
void f08321630(char *self, int a, int b, int c) __asm__("FUN_08321630");
void f08321630(char *self, int a, int b, int c)
{
    init08321630(self, a, b);
    *(int *)(self + 20) = c;
    *(int *)self = 0x9488904;
}
