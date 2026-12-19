/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S092a5214aSERKS_=0x092a5214 _ZN9U092a5214aSERKS_=0x080bbd40 __movstrSI12_i4=0x0804d180 _ZN9S0934e3acaSERKS_=0x0934e3ac _ZN9U0934e3acaSERKS_=0x080bbd40 __movstrSI12_i4=0x0804d180 _ZN9S093684e8aSERKS_=0x093684e8 _ZN9U093684e8aSERKS_=0x093684a8 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T092a5214 { int m[3]; };
struct U092a5214 { int x; U092a5214 &operator=(const U092a5214 &); };
struct S092a5214 {
    T092a5214 t;
    U092a5214 u;
    S092a5214 &operator=(const S092a5214 &o);
};
S092a5214 &S092a5214::operator=(const S092a5214 &o)
{
    if (this != &o) {
        t = o.t;
        u = o.u;
    }
    return *this;
}

struct T0934e3ac { int m[3]; };
struct U0934e3ac { int x; U0934e3ac &operator=(const U0934e3ac &); };
struct S0934e3ac {
    T0934e3ac t;
    U0934e3ac u;
    S0934e3ac &operator=(const S0934e3ac &o);
};
S0934e3ac &S0934e3ac::operator=(const S0934e3ac &o)
{
    if (this != &o) {
        t = o.t;
        u = o.u;
    }
    return *this;
}

struct T093684e8 { int m[3]; };
struct U093684e8 { int x; U093684e8 &operator=(const U093684e8 &); };
struct S093684e8 {
    T093684e8 t;
    U093684e8 u;
    S093684e8 &operator=(const S093684e8 &o);
};
S093684e8 &S093684e8::operator=(const S093684e8 &o)
{
    if (this != &o) {
        t = o.t;
        u = o.u;
    }
    return *this;
}
