/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9B0906a2c4C2EPKci=0x0806f134 _ZN9C0906a2c4C1Ev=0x0906a2c4 _ZTV9C0906a2c4=0x0998bb8c _ZTV9V0906a2c4=0x09a31388 */

struct B0906a2c4 {
    B0906a2c4(const char *name, int n);
    virtual void v0();
    char m_4[128];
};

struct V0906a2c4 {
    V0906a2c4() {}
    virtual ~V0906a2c4();
};

extern const char name0906a2c4[] __asm__("s_0998bc00");

struct C0906a2c4 : B0906a2c4 {
    C0906a2c4();
    virtual void v0();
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
