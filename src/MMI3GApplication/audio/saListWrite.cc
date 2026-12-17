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

extern const char file090dfe88[] __asm__("d_099b22c8");
struct E090dfe88;
struct L090dfe88 {
    int m_count;
    const E090dfe88 &at(int i) const __asm__("FUN_0856a218");
    char m_pad[28];
};
struct A090dfe88 {
    unsigned short m_0;
    int m_4;
    L090dfe88 m_8;
    L090dfe88 m_40;
    L090dfe88 m_72;
};
struct C090dfe88 {
    void opU(int) __asm__("FUN_0870018c");
    void opI(int) __asm__("FUN_08700344");
    void opE(const E090dfe88 &) __asm__("FUN_090dcfb0");
    void f(const A090dfe88 &p) __asm__("FUN_090dfe88");
};

void C090dfe88::f(const A090dfe88 &p)
{
    if (!this)
        hbAssertFailed(3053, file090dfe88);
    opU(p.m_0);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_4);
    if (lockStatus(&lock) != -1)
        return;
    int n = p.m_8.m_count;
    opU(n);
    if (lockStatus(&lock) != -1)
        return;
    for (int i = 0; i < n; i++) {
        opE(p.m_8.at(i));
        if (lockStatus(&lock) != -1)
            return;
    }
    int n2 = p.m_40.m_count;
    opU(n2);
    if (lockStatus(&lock) != -1)
        return;
    for (int i = 0; i < n2; i++) {
        opE(p.m_40.at(i));
        if (lockStatus(&lock) != -1)
            return;
    }
    const L090dfe88 &l3 = p.m_72;
    int n3 = l3.m_count;
    opU(n3);
    if (lockStatus(&lock) != -1)
        return;
    for (int i = 0; i < n3; i++) {
        opE(l3.at(i));
        if (lockStatus(&lock) != -1)
            return;
    }
}

extern const char file090dfafc[] __asm__("d_099b22c8");
struct E090dfafc;
struct L090dfafc {
    int m_count;
    const E090dfafc &at(int i) const __asm__("FUN_08563da4");
};
struct A090dfafc {
    unsigned m_0, m_4, m_8, m_12;
    int m_16, m_20, m_24, m_28, m_32, m_36, m_40;
    L090dfafc m_44;
};
struct C090dfafc {
    void opW(unsigned long long) __asm__("FUN_087000d4");
    void opU(int) __asm__("FUN_0870018c");
    void opI(int) __asm__("FUN_08700344");
    void opE(const E090dfafc &) __asm__("FUN_090dc9a0");
    void f(const A090dfafc &p) __asm__("FUN_090dfafc");
};

void C090dfafc::f(const A090dfafc &p)
{
    if (!this)
        hbAssertFailed(2068, file090dfafc);
    opW(p.m_0);
    if (lockStatus(&lock) != -1)
        return;
    opW(p.m_4);
    if (lockStatus(&lock) != -1)
        return;
    opW(p.m_8);
    if (lockStatus(&lock) != -1)
        return;
    opW(p.m_12);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_16);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_20);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_24);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_28);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_32);
    if (lockStatus(&lock) != -1)
        return;
    opI(p.m_36);
    if (lockStatus(&lock) != -1)
        return;
    int n = p.m_44.m_count;
    opU(n);
    if (lockStatus(&lock) != -1)
        return;
    for (int i = 0; i < n; i++) {
        opE(p.m_44.at(i));
        if (lockStatus(&lock) != -1)
            return;
    }
    opU(p.m_40);
    if (lockStatus(&lock) != -1)
        return;
}
