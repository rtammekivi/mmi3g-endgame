/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7B08361cC2Ev=0x083651dc _ZN7C08361cC1EiiPv=0x08361c60 _ZTV7C08361c=0x09493a28 _ZN7B0835ecC2Ev=0x0836537c _ZN7C0835ecC1EiP7D0835ecPv=0x0835ecbc _ZTV7C0835ec=0x09493668 */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char f08361c60[] __asm__("d_09493a88");
extern const char f0835ecbc[] __asm__("d_09493694");

struct B08361c {
    int m_4;
    B08361c();
    virtual void vf();
};

struct C08361c : B08361c {
    int m_8;
    int m_12;
    void *m_16;
    int m_20;
    short m_24;
    int m_28;
    int m_32;
    C08361c(int a, int b, void *c);
};

C08361c::C08361c(int a, int b, void *c)
    : m_8(a), m_12(b), m_16(c), m_20(0), m_24(0), m_28(-2), m_32(0)
{
    if (!m_16)
        hbAssertFailed(68, f08361c60);
}

struct D0835ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(const int &);
};

struct B0835ec {
    B0835ec();
    virtual void vf();
};

struct C0835ec : B0835ec {
    int m_4;
    D0835ec *m_8;
    void *m_12;
    C0835ec(int a, D0835ec *b, void *c);
};

C0835ec::C0835ec(int a, D0835ec *b, void *c)
    : m_4(a), m_8(b), m_12(c)
{
    if (!c)
        hbAssertFailed(66, f0835ecbc);
    m_8->v15(0);
}
