/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090ae5d0 __asm__("d_09cf5e04");
extern const char file090ae5d0[] __asm__("d_0999f574");
extern const char file090dffc0[] __asm__("d_099b22c8");

struct A090ae5d0 {
    int m_0;
    unsigned m_4;
    int m_8;
    unsigned m_12;
    int m_16;
};

struct C090ae5d0 {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void f(const A090ae5d0 &p) __asm__("FUN_090ae5d0");
};

void C090ae5d0::f(const A090ae5d0 &p)
{
    if (!this)
        hbAssertFailed(732, file090ae5d0);
    op0870018c_1(p.m_0);
    if (lockStatus(&lock090ae5d0) == -1) {
        op087000d4_0(p.m_4);
        if (lockStatus(&lock090ae5d0) == -1) {
            op0870018c_1(p.m_8);
            if (lockStatus(&lock090ae5d0) == -1) {
                op087000d4_0(p.m_12);
                if (lockStatus(&lock090ae5d0) == -1) {
                    op0870018c_1(p.m_16);
                    lockStatus(&lock090ae5d0);
                }
            }
        }
    }
}

struct L090dffc0 {
    int m_count;
    char &at(int) __asm__("FUN_08085ec0");
};

struct A090dffc0 {
    char m_pad[104];
    L090dffc0 m_104;
};

struct C090dffc0 {
    void op090dfe88(const A090dffc0 &) __asm__("FUN_090dfe88");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op08700200_0(short) __asm__("FUN_08700200");
    void f(A090dffc0 &p) __asm__("FUN_090dffc0");
};

void C090dffc0::f(A090dffc0 &p)
{
    if (!this)
        hbAssertFailed(3980, file090dffc0);
    op090dfe88(p);
    if (lockStatus(&lock090ae5d0) == -1) {
        L090dffc0 &l = p.m_104;
        int n = l.m_count;
        op0870018c_1(n);
        if (lockStatus(&lock090ae5d0) == -1) {
            for (int i = 0; i < n; i++) {
                const short &r = (unsigned char)l.at(i);
                op08700200_0(r);
                if (lockStatus(&lock090ae5d0) != -1)
                    break;
            }
        }
    }
}
