/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPKvPvS2_=0x080936c8 _ZN9C09060984C1Eii=0x09060984 _ZTV9C09060984=0x0998b3f0 _ZN9C09069560C1Eii=0x09069560 _ZTV9C09069560=0x0998b9f4 _ZN9T08085636C1Ev=0x08085636 */

struct CHBProxy {
    CHBProxy(int a, int b, int n, const void *info, void *p, void *q);
    virtual void v0();
    char m_4[100];
};

const void *info09060984() __asm__("FUN_09060934");

struct E09060984 {
    E09060984() {}
    int m_0;
};

struct C09060984 : CHBProxy {
    C09060984(int a, int b);
    virtual void v0();
    char m_104[12];
    E09060984 m_116;
};

C09060984::C09060984(int a, int b) : CHBProxy(a, b, 12, info09060984(), &m_116, 0)
{
}

const void *info09069560() __asm__("FUN_0906942c");

struct T08085636 {
    T08085636();
    int m_0;
};

struct C09069560 : CHBProxy {
    C09069560(int a, int b);
    virtual void v0();
    int m_104;
    int m_108;
    char m_112[12];
    T08085636 m_124;
};

C09069560::C09069560(int a, int b) : CHBProxy(a, b, 5, info09069560(), &m_104, &m_108)
{
}
