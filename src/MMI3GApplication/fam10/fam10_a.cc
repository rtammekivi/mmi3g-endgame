/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9S085647fcC1ERKS_=0x085647fc _ZN4StrBC1ERKS_=0x08078b38 */
extern char e9a[] __asm__("d_09a31390");
int g085d0020(int, int, int) __asm__("FUN_085cffa8");
int f085d0020(int *a, int *b) __asm__("FUN_085d0020");
int f085d0020(int *a, int *b)
{
    int r = 0;
    if (a[0] == b[0]) {
        if (a[0] != 0)
            r = g085d0020(a[2], b[2], a[0]);
        else
            r = 1;
    }
    return r;
}
void f08574b88(int *s) __asm__("FUN_08574b88");
void f08574b88(int *s) { s[0] = (int)e9a; s[8] = (int)e9a; s[13] = (int)e9a; s[14] = (int)e9a; }
void f08586214(int *s) __asm__("FUN_08586214");
void f08586214(int *s) { s[0] = (int)e9a; s[1] = (int)e9a; s[2] = (int)e9a; s[3] = (int)e9a; }
void f08539acc(int *s) __asm__("FUN_08539acc");
void f08539acc(int *s) { s[0] = 0; s[1] = (int)e9a; s[2] = 0; *(long long *)(s + 3) = 0; *(long long *)(s + 5) = 0; *(long long *)(s + 7) = 0; }
struct Str085f7180 {
    int x;
    Str085f7180 &operator=(const Str085f7180 &o) __asm__("FUN_080641d0");
};
struct S085f7180 {
    int a;
    Str085f7180 b;
    S085f7180 &operator=(const S085f7180 &o) __asm__("FUN_085f7180");
};
S085f7180 &S085f7180::operator=(const S085f7180 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
    }
    return *this;
}
struct Str085f73e8 {
    int x;
    Str085f73e8 &operator=(const Str085f73e8 &o) __asm__("FUN_080641d0");
};
struct S085f73e8 {
    int a;
    Str085f73e8 b;
    S085f73e8 &operator=(const S085f73e8 &o) __asm__("FUN_085f73e8");
};
S085f73e8 &S085f73e8::operator=(const S085f73e8 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
    }
    return *this;
}
struct Sub0854598c {
    int x;
    Sub0854598c &operator=(const Sub0854598c &o) __asm__("FUN_085446a4");
};
struct S0854598c {
    char a;
    Sub0854598c b;
    S0854598c &operator=(const S0854598c &o) __asm__("FUN_0854598c");
};
S0854598c &S0854598c::operator=(const S0854598c &o)
{
    if (this != &o) {
        a = o.a;
        b = o.b;
    }
    return *this;
}
struct StrA {
    int x;
    StrA &operator=(const StrA &o) __asm__("FUN_080641d0");
};
struct S085f749c {
    int a, b, c;
    char d;
    int e;
    StrA f;
    S085f749c &operator=(const S085f749c &o) __asm__("FUN_085f749c");
};
S085f749c &S085f749c::operator=(const S085f749c &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        e = o.e;
        f = o.f;
    }
    return *this;
}
struct S085f7238 {
    int a, b, c, d, e;
    char f;
    int g, h;
    StrA i;
    S085f7238 &operator=(const S085f7238 &o) __asm__("FUN_085f7238");
};
S085f7238 &S085f7238::operator=(const S085f7238 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        e = o.e;
        f = o.f;
        g = o.g;
        h = o.h;
        i = o.i;
    }
    return *this;
}
struct SubB {
    int x;
    SubB &operator=(const SubB &o) __asm__("FUN_080b1208");
};
struct S085446a4 {
    int pad, a, b;
    StrA c;
    SubB d;
    int pad2[3];
    int e, f;
    S085446a4 &operator=(const S085446a4 &o) __asm__("FUN_085446a4");
};
S085446a4 &S085446a4::operator=(const S085446a4 &o)
{
    if (this != &o) {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        e = o.e;
        f = o.f;
    }
    return *this;
}
int g085f8028(int, int, int) __asm__("FUN_085f7fb0");
int f085f8028(int *a, int *b) __asm__("FUN_085f8028");
int f085f8028(int *a, int *b)
{
    int r = 0;
    if (a[0] == b[0]) {
        if (a[0] != 0)
            r = g085f8028(a[2], b[2], a[0]);
        else
            r = 1;
    }
    return r;
}
int g085f80cc(int, int, int) __asm__("FUN_085f8054");
int f085f80cc(int *a, int *b) __asm__("FUN_085f80cc");
int f085f80cc(int *a, int *b)
{
    int r = 0;
    if (a[0] == b[0]) {
        if (a[0] != 0)
            r = g085f80cc(a[2], b[2], a[0]);
        else
            r = 1;
    }
    return r;
}
struct StrC {
    int x;
    StrC &operator=(const StrC &o) __asm__("FUN_080641d0");
};
struct S0856543c {
    int a, b;
    StrC s;
    int c, d;
    S0856543c &operator=(const S0856543c &o) __asm__("FUN_0856543c");
};
S0856543c &S0856543c::operator=(const S0856543c &o)
{
    a = o.a;
    b = o.b;
    s = o.s;
    c = o.c;
    d = o.d;
    return *this;
}
struct S08578338 {
    int a, b, c;
    StrC s;
    int d;
    S08578338 &operator=(const S08578338 &o) __asm__("FUN_08578338");
};
S08578338 &S08578338::operator=(const S08578338 &o)
{
    a = o.a;
    b = o.b;
    c = o.c;
    s = o.s;
    d = o.d;
    return *this;
}
struct P2 { int x, y; };
struct S085bd260 {
    int pad;
    P2 p;
    StrC s;
    int d;
    S085bd260 &operator=(const S085bd260 &o) __asm__("FUN_085bd260");
};
S085bd260 &S085bd260::operator=(const S085bd260 &o)
{
    if (this != &o) {
        p = o.p;
        s = o.s;
        d = o.d;
    }
    return *this;
}
struct StrB {
    int x;
    StrB(const StrB &);
};
struct S085647fc {
    int a, b;
    StrB s;
    int c, d;
    S085647fc(const S085647fc &o);
};
S085647fc::S085647fc(const S085647fc &o) : a(o.a), b(o.b), s(o.s), c(o.c), d(o.d) {}
