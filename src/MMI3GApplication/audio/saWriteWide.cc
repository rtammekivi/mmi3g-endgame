/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock __asm__("d_09cf5e04");

extern const char file090bea68[] __asm__("d_099a72dc");
struct A090bea68 {
    unsigned m_0;
    unsigned short m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned m_24;
    int m_28;
    int m_32;
    int m_36;
};
struct C090bea68 {
    void op(int) __asm__("FUN_0870018c");
    void opL(unsigned long long) __asm__("FUN_087000d4");
    void f(const A090bea68 &p) __asm__("FUN_090bea68");
};

void C090bea68::f(const A090bea68 &p)
{
    if (!this)
        hbAssertFailed(1397, file090bea68);
    opL(p.m_0);
    if (lockStatus(&lock) == -1) {
        op(p.m_4);
        if (lockStatus(&lock) == -1) {
            op(p.m_8);
            if (lockStatus(&lock) == -1) {
                op(p.m_12);
                if (lockStatus(&lock) == -1) {
                    op(p.m_16);
                    if (lockStatus(&lock) == -1) {
                        op(p.m_20);
                        if (lockStatus(&lock) == -1) {
                            opL(p.m_24);
                            if (lockStatus(&lock) == -1) {
                                op(p.m_28);
                                if (lockStatus(&lock) == -1) {
                                    op(p.m_32);
                                    if (lockStatus(&lock) == -1) {
                                        op(p.m_36);
                                        lockStatus(&lock);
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

extern const char file09091178[] __asm__("d_09991830");
struct A09091178 {
    int m_0;
    unsigned m_4;
    unsigned m_8;
    unsigned m_12;
    unsigned m_16;
};
struct C09091178 {
    void op(int) __asm__("FUN_0870018c");
    void opL(unsigned long long) __asm__("FUN_087000d4");
    void f(const A09091178 &p) __asm__("FUN_09091178");
};

void C09091178::f(const A09091178 &p)
{
    if (!this)
        hbAssertFailed(817, file09091178);
    op(p.m_0);
    if (lockStatus(&lock) == -1) {
        opL(p.m_4);
        if (lockStatus(&lock) == -1) {
            opL(p.m_8);
            if (lockStatus(&lock) == -1) {
                opL(p.m_12);
                if (lockStatus(&lock) == -1) {
                    opL(p.m_16);
                    lockStatus(&lock);
                }
            }
        }
    }
}
