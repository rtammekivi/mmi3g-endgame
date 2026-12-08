/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile0[] __asm__("s_099cb4cc");

struct A0 {
    unsigned char m_0;
    char m_pad1[3];
    int m_4;
};

struct A1 {
    int m_0;
    unsigned short m_4;
};

struct A2 {
    unsigned char m_0;
    unsigned char m_1;
};

struct A3 {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    char m_pad3[1];
    int m_4;
};

class CSPHTIMTunerSA {
public:
    void f091130e0(const A0 &p) __asm__("FUN_091130e0");
    void f09113004(const A1 &p) __asm__("FUN_09113004");
    void f09113070(const A2 &p) __asm__("FUN_09113070");
    void f09112f68(const A3 &p) __asm__("FUN_09112f68");
    void op8700200_0(unsigned char) __asm__("FUN_08700200");
    void op8700344_1(int) __asm__("FUN_08700344");
    void op870018c_2(int) __asm__("FUN_0870018c");
    void op870018c_3(unsigned short) __asm__("FUN_0870018c");
};

void CSPHTIMTunerSA::f091130e0(const A0 &p)
{
    if (!this)
        hbAssertFailed(750, sourceFile0);
    op8700200_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700344_1(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHTIMTunerSA::f09113004(const A1 &p)
{
    if (!this)
        hbAssertFailed(649, sourceFile0);
    op870018c_2(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_3(p.m_4);
        lockStatus(&saLock);
    }
}

void CSPHTIMTunerSA::f09113070(const A2 &p)
{
    if (!this)
        hbAssertFailed(698, sourceFile0);
    op8700200_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_0(p.m_1);
        lockStatus(&saLock);
    }
}

void CSPHTIMTunerSA::f09112f68(const A3 &p)
{
    if (!this)
        hbAssertFailed(587, sourceFile0);
    op8700200_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_0(p.m_1);
        if (lockStatus(&saLock) == -1) {
            op8700200_0(p.m_2);
            if (lockStatus(&saLock) == -1) {
                op8700344_1(p.m_4);
                lockStatus(&saLock);
            }
        }
    }
}
