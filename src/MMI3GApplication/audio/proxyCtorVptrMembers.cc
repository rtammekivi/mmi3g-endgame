/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPKvPvS2_=0x080936c8 _ZN9C0906b7f8C1Eii=0x0906b7f8 _ZTV9C0906b7f8=0x0998bc08 _ZTV9V0906b7f8=0x09a31388 _ZN9T0906b7f8C1Ev=0x085ad950 */

struct CHBProxy {
    CHBProxy(int a, int b, int n, const void *info, void *p, void *q);
    virtual void v0();
    char m_4[100];
};

const void *info0906b7f8() __asm__("FUN_0906b630");

struct V0906b7f8 {
    V0906b7f8() {}
    virtual ~V0906b7f8();
};

struct T0906b7f8 {
    T0906b7f8();
    int m_0;
};

struct C0906b7f8 : CHBProxy {
    C0906b7f8(int a, int b);
    virtual void v0();
    char m_104[20];
    V0906b7f8 m_124;
    int m_128;
    char m_132[32];
    char m_164[40];
    V0906b7f8 m_204;
    V0906b7f8 m_208;
    V0906b7f8 m_212;
    V0906b7f8 m_216;
    V0906b7f8 m_220;
    T0906b7f8 m_224;
};

C0906b7f8::C0906b7f8(int a, int b) : CHBProxy(a, b, 17, info0906b7f8(), m_132, m_164)
{
}
