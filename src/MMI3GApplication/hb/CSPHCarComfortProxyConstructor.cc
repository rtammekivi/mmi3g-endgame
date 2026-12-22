/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN19CSPHCarComfortProxyC1Eii=0x0914f0c0 _ZTV19CSPHCarComfortProxy=0x099d3e78 _ZN12Attribute100C1Ev=0x0914b02c _ZN12Attribute180C1Ev=0x0914b0f0 _ZN12Attribute212C1Ev=0x0914b23c _ZN12Attribute252C1Ev=0x0914b300 _ZN12Attribute276C1Ev=0x0914b3a4 _ZN12Attribute300C1Ev=0x0914b448 _ZN12Attribute324C1Ev=0x0914b580 _ZN12Attribute344C1Ev=0x0914b4ec _ZN12Attribute368C1Ev=0x0914b614 _ZN12Attribute440C1Ev=0x0914b738 _ZN12Attribute464C1Ev=0x0914b7d0 _ZN12Attribute472C1Ev=0x0914b848 */

const int *attributeInfo() __asm__("FUN_0914f068");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute100 {
    Attribute100();

    int m_0[20];
};

struct Attribute180 {
    Attribute180();

    int m_0[8];
};

struct Attribute212 {
    Attribute212();

    int m_0[10];
};

struct Attribute252 {
    Attribute252();

    int m_0[6];
};

struct Attribute276 {
    Attribute276();

    int m_0[6];
};

struct Attribute300 {
    Attribute300();

    int m_0[6];
};

struct Attribute324 {
    Attribute324();

    int m_0[5];
};

struct Attribute344 {
    Attribute344();

    int m_0[6];
};

struct Attribute368 {
    Attribute368();

    int m_0[18];
};

struct Attribute440 {
    Attribute440();

    int m_0[6];
};

struct Attribute464 {
    Attribute464();

    int m_0[2];
};

struct Attribute472 {
    Attribute472();

    int m_0;
};

class CSPHCarComfortProxy : public CHBClient {
public:
    CSPHCarComfortProxy(int a, int b);
    virtual ~CSPHCarComfortProxy();

private:
    Attribute100 m_100;
    Attribute180 m_180;
    Attribute212 m_212;
    Attribute252 m_252;
    Attribute276 m_276;
    Attribute300 m_300;
    Attribute324 m_324;
    Attribute344 m_344;
    Attribute368 m_368;
    Attribute440 m_440;
    Attribute464 m_464;
    Attribute472 m_472;
    char m_476[44];
    int m_520;
};

CSPHCarComfortProxy::CSPHCarComfortProxy(int a, int b)
    : CHBClient(a, b, 64, attributeInfo(), &m_520, 0)
{
}
