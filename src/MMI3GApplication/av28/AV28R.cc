/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090dd5a4 __asm__("d_09cf5e04");
extern const char file090dd5a4[] __asm__("d_099b22c8");

struct A090dd5a4 {
    unsigned m_0;
    unsigned m_4;
    unsigned char m_8;
    char m_pad9;
    unsigned short m_10;
    unsigned short m_12;
    unsigned short m_14;
};

struct C090dd5a4 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op08700200_1(int) __asm__("FUN_08700200");
    void op0870018c_2(int) __asm__("FUN_0870018c");
    void f(const A090dd5a4 &p) __asm__("FUN_090dd5a4");
};

void C090dd5a4::f(const A090dd5a4 &p)
{
    if (!this)
        hbAssertFailed(4074, file090dd5a4);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090dd5a4) == -1) {
        op087000d4_0(p.m_4);
        if (lockStatus(&lock090dd5a4) == -1) {
            op08700200_1(p.m_8);
            if (lockStatus(&lock090dd5a4) == -1) {
                op0870018c_2(p.m_10);
                if (lockStatus(&lock090dd5a4) == -1) {
                    op0870018c_2(p.m_12);
                    if (lockStatus(&lock090dd5a4) == -1) {
                        op0870018c_2(p.m_14);
                        lockStatus(&lock090dd5a4);
                    }
                }
            }
        }
    }
}
