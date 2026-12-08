/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9A0861da08C1ERKS_=0x8078b38 _ZN9S0861da08C2ERK9A0861da08RKi=0x0861da08 _ZN9A0861da48C1ERKS_=0x8078b38 _ZN9S0861da48C2ERK9A0861da48RKi=0x0861da48 _ZN9A0864cff4C1ERKS_=0x8609b84 _ZN9S0864cff4C2ERK9A0864cff4RKi=0x0864cff4 */
struct A0861da08 {
    char m[4];
    A0861da08(const A0861da08 &);
};
struct S0861da08 {
    A0861da08 s;
    int f;
    S0861da08(const A0861da08 &a, const int &b);
};
S0861da08::S0861da08(const A0861da08 &a, const int &b) : s(a), f(b)
{
}

struct A0861da48 {
    char m[4];
    A0861da48(const A0861da48 &);
};
struct S0861da48 {
    A0861da48 s;
    int f;
    S0861da48(const A0861da48 &a, const int &b);
};
S0861da48::S0861da48(const A0861da48 &a, const int &b) : s(a), f(b)
{
}

struct A0864cff4 {
    char m[12];
    A0864cff4(const A0864cff4 &);
};
struct S0864cff4 {
    A0864cff4 s;
    int f;
    S0864cff4(const A0864cff4 &a, const int &b);
};
S0864cff4::S0864cff4(const A0864cff4 &a, const int &b) : s(a), f(b)
{
}

