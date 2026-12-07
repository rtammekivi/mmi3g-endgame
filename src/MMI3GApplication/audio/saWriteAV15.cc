/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

struct P2 {
    int a, b;
};

extern char lock090a6d2c __asm__("d_09cf5e04");
extern const char file090a6d2c[] __asm__("d_0999af04");
struct A090a6d2c {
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
    int m_48;
    int m_52;
};
struct C090a6d2c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void f(const A090a6d2c &p) __asm__("FUN_090a6d2c");
};

void C090a6d2c::f(const A090a6d2c &p)
{
    if (!this)
        hbAssertFailed(1761, file090a6d2c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a6d2c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a6d2c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a6d2c) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a6d2c) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a6d2c) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090a6d2c) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090a6d2c) == -1) {
                                op0870018c_0(p.m_28);
                                if (lockStatus(&lock090a6d2c) == -1) {
                                    op0870018c_0(p.m_32);
                                    if (lockStatus(&lock090a6d2c) == -1) {
                                        op0870018c_0(p.m_36);
                                        if (lockStatus(&lock090a6d2c) == -1) {
                                            op0870018c_0(p.m_40);
                                            if (lockStatus(&lock090a6d2c) == -1) {
                                                op0870018c_0(p.m_44);
                                                if (lockStatus(&lock090a6d2c) == -1) {
                                                    op0870018c_0(p.m_48);
                                                    if (lockStatus(&lock090a6d2c) == -1) {
                                                        op0870018c_0(p.m_52);
                                                        lockStatus(&lock090a6d2c);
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
    }
}

extern char lock090ce650 __asm__("d_09cf5e04");
extern const char file090ce650[] __asm__("d_099adcf4");
struct A090ce650 {
    P2 m_0;
    int m_8;
};
struct C090ce650 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090ce650 &p) __asm__("FUN_090ce650");
};

void C090ce650::f(const A090ce650 &p)
{
    if (!this)
        hbAssertFailed(1280, file090ce650);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090ce650) == -1) {
        op0870018c_1(p.m_8);
        lockStatus(&lock090ce650);
    }
}

extern char lock090ce6bc __asm__("d_09cf5e04");
extern const char file090ce6bc[] __asm__("d_099adcf4");
struct A090ce6bc {
    P2 m_0;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090ce6bc {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090ce6bc &p) __asm__("FUN_090ce6bc");
};

void C090ce6bc::f(const A090ce6bc &p)
{
    if (!this)
        hbAssertFailed(1348, file090ce6bc);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090ce6bc) == -1) {
        op0870018c_1(p.m_8);
        if (lockStatus(&lock090ce6bc) == -1) {
            op0870018c_1(p.m_12);
            if (lockStatus(&lock090ce6bc) == -1) {
                op0870018c_1(p.m_16);
                if (lockStatus(&lock090ce6bc) == -1) {
                    op0870018c_1(p.m_20);
                    lockStatus(&lock090ce6bc);
                }
            }
        }
    }
}

extern char lock090d3154 __asm__("d_09cf5e04");
extern const char file090d3154[] __asm__("d_099afe88");
struct A090d3154 {
    P2 m_0;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C090d3154 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090d3154 &p) __asm__("FUN_090d3154");
};

void C090d3154::f(const A090d3154 &p)
{
    if (!this)
        hbAssertFailed(635, file090d3154);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090d3154) == -1) {
        op0870018c_1(p.m_8);
        if (lockStatus(&lock090d3154) == -1) {
            op0870018c_1(p.m_12);
            if (lockStatus(&lock090d3154) == -1) {
                op0870018c_1(p.m_16);
                if (lockStatus(&lock090d3154) == -1) {
                    op0870018c_1(p.m_20);
                    lockStatus(&lock090d3154);
                }
            }
        }
    }
}

extern char lock090d3604 __asm__("d_09cf5e04");
extern const char file090d3604[] __asm__("d_099afe88");
struct A090d3604 {
    P2 m_0;
    P2 m_8;
};
struct C090d3604 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void f(const A090d3604 &p) __asm__("FUN_090d3604");
};

void C090d3604::f(const A090d3604 &p)
{
    if (!this)
        hbAssertFailed(1046, file090d3604);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090d3604) == -1) {
        op087000d4_0(p.m_8);
        lockStatus(&lock090d3604);
    }
}

extern char lock090d3670 __asm__("d_09cf5e04");
extern const char file090d3670[] __asm__("d_099afe88");
struct A090d3670 {
    char m_pad0[28];
    int m_28;
};
struct C090d3670 {
    void op090d3410_0(const A090d3670 &) __asm__("FUN_090d3410");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090d3670 &p) __asm__("FUN_090d3670");
};

void C090d3670::f(const A090d3670 &p)
{
    if (!this)
        hbAssertFailed(1094, file090d3670);
    op090d3410_0(p);
    if (lockStatus(&lock090d3670) == -1) {
        op0870018c_1(p.m_28);
        lockStatus(&lock090d3670);
    }
}

extern char lock090d36d8 __asm__("d_09cf5e04");
extern const char file090d36d8[] __asm__("d_099afe88");
struct A090d36d8 {
    char m_pad0[28];
    int m_28;
};
struct C090d36d8 {
    void op090d3410_0(const A090d36d8 &) __asm__("FUN_090d3410");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090d36d8 &p) __asm__("FUN_090d36d8");
};

void C090d36d8::f(const A090d36d8 &p)
{
    if (!this)
        hbAssertFailed(1136, file090d36d8);
    op090d3410_0(p);
    if (lockStatus(&lock090d36d8) == -1) {
        op0870018c_1(p.m_28);
        lockStatus(&lock090d36d8);
    }
}

extern char lock090f5c6c __asm__("d_09cf5e04");
extern const char file090f5c6c[] __asm__("d_099be644");
struct A090f5c6c {
    unsigned char m_0;
    char m_pad1[3];
    int m_4;
    int m_8;
};
struct C090f5c6c {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A090f5c6c &p) __asm__("FUN_090f5c6c");
};

void C090f5c6c::f(const A090f5c6c &p)
{
    if (!this)
        hbAssertFailed(1012, file090f5c6c);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090f5c6c) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock090f5c6c) == -1) {
            op0870018c_1(p.m_8);
            lockStatus(&lock090f5c6c);
        }
    }
}

extern char lock0910ebb8 __asm__("d_09cf5e04");
extern const char file0910ebb8[] __asm__("d_099c8f24");
struct A0910ebb8 {
    unsigned char m_0;
    char m_pad1[3];
    int m_4;
};
struct C0910ebb8 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void f(const A0910ebb8 &p) __asm__("FUN_0910ebb8");
};

void C0910ebb8::f(const A0910ebb8 &p)
{
    if (!this)
        hbAssertFailed(1555, file0910ebb8);
    op08700200_0(p.m_0);
    if (lockStatus(&lock0910ebb8) == -1) {
        op0870018c_1(p.m_4);
        lockStatus(&lock0910ebb8);
    }
}

