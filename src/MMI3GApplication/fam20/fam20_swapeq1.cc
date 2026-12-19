/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S08123e94C1ERKS_=0x08123e00 _ZN9S08123e94D1Ev=0x08111dd8 _ZN9S08966d4cC1ERKS_=0x08966cb8 _ZN9S08966d4cD1Ev=0x08962d90 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08123e94 {
    S08123e94(const S08123e94 &o);
    ~S08123e94();
    void swap(S08123e94 &o) __asm__("FUN_08123808");
    S08123e94 &operator=(const S08123e94 &o) __asm__("FUN_08123e94");
    char m_0[52];
};

S08123e94 &S08123e94::operator=(const S08123e94 &o)
{
    if (this != &o) {
        S08123e94 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S08966d4c {
    S08966d4c(const S08966d4c &o);
    ~S08966d4c();
    void swap(S08966d4c &o) __asm__("FUN_08963f3c");
    S08966d4c &operator=(const S08966d4c &o) __asm__("FUN_08966d4c");
    char m_0[56];
};

S08966d4c &S08966d4c::operator=(const S08966d4c &o)
{
    if (this != &o) {
        S08966d4c tmp(o);
        swap(tmp);
    }
    return *this;
}
