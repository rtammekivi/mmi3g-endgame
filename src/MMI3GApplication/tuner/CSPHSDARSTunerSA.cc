/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile0[] __asm__("s_099bd760");

struct A0 {
    int m_0;
    int m_4;
    int m_8;
};

struct A1 {
    int m_0;
    int m_4;
    int m_8;
    unsigned char m_12;
    char m_pad13[3];
    int m_16;
};

struct A2 {
    int m_0;
    int m_4;
    int m_8;
    unsigned char m_12;
    char m_pad13[3];
    int m_16;
    int m_20;
    int m_24;
};

struct A3 {
    int m_0;
    int m_4;
    int m_8;
    unsigned char m_12;
    char m_pad13[3];
    int m_16;
    int m_20;
    int m_24;
    int m_28;
};

class CSPHSDARSTunerSA {
public:
    void f090f32c8(const A0 &p) __asm__("FUN_090f32c8");
    void f090f308c(const A1 &p) __asm__("FUN_090f308c");
    void f090f3130(const A2 &p) __asm__("FUN_090f3130");
    void f090f31f4(const A3 &p) __asm__("FUN_090f31f4");
    void op870018c_0(int) __asm__("FUN_0870018c");
    void op8700200_1(unsigned char) __asm__("FUN_08700200");
};

void CSPHSDARSTunerSA::f090f32c8(const A0 &p)
{
    if (!this)
        hbAssertFailed(1003, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_0(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op870018c_0(p.m_8);
            lockStatus(&saLock);
        }
    }
}

void CSPHSDARSTunerSA::f090f308c(const A1 &p)
{
    if (!this)
        hbAssertFailed(768, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_0(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op870018c_0(p.m_8);
            if (lockStatus(&saLock) == -1) {
                op8700200_1(p.m_12);
                if (lockStatus(&saLock) == -1) {
                    op870018c_0(p.m_16);
                    lockStatus(&saLock);
                }
            }
        }
    }
}

void CSPHSDARSTunerSA::f090f3130(const A2 &p)
{
    if (!this)
        hbAssertFailed(845, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_0(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op870018c_0(p.m_8);
            if (lockStatus(&saLock) == -1) {
                op8700200_1(p.m_12);
                if (lockStatus(&saLock) == -1) {
                    op870018c_0(p.m_16);
                    if (lockStatus(&saLock) == -1) {
                        op870018c_0(p.m_20);
                        if (lockStatus(&saLock) == -1) {
                            op870018c_0(p.m_24);
                            lockStatus(&saLock);
                        }
                    }
                }
            }
        }
    }
}

void CSPHSDARSTunerSA::f090f31f4(const A3 &p)
{
    if (!this)
        hbAssertFailed(934, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_0(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op870018c_0(p.m_8);
            if (lockStatus(&saLock) == -1) {
                op8700200_1(p.m_12);
                if (lockStatus(&saLock) == -1) {
                    op870018c_0(p.m_16);
                    if (lockStatus(&saLock) == -1) {
                        op870018c_0(p.m_20);
                        if (lockStatus(&saLock) == -1) {
                            op870018c_0(p.m_24);
                            if (lockStatus(&saLock) == -1) {
                                op870018c_0(p.m_28);
                                lockStatus(&saLock);
                            }
                        }
                    }
                }
            }
        }
    }
}
