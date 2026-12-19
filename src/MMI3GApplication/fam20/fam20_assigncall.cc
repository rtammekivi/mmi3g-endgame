/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
struct A0834c48c {
    char m[4];
    A0834c48c &operator=(const A0834c48c &) __asm__("FUN_080641d0");
};
struct E0834c48c {
    char m[12];
    E0834c48c &operator=(const E0834c48c &) __asm__("FUN_0834b9fe");
};
struct S0834c48c {
    A0834c48c a;
    E0834c48c e;
    S0834c48c &operator=(const S0834c48c &o) __asm__("FUN_0834c48c");
};
S0834c48c &S0834c48c::operator=(const S0834c48c &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}

struct A0851ab04 {
    char m[72];
    A0851ab04 &operator=(const A0851ab04 &) __asm__("FUN_08c7b90c");
};
struct E0851ab04 {
    char m[12];
    E0851ab04 &operator=(const E0851ab04 &) __asm__("FUN_0807d6b4");
};
struct S0851ab04 {
    A0851ab04 a;
    E0851ab04 e;
    S0851ab04 &operator=(const S0851ab04 &o) __asm__("FUN_0851ab04");
};
S0851ab04 &S0851ab04::operator=(const S0851ab04 &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}

struct A0868b7f0 {
    char m[4];
    A0868b7f0 &operator=(const A0868b7f0 &) __asm__("FUN_080641d0");
};
struct E0868b7f0 {
    char m[12];
    E0868b7f0 &operator=(const E0868b7f0 &) __asm__("FUN_0860cf8c");
};
struct S0868b7f0 {
    A0868b7f0 a;
    E0868b7f0 e;
    S0868b7f0 &operator=(const S0868b7f0 &o) __asm__("FUN_0868b7f0");
};
S0868b7f0 &S0868b7f0::operator=(const S0868b7f0 &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}

