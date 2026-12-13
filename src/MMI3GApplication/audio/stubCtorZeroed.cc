/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9B0906a2c4C2EPKci=0x0806f134 _ZN9C0906a2c4C1Ev=0x0906a2c4 _ZTV9C0906a2c4=0x0998bb8c _ZTV9V0906a2c4=0x09a31388 _ZN9C091b5478C1Ev=0x091b5478 _ZTV9C091b5478=0x099d9e70 _ZN9C091bd2f8C1Ev=0x091bd2f8 _ZTV9C091bd2f8=0x099da70c */

struct B0906a2c4 {
    B0906a2c4(const char *name, int n);
    virtual void v0();
    char m_4[108];
};

struct V0906a2c4 {
    V0906a2c4() {}
    virtual ~V0906a2c4();
};

extern const char name0906a2c4[] __asm__("s_0998bc00");

struct C0906a2c4 : B0906a2c4 {
    C0906a2c4();
    virtual void v0();
    char m_112[20];
    V0906a2c4 m_132;
    int m_136;
    int m_140[8];
};

C0906a2c4::C0906a2c4() : B0906a2c4(name0906a2c4, 17)
{
    m_140[0] = 0;
    m_140[1] = 0;
    m_140[2] = 0;
    m_140[3] = 0;
    m_140[4] = 0;
    m_140[5] = 0;
    m_140[6] = 0;
    m_140[7] = 0;
}

extern const char name091b5478[] __asm__("s_099d9ea0");

struct C091b5478 : B0906a2c4 {
    C091b5478();
    virtual void v0();
    V0906a2c4 m_112;
    char m_116[8];
    int m_124[4];
};

C091b5478::C091b5478() : B0906a2c4(name091b5478, 4)
{
    m_124[0] = 0;
    m_124[1] = 0;
    m_124[2] = 0;
    m_124[3] = 0;
}

extern const char name091bd2f8[] __asm__("s_099da744");

struct C091bd2f8 : B0906a2c4 {
    C091bd2f8();
    virtual void v0();
    char m_112[4];
    V0906a2c4 m_116;
    int m_120[4];
};

C091bd2f8::C091bd2f8() : B0906a2c4(name091bd2f8, 6)
{
    m_120[0] = 0;
    m_120[1] = 0;
    m_120[2] = 0;
    m_120[3] = 0;
}
