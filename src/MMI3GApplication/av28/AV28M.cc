/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090d3574 __asm__("d_09cf5e04");
extern const char file090d3574[] __asm__("d_099afe88");

struct A090d3574 {
    unsigned long long m_0;
    unsigned long long m_8;
    unsigned m_16;
    unsigned m_20;
};

struct B090d3740 {
    unsigned long long m_0;
    unsigned m_8;
    unsigned m_12;
};

struct C090d3574 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(unsigned) __asm__("FUN_0870018c");
    void f(const A090d3574 &p) __asm__("FUN_090d3574");
    void g(const B090d3740 &p) __asm__("FUN_090d3740");
};

void C090d3574::f(const A090d3574 &p)
{
    if (!this)
        hbAssertFailed(980, file090d3574);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090d3574) == -1) {
        op087000d4_0(p.m_8);
        if (lockStatus(&lock090d3574) == -1) {
            op087000d4_0(p.m_16);
            if (lockStatus(&lock090d3574) == -1) {
                op087000d4_0(p.m_20);
                lockStatus(&lock090d3574);
            }
        }
    }
}

void C090d3574::g(const B090d3740 &p)
{
    if (!this)
        hbAssertFailed(1186, file090d3574);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090d3574) == -1) {
        op087000d4_0(p.m_8);
        if (lockStatus(&lock090d3574) == -1) {
            op0870018c_1(p.m_12);
            lockStatus(&lock090d3574);
        }
    }
}
