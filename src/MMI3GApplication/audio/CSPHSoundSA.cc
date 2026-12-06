/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile0[] __asm__("s_099bfa28");

struct A0 {
    int m_0;
    int m_4;
};

struct A1 {
    int m_0;
    short m_4;
};

struct A2 {
    short m_0;
    short m_2;
};

struct A3 {
    int m_0;
    int m_4;
    short m_8;
};

struct A4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
};

struct A5 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

class CSPHSoundSA {
public:
    void f090f9bcc(const A0 &p) __asm__("FUN_090f9bcc");
    void f090f9800(const A1 &p) __asm__("FUN_090f9800");
    void f090f986c(const A1 &p) __asm__("FUN_090f986c");
    void f090f98d8(const A1 &p) __asm__("FUN_090f98d8");
    void f090f9944(const A1 &p) __asm__("FUN_090f9944");
    void f090f99b0(const A1 &p) __asm__("FUN_090f99b0");
    void f090f9a1c(const A1 &p) __asm__("FUN_090f9a1c");
    void f090f9a88(const A1 &p) __asm__("FUN_090f9a88");
    void f090f9af4(const A1 &p) __asm__("FUN_090f9af4");
    void f090f9b60(const A1 &p) __asm__("FUN_090f9b60");
    void f090f9c34(const A1 &p) __asm__("FUN_090f9c34");
    void f090f9ca0(const A2 &p) __asm__("FUN_090f9ca0");
    void f090f9780(const A3 &p) __asm__("FUN_090f9780");
    void f090f9e14(const A4 &p) __asm__("FUN_090f9e14");
    void f090f9d0c(const A5 &p) __asm__("FUN_090f9d0c");
    void op870018c_0(int) __asm__("FUN_0870018c");
    void op8700200_1(short) __asm__("FUN_08700200");
    void op8700344_2(int) __asm__("FUN_08700344");
};

void CSPHSoundSA::f090f9bcc(const A0 &p)
{
    if (!this)
        hbAssertFailed(1317, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_0(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9800(const A1 &p)
{
    if (!this)
        hbAssertFailed(916, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f986c(const A1 &p)
{
    if (!this)
        hbAssertFailed(961, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f98d8(const A1 &p)
{
    if (!this)
        hbAssertFailed(1006, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9944(const A1 &p)
{
    if (!this)
        hbAssertFailed(1051, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f99b0(const A1 &p)
{
    if (!this)
        hbAssertFailed(1096, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9a1c(const A1 &p)
{
    if (!this)
        hbAssertFailed(1141, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9a88(const A1 &p)
{
    if (!this)
        hbAssertFailed(1186, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9af4(const A1 &p)
{
    if (!this)
        hbAssertFailed(1231, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9b60(const A1 &p)
{
    if (!this)
        hbAssertFailed(1276, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9c34(const A1 &p)
{
    if (!this)
        hbAssertFailed(1359, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9ca0(const A2 &p)
{
    if (!this)
        hbAssertFailed(1408, sourceFile0);
    op8700200_1(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_1(p.m_2);
        lockStatus(&saLock);
    }
}

void CSPHSoundSA::f090f9780(const A3 &p)
{
    if (!this)
        hbAssertFailed(867, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_0(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op8700200_1(p.m_8);
            lockStatus(&saLock);
        }
    }
}

void CSPHSoundSA::f090f9e14(const A4 &p)
{
    if (!this)
        hbAssertFailed(1698, sourceFile0);
    op870018c_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700344_2(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op8700344_2(p.m_8);
            if (lockStatus(&saLock) == -1) {
                op8700344_2(p.m_12);
                if (lockStatus(&saLock) == -1) {
                    op8700344_2(p.m_16);
                    if (lockStatus(&saLock) == -1) {
                        op8700344_2(p.m_20);
                        if (lockStatus(&saLock) == -1) {
                            op8700344_2(p.m_24);
                            lockStatus(&saLock);
                        }
                    }
                }
            }
        }
    }
}

void CSPHSoundSA::f090f9d0c(const A5 &p)
{
    if (!this)
        hbAssertFailed(1540, sourceFile0);
    op8700344_2(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700344_2(p.m_4);
        if (lockStatus(&saLock) == -1) {
            op8700344_2(p.m_8);
            if (lockStatus(&saLock) == -1) {
                op8700344_2(p.m_12);
                if (lockStatus(&saLock) == -1) {
                    op8700344_2(p.m_16);
                    if (lockStatus(&saLock) == -1) {
                        op8700344_2(p.m_20);
                        if (lockStatus(&saLock) == -1) {
                            op8700344_2(p.m_24);
                            if (lockStatus(&saLock) == -1) {
                                op8700344_2(p.m_28);
                                if (lockStatus(&saLock) == -1) {
                                    op8700344_2(p.m_32);
                                    if (lockStatus(&saLock) == -1) {
                                        op8700344_2(p.m_36);
                                        if (lockStatus(&saLock) == -1) {
                                            op8700344_2(p.m_40);
                                            if (lockStatus(&saLock) == -1) {
                                                op8700344_2(p.m_44);
                                                lockStatus(&saLock);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
