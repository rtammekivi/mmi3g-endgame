/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S0865bea8C2ERKiRKc=0x0865bea8 _ZN9S0865c06cC2ERKiRKs=0x0865c06c */
struct S0865bece {
    int a;
    char b;
    S0865bece &operator=(const S0865bece &o) __asm__("FUN_0865bece");
};
S0865bece &S0865bece::operator=(const S0865bece &o)
{
    if (this != &o) {
        a = o.a;
        b = o.b;
    }
    return *this;
}
struct S0865c092 {
    int a;
    short b;
    S0865c092 &operator=(const S0865c092 &o) __asm__("FUN_0865c092");
};
S0865c092 &S0865c092::operator=(const S0865c092 &o)
{
    if (this != &o) {
        a = o.a;
        b = o.b;
    }
    return *this;
}
struct S0865bea8 {
    int a;
    char b;
    S0865bea8(const int &x, const char &y);
};
S0865bea8::S0865bea8(const int &x, const char &y) : a(x), b(y)
{
}
struct S0865c06c {
    int a;
    short b;
    S0865c06c(const int &x, const short &y);
};
S0865c06c::S0865c06c(const int &x, const short &y) : a(x), b(y)
{
}
