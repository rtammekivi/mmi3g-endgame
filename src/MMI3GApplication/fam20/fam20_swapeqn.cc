/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fomit-frame-pointer */
/* asmtree-syms: _ZN9S08c87ef0C1ERKS_=0x08c87e9c _ZN9S08c87ef0D1Ev=0x080af978 _ZN9S08c8800cC1ERKS_=0x08c87f98 _ZN9S08c8800cD1Ev=0x08c87d0c _ZN9S08c8810cC1ERKS_=0x08c880b4 _ZN9S08c8810cD1Ev=0x08c87cec _ZN9S08c88bb0C1ERKS_=0x08c88b20 _ZN9S08c88bb0D1Ev=0x08c88144 _ZN9S08c89d84C1ERKS_=0x08c89c74 _ZN9S08c89d84D1Ev=0x08c89970 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08c87ef0 {
    S08c87ef0(const S08c87ef0 &o);
    ~S08c87ef0();
    void swap(S08c87ef0 &o) __asm__("FUN_08c87dc0");
    S08c87ef0 &operator=(const S08c87ef0 &o) __asm__("FUN_08c87ef0");
    char m_0[20];
};

S08c87ef0 &S08c87ef0::operator=(const S08c87ef0 &o)
{
    if (this != &o) {
        S08c87ef0 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08c8800c {
    S08c8800c(const S08c8800c &o);
    ~S08c8800c();
    void swap(S08c8800c &o) __asm__("FUN_08c87e08");
    S08c8800c &operator=(const S08c8800c &o) __asm__("FUN_08c8800c");
    char m_0[48];
};

S08c8800c &S08c8800c::operator=(const S08c8800c &o)
{
    if (this != &o) {
        S08c8800c tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08c8810c {
    S08c8810c(const S08c8810c &o);
    ~S08c8810c();
    void swap(S08c8810c &o) __asm__("FUN_08c87de4");
    S08c8810c &operator=(const S08c8810c &o) __asm__("FUN_08c8810c");
    char m_0[32];
};

S08c8810c &S08c8810c::operator=(const S08c8810c &o)
{
    if (this != &o) {
        S08c8810c tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08c88bb0 {
    S08c88bb0(const S08c88bb0 &o);
    ~S08c88bb0();
    void swap(S08c88bb0 &o) __asm__("FUN_08c87d9c");
    S08c88bb0 &operator=(const S08c88bb0 &o) __asm__("FUN_08c88bb0");
    char m_0[28];
};

S08c88bb0 &S08c88bb0::operator=(const S08c88bb0 &o)
{
    if (this != &o) {
        S08c88bb0 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08c89d84 {
    S08c89d84(const S08c89d84 &o);
    ~S08c89d84();
    void swap(S08c89d84 &o) __asm__("FUN_08c89d60");
    S08c89d84 &operator=(const S08c89d84 &o) __asm__("FUN_08c89d84");
    char m_0[20];
};

S08c89d84 &S08c89d84::operator=(const S08c89d84 &o)
{
    if (this != &o) {
        S08c89d84 tmp(o);
        swap(tmp);
    }
    return *this;
}
