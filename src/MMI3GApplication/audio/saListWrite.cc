/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock __asm__("d_09cf5e04");

extern const char file0911b388[] __asm__("d_099cdd18");
struct S0911b388 {
    int m_0;
};
struct L0911b388 {
    unsigned short &operator[](int i) const __asm__("FUN_080860a8");
    int m_count;
};
struct A0911b388 {
    unsigned m_0;
    S0911b388 m_4;
    int m_8;
    int m_12;
    L0911b388 m_16;
};
struct C0911b388 {
    void op(int) __asm__("FUN_0870018c");
    void opB(int) __asm__("FUN_08700200");
    void opL(unsigned long long) __asm__("FUN_087000d4");
    void opS(const S0911b388 &) __asm__("FUN_0911a7e8");
    void f(const A0911b388 &p) __asm__("FUN_0911b388");
};

void C0911b388::f(const A0911b388 &p)
{
    if (!this)
        hbAssertFailed(1517, file0911b388);
    opL(p.m_0);
    if (lockStatus(&lock) == -1) {
        opS(p.m_4);
        if (lockStatus(&lock) == -1) {
            op(p.m_8);
            if (lockStatus(&lock) == -1) {
                op(p.m_12);
                if (lockStatus(&lock) == -1) {
                    int n = p.m_16.m_count;
                    op(n);
                    if (lockStatus(&lock) == -1) {
                        for (int i = 0; i < n; i++) {
                            const short &v = p.m_16[i];
                            opB(v);
                            if (lockStatus(&lock) != -1)
                                return;
                        }
                    }
                }
            }
        }
    }
}
