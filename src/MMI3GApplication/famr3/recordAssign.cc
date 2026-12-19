struct S {
    S &operator=(const S &o) __asm__("FUN_080641d0");
    int p;
};
struct E {
    int a;
    int b;
    S s;
    char c12;
    char c13;
    char c14;
    int m16;
    E &operator=(const E &o) __asm__("FUN_085199c8");
};
E &E::operator=(const E &o)
{
    a = o.a;
    b = o.b;
    s = o.s;
    c12 = o.c12;
    c13 = o.c13;
    c14 = o.c14;
    m16 = o.m16;
    return *this;
}
struct E2 {
    int a;
    int b;
    S s;
    char c12;
    char c13;
    char c14;
    int m16;
    E2 &operator=(const E2 &o) __asm__("FUN_0851fd10");
};
E2 &E2::operator=(const E2 &o)
{
    a = o.a;
    b = o.b;
    s = o.s;
    c12 = o.c12;
    c13 = o.c13;
    c14 = o.c14;
    m16 = o.m16;
    return *this;
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
