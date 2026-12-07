/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090dfdd0 __asm__("d_09cf5e04");
extern const char file090dfdd0[] __asm__("d_099b22c8");

struct E090dfdd0 {
    int m_0;
};

struct A090dfdd0 {
    int m_count;
    char m_pad[68];
    int m_72;
    int m_76;
    E090dfdd0 &at(int) __asm__("FUN_085cd22c");
};

struct C090dfdd0 {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op08700344_2(int) __asm__("FUN_08700344");
    void opE(const E090dfdd0 &) __asm__("FUN_090dd2a4");
    void f(A090dfdd0 &p) __asm__("FUN_090dfdd0");
};

void C090dfdd0::f(A090dfdd0 &p)
{
    if (!this)
        hbAssertFailed(3423, file090dfdd0);
    int n = p.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock090dfdd0) != -1)
        return;
    for (int i = 0; i < n; i++) {
        opE(p.at(i));
        if (lockStatus(&lock090dfdd0) != -1)
            return;
    }
    op08700344_2(p.m_72);
    if (lockStatus(&lock090dfdd0) == -1) {
        op08700344_2(p.m_76);
        lockStatus(&lock090dfdd0);
    }
}

struct E090e0074 {
    int m_0;
};

struct L090e0074 {
    int m_count;
    E090e0074 &at(int) __asm__("FUN_08563400");
};

struct A090e0074 {
    unsigned m_0;
    unsigned m_4;
    L090e0074 m_8;
};

struct C090e0074 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opE(const E090e0074 &) __asm__("FUN_090dfe88");
    void f(A090e0074 &p) __asm__("FUN_090e0074");
};

void C090e0074::f(A090e0074 &p)
{
    if (!this)
        hbAssertFailed(3896, file090dfdd0);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090dfdd0) == -1) {
        op087000d4_0(p.m_4);
        if (lockStatus(&lock090dfdd0) == -1) {
            int n = p.m_8.m_count;
            op0870018c_1(n);
            if (lockStatus(&lock090dfdd0) == -1) {
                for (int i = 0; i < n; i++) {
                    opE(p.m_8.at(i));
                    if (lockStatus(&lock090dfdd0) != -1)
                        break;
                }
            }
        }
    }
}
