/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S080e93e4C1ERKS_=0x080e8e88 _ZN9S080e93e4D1Ev=0x080e3054 _ZN9S080ec240C1ERKS_=0x080ec1a8 _ZN9S080ec240D1Ev=0x080dd230 _ZN9S0810e09cC1ERKS_=0x0810e004 _ZN9S0810e09cD1Ev=0x080d53f4 _ZN9S081668fcC1ERKS_=0x08166864 _ZN9S081668fcD1Ev=0x08112394 _ZN9S0816ffc8C1ERKS_=0x0816ff30 _ZN9S0816ffc8D1Ev=0x08131060 _ZN9S085be330C1ERKS_=0x085bdb20 _ZN9S085be330D1Ev=0x085bd6f0 _ZN9S0870daa8C1ERKS_=0x0870da14 _ZN9S0870daa8D1Ev=0x08574650 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S080e93e4 {
    S080e93e4(const S080e93e4 &o);
    ~S080e93e4();
    void swap(S080e93e4 &o) __asm__("FUN_080e93b8");
    S080e93e4 &operator=(const S080e93e4 &o) __asm__("FUN_080e93e4");
    char m_0[140];
};

S080e93e4 &S080e93e4::operator=(const S080e93e4 &o)
{
    if (this != &o) {
        S080e93e4 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S080ec240 {
    S080ec240(const S080ec240 &o);
    ~S080ec240();
    void swap(S080ec240 &o) __asm__("FUN_080ebeb8");
    S080ec240 &operator=(const S080ec240 &o) __asm__("FUN_080ec240");
    char m_0[196];
};

S080ec240 &S080ec240::operator=(const S080ec240 &o)
{
    if (this != &o) {
        S080ec240 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S0810e09c {
    S0810e09c(const S0810e09c &o);
    ~S0810e09c();
    void swap(S0810e09c &o) __asm__("FUN_0810d978");
    S0810e09c &operator=(const S0810e09c &o) __asm__("FUN_0810e09c");
    char m_0[164];
};

S0810e09c &S0810e09c::operator=(const S0810e09c &o)
{
    if (this != &o) {
        S0810e09c tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S081668fc {
    S081668fc(const S081668fc &o);
    ~S081668fc();
    void swap(S081668fc &o) __asm__("FUN_0816681c");
    S081668fc &operator=(const S081668fc &o) __asm__("FUN_081668fc");
    char m_0[180];
};

S081668fc &S081668fc::operator=(const S081668fc &o)
{
    if (this != &o) {
        S081668fc tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S0816ffc8 {
    S0816ffc8(const S0816ffc8 &o);
    ~S0816ffc8();
    void swap(S0816ffc8 &o) __asm__("FUN_0816fbe0");
    S0816ffc8 &operator=(const S0816ffc8 &o) __asm__("FUN_0816ffc8");
    char m_0[152];
};

S0816ffc8 &S0816ffc8::operator=(const S0816ffc8 &o)
{
    if (this != &o) {
        S0816ffc8 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S085be330 {
    S085be330(const S085be330 &o);
    ~S085be330();
    void swap(S085be330 &o) __asm__("FUN_085be304");
    S085be330 &operator=(const S085be330 &o) __asm__("FUN_085be330");
    char m_0[152];
};

S085be330 &S085be330::operator=(const S085be330 &o)
{
    if (this != &o) {
        S085be330 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S0870daa8 {
    S0870daa8(const S0870daa8 &o);
    ~S0870daa8();
    void swap(S0870daa8 &o) __asm__("FUN_0870c0e4");
    S0870daa8 &operator=(const S0870daa8 &o) __asm__("FUN_0870daa8");
    char m_0[136];
};

S0870daa8 &S0870daa8::operator=(const S0870daa8 &o)
{
    if (this != &o) {
        S0870daa8 tmp(o);
        swap(tmp);
    }
    return *this;
}
