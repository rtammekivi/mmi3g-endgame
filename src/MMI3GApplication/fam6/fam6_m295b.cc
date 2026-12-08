/* cflags: -gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
void g74fc(char *) __asm__("FUN_08a11fe4");
void f089f74fc(char *self) __asm__("FUN_089f74fc");
void f089f74fc(char *self)
{
    void (*cb)(char *) = *(void (**)(char *))(self + 0x328);
    if (cb)
        cb(self);
    g74fc(self + 4);
}
typedef int (*Fp)(int *);
void f089f7700(char *self, int *p, int x) __asm__("FUN_089f7700");
void f089f7700(char *self, int *p, int x)
{
    char *q = self + 0x2bc;
    p[0] = x;
    p[1] = *(int *)(q + 36);
    *(int **)(q + 36) = p;
    (*(Fp **)(self + 0x334))[1](p);
}
struct N77d8 { int k; N77d8 *next; };
N77d8 *f089f77d8(char *self, int key) __asm__("FUN_089f77d8");
N77d8 *f089f77d8(char *self, int key)
{
    for (N77d8 *n = *(N77d8 **)(self + 0x2e0); n; n = n->next)
        if (n->k == key)
            return n;
    return 0;
}
struct N78bc { N78bc *next; int pad; int pad2; int k; };
N78bc *f089f78bc(char *self, int key) __asm__("FUN_089f78bc");
N78bc *f089f78bc(char *self, int key)
{
    for (N78bc *n = *(N78bc **)(self + 0x2e4); n; n = n->next)
        if (n->k == key)
            return n;
    return 0;
}
struct N7800 { int a; N7800 *next; int pad[10]; int f48; };
void f089f7800(char *self) __asm__("FUN_089f7800");
void f089f7800(char *self)
{
    for (N7800 *n = *(N7800 **)(self + 0x2e0); n; n = n->next)
        n->f48 = 0;
}
int g7500() __asm__("FUN_089f75ae");
void f089f8304(char *self) __asm__("FUN_089f8304");
void f089f8304(char *self)
{
    int *p = (int *)(self + 0x33c);
    int v = *p;
    if (v) {
        *(int *)(g7500() + 0xc770) = v;
        *p = 0;
    }
}
int f089f9e58(int, int, char *c) __asm__("FUN_089f9e58");
int f089f9e58(int, int, char *c)
{
    char *p = c + 0x14c8;
    if (!p)
        return 0;
    return (*(unsigned *)(p + 32) >> 2) & 1;
}
int g9e7c(int) __asm__("FUN_08b8f718");
int f089f9e7c(int, char *a) __asm__("FUN_089f9e7c");
int f089f9e7c(int, char *a)
{
    if (a && *(int *)(a + 0x1750))
        return g9e7c(*(int *)(a + 0x1750));
    return 0;
}
void gdel(int) __asm__("FUN_08b03e10");
void f089fa0bc(int, int *p) __asm__("FUN_089fa0bc");
void f089fa0bc(int, int *p)
{
    if (p[1]) {
        gdel(p[1]);
        p[1] = 0;
    }
    if (p[2]) {
        gdel(p[2]);
        p[2] = 0;
    }
}
void gdel2(int) __asm__("FUN_08b03ec4");
void f089fbccc(int *p) __asm__("FUN_089fbccc");
void f089fbccc(int *p)
{
    if (*p) {
        gdel2(*p);
        *p = 0;
    }
}
void f089fbcf8(int *p) __asm__("FUN_089fbcf8");
void f089fbcf8(int *p)
{
    if (p[0]) {
        gdel2(p[0]);
        p[0] = 0;
    }
    if (p[1]) {
        gdel2(p[1]);
        p[1] = 0;
    }
}
void gh(int, int) __asm__("FUN_08aee820");
void f089fbddc(int *p) __asm__("FUN_089fbddc");
void f089fbddc(int *p)
{
    if (p[1])
        gh(p[1], -1);
    if (p[0])
        gh(p[0], -1);
}
void f089fbe98(int *p) __asm__("FUN_089fbe98");
void f089fbe98(int *p)
{
    if (p[0])
        gh(p[0], -1);
    if (p[1])
        gh(p[1], -1);
}
void gms(void *, int, int) __asm__("FUN_08a68268");
void f089fbb08(void *p) __asm__("FUN_089fbb08");
void f089fbb08(void *p) { gms(p, 0, 12); }
int f089fba2c(char *self, int a) __asm__("FUN_089fba2c");
int f089fba2c(char *self, int a)
{
    char *q = self + 0x2bc;
    if (*(int *)(q + 16) != a)
        return -1;
    *(int *)(self + 0x2a4) = 0;
    *(int *)(q + 16) = 0;
    return 0;
}
void gbc5c(char *) __asm__("FUN_089fbc5c");
void f089fbc74(char *self, int a) __asm__("FUN_089fbc74");
void f089fbc74(char *self, int a)
{
    *(int *)(self + 0x2cc) = a;
    if (a > 1000)
        *(int *)(self + 0x2cc - 40) = 1;
    gbc5c(self);
}
int gA() __asm__("FUN_08b03e80");
void gB(int *) __asm__("FUN_08b03ea8");
void gC(int) __asm__("FUN_08a1ec28");
void gD(int *) __asm__("FUN_08b03e3c");
void f089ffa34(int *self) __asm__("FUN_089ffa34");
void f089ffa34(int *self)
{
    gC(gA());
    gB(self);
    gD(self);
}
int f089ffe58(int *self) __asm__("FUN_089ffe58");
int f089ffe58(int *self)
{
    char *o = (char *)gA();
    int v = *(int *)(o + 60);
    gB(self);
    return v;
}
int f089ffe8c(int *self) __asm__("FUN_089ffe8c");
int f089ffe8c(int *self)
{
    char *o = (char *)gA();
    int v = *(int *)(o + 64);
    gB(self);
    return v;
}
int f089ffec4(int *self) __asm__("FUN_089ffec4");
int f089ffec4(int *self)
{
    char *o = (char *)gA();
    int v = *(int *)(o + 68);
    gB(self);
    return v;
}
void g96d4(char *) __asm__("FUN_089f74fc");
int f089f96d4(char *self) __asm__("FUN_089f96d4");
int f089f96d4(char *self)
{
    char *q = self + 0x27c;
    if (*(int *)(q + 44)) {
        *(int *)(q + 44) = 0;
        g96d4(self);
    }
    return 0;
}
