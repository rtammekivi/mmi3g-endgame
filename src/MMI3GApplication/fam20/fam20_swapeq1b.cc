/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S0833f130C1ERKS_=0x0833ee00 _ZN9S0833f130D1Ev=0x0833ed7c _ZN9S0856ac90C1ERKS_=0x0856abfc _ZN9S0856ac90D1Ev=0x08569d80 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S0833f130 {
    S0833f130(const S0833f130 &o);
    ~S0833f130();
    void swap(S0833f130 &o) __asm__("FUN_0833f104");
    S0833f130 &operator=(const S0833f130 &o) __asm__("FUN_0833f130");
    char m_0[128];
};

S0833f130 &S0833f130::operator=(const S0833f130 &o)
{
    if (this != &o) {
        S0833f130 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S0856ac90 {
    S0856ac90(const S0856ac90 &o);
    ~S0856ac90();
    void swap(S0856ac90 &o) __asm__("FUN_0856a2e4");
    S0856ac90 &operator=(const S0856ac90 &o) __asm__("FUN_0856ac90");
    char m_0[128];
};

S0856ac90 &S0856ac90::operator=(const S0856ac90 &o)
{
    if (this != &o) {
        S0856ac90 tmp(o);
        swap(tmp);
    }
    return *this;
}
