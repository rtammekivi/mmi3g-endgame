/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
struct A0860cf8c {
    char m[4];
    A0860cf8c &operator=(const A0860cf8c &) __asm__("FUN_080641d0");
};
struct E0860cf8c {
    int x, y, z;
};
struct S0860cf8c {
    A0860cf8c a;
    E0860cf8c e;
    S0860cf8c &operator=(const S0860cf8c &o) __asm__("FUN_0860cf8c");
};
S0860cf8c &S0860cf8c::operator=(const S0860cf8c &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}

struct A0860f420 {
    char m[4];
    A0860f420 &operator=(const A0860f420 &) __asm__("FUN_080641d0");
};
struct E0860f420 {
    char m[12];
    E0860f420 &operator=(const E0860f420 &) __asm__("FUN_080b1208");
};
struct S0860f420 {
    A0860f420 a;
    E0860f420 e;
    S0860f420 &operator=(const S0860f420 &o) __asm__("FUN_0860f420");
};
S0860f420 &S0860f420::operator=(const S0860f420 &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}

struct A08612cbc {
    char m[4];
    A08612cbc &operator=(const A08612cbc &) __asm__("FUN_080641d0");
};
struct E08612cbc {
    char m[12];
    E08612cbc &operator=(const E08612cbc &) __asm__("FUN_08608ab8");
};
struct S08612cbc {
    A08612cbc a;
    E08612cbc e;
    S08612cbc &operator=(const S08612cbc &o) __asm__("FUN_08612cbc");
};
S08612cbc &S08612cbc::operator=(const S08612cbc &o)
{
    if (this != &o) {
        a = o.a;
        e = o.e;
    }
    return *this;
}

struct A0861da88 {
    char m[4];
    A0861da88 &operator=(const A0861da88 &) __asm__("FUN_080641d0");
};
struct S0861da88 {
    A0861da88 a;
    int f;
    S0861da88 &operator=(const S0861da88 &o) __asm__("FUN_0861da88");
};
S0861da88 &S0861da88::operator=(const S0861da88 &o)
{
    if (this != &o) {
        a = o.a;
        f = o.f;
    }
    return *this;
}

struct A0861dab8 {
    char m[4];
    A0861dab8 &operator=(const A0861dab8 &) __asm__("FUN_080641d0");
};
struct S0861dab8 {
    A0861dab8 a;
    int f;
    S0861dab8 &operator=(const S0861dab8 &o) __asm__("FUN_0861dab8");
};
S0861dab8 &S0861dab8::operator=(const S0861dab8 &o)
{
    if (this != &o) {
        a = o.a;
        f = o.f;
    }
    return *this;
}

struct A0864ee74 {
    char m[12];
    A0864ee74 &operator=(const A0864ee74 &) __asm__("FUN_08609dd0");
};
struct S0864ee74 {
    A0864ee74 a;
    int f;
    S0864ee74 &operator=(const S0864ee74 &o) __asm__("FUN_0864ee74");
};
S0864ee74 &S0864ee74::operator=(const S0864ee74 &o)
{
    if (this != &o) {
        a = o.a;
        f = o.f;
    }
    return *this;
}

