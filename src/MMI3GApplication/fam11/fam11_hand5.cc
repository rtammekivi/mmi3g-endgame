/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN4Sub1aSERKS_=0x08609dd0 _ZN4Sub2aSERKS_=0x0865c69c _ZN9S0860cf5cC2ERK9CHBStringRK3E12=0x0860cf5c _ZN9S0860a510C2ERKS_=0x0860a510 */
#include "CHBString.h"

extern const char s0861d03c[] __asm__("s_095a7e30");
CHBString f0861d03c(int, int a) __asm__("FUN_0861d03c");
CHBString f0861d03c(int, int a)
{
    CHBString s;
    s.format(s0861d03c, a);
    return s;
}

extern const char s0865569c[] __asm__("s_095b28c8");
void g0865569c(char *, const CHBString &) __asm__("FUN_08655534");
void f0865569c(char *self, int a) __asm__("FUN_0865569c");
void f0865569c(char *self, int a)
{
    CHBString s;
    s.format(s0865569c, a);
    g0865569c(self, s);
}

extern const char s086556f0[] __asm__("s_095b28ec");
void f086556f0(char *self, int a, const int &b) __asm__("FUN_086556f0");
void f086556f0(char *self, int a, const int &b)
{
    CHBString s;
    s.format(s086556f0, a, b);
    g0865569c(self, s);
}

struct X08641f34 {
    int pad;
    CHBString a;
    CHBString b;
    unsigned char c;
};
extern const char s08641f34[] __asm__("s_095b0bbc");
CHBString f08641f34(int, const X08641f34 &x) __asm__("FUN_08641f34");
CHBString f08641f34(int, const X08641f34 &x)
{
    CHBString s;
    s.format(s08641f34, x.a.c_str(), x.b.c_str(), x.c);
    return s;
}

struct Sub1 {
    char m[12];
    Sub1 &operator=(const Sub1 &) __asm__("FUN_08609dd0");
};
struct S0865bce0 {
    int a;
    Sub1 s;
    S0865bce0 &operator=(const S0865bce0 &o) __asm__("FUN_0865bce0");
};
S0865bce0 &S0865bce0::operator=(const S0865bce0 &o)
{
    if (this != &o) {
        a = o.a;
        s = o.s;
    }
    return *this;
}
struct Sub2 {
    char m[12];
    Sub2 &operator=(const Sub2 &) __asm__("FUN_0865c69c");
};
struct S0865c6d0 {
    int a;
    Sub2 s;
    S0865c6d0 &operator=(const S0865c6d0 &o) __asm__("FUN_0865c6d0");
};
S0865c6d0 &S0865c6d0::operator=(const S0865c6d0 &o)
{
    if (this != &o) {
        a = o.a;
        s = o.s;
    }
    return *this;
}
struct E56 {
    char m[56];
};
struct S0865c040 {
    int a;
    E56 e;
    S0865c040 &operator=(const S0865c040 &o) __asm__("FUN_0865c040");
};
S0865c040 &S0865c040::operator=(const S0865c040 &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}
struct E12 {
    int x, y, z;
};
struct S0860cf5c {
    CHBString s;
    E12 e;
    S0860cf5c(const CHBString &a, const E12 &b);
};
S0860cf5c::S0860cf5c(const CHBString &a, const E12 &b) : s(a), e(b)
{
}
struct S0860a510 {
    CHBString s;
    E12 e;
    S0860a510(const S0860a510 &o);
};
S0860a510::S0860a510(const S0860a510 &o) : s(o.s), e(o.e)
{
}
