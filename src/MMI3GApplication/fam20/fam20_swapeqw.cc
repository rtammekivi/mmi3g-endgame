/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S08100aecC1ERKS_=0x08100a54 _ZN9S08100aecD1Ev=0x080fe54c _ZN9S08159a18C1ERKS_=0x08159954 _ZN9S08159a18D1Ev=0x08153f00 _ZN9S08170348C1ERKS_=0x0813d89c _ZN9S08170348D1Ev=0x0813b55c _ZN9S0817dc8cC1ERKS_=0x0817dbf4 _ZN9S0817dc8cD1Ev=0x08153bc4 _ZN9S081d3a24C1ERKS_=0x081d3960 _ZN9S081d3a24D1Ev=0x081d388c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08100aec {
    S08100aec(const S08100aec &o);
    ~S08100aec();
    void swap(S08100aec &o) __asm__("FUN_081005dc");
    S08100aec &operator=(const S08100aec &o) __asm__("FUN_08100aec");
    char m_0[380];
};

S08100aec &S08100aec::operator=(const S08100aec &o)
{
    if (this != &o) {
        S08100aec tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08159a18 {
    S08159a18(const S08159a18 &o);
    ~S08159a18();
    void swap(S08159a18 &o) __asm__("FUN_081599ec");
    S08159a18 &operator=(const S08159a18 &o) __asm__("FUN_08159a18");
    char m_0[268];
};

S08159a18 &S08159a18::operator=(const S08159a18 &o)
{
    if (this != &o) {
        S08159a18 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08170348 {
    S08170348(const S08170348 &o);
    ~S08170348();
    void swap(S08170348 &o) __asm__("FUN_0816fbb4");
    S08170348 &operator=(const S08170348 &o) __asm__("FUN_08170348");
    char m_0[548];
};

S08170348 &S08170348::operator=(const S08170348 &o)
{
    if (this != &o) {
        S08170348 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S0817dc8c {
    S0817dc8c(const S0817dc8c &o);
    ~S0817dc8c();
    void swap(S0817dc8c &o) __asm__("FUN_0817d26c");
    S0817dc8c &operator=(const S0817dc8c &o) __asm__("FUN_0817dc8c");
    char m_0[264];
};

S0817dc8c &S0817dc8c::operator=(const S0817dc8c &o)
{
    if (this != &o) {
        S0817dc8c tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S081d3a24 {
    S081d3a24(const S081d3a24 &o);
    ~S081d3a24();
    void swap(S081d3a24 &o) __asm__("FUN_081d39f8");
    S081d3a24 &operator=(const S081d3a24 &o) __asm__("FUN_081d3a24");
    char m_0[1104];
};

S081d3a24 &S081d3a24::operator=(const S081d3a24 &o)
{
    if (this != &o) {
        S081d3a24 tmp(o);
        swap(tmp);
    }
    return *this;
}
