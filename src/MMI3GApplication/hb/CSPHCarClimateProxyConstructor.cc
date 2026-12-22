/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN19CSPHCarClimateProxyC1Eii=0x09148c48 _ZTV19CSPHCarClimateProxy=0x099d3af4 _ZN12Attribute100C1Ev=0x091443b8 _ZN12Attribute112C1Ev=0x0914421c _ZN12Attribute232C1Ev=0x0914442c _ZN12Attribute264C1Ev=0x091444fc _ZN12Attribute336C1Ev=0x0914477c _ZN12Attribute352C1Ev=0x09144570 _ZN12Attribute408C1Ev=0x091446e2 _ZN12Attribute456C1Ev=0x0914463a _ZN12Attribute516C1Ev=0x09144802 */

const int *attributeInfo() __asm__("FUN_09148bec");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute100 {
    Attribute100();

    int m_0[3];
};

struct Attribute112 {
    Attribute112();

    int m_0[30];
};

struct Attribute232 {
    Attribute232();

    int m_0[8];
};

struct Attribute264 {
    Attribute264();

    int m_0[3];
};

struct Attribute336 {
    Attribute336();

    int m_0[4];
};

struct Attribute352 {
    Attribute352();

    int m_0[14];
};

struct Attribute408 {
    Attribute408();

    int m_0[12];
};

struct Attribute456 {
    Attribute456();

    int m_0;
};

struct Attribute516 {
    Attribute516();

    int m_0[5];
};

class CSPHCarClimateProxy : public CHBClient {
public:
    CSPHCarClimateProxy(int a, int b);
    virtual ~CSPHCarClimateProxy();

private:
    Attribute100 m_100;
    Attribute112 m_112;
    Attribute232 m_232;
    Attribute264 m_264;
    Attribute264 m_276;
    Attribute264 m_288;
    Attribute264 m_300;
    char m_312[24];
    Attribute336 m_336;
    Attribute352 m_352;
    Attribute408 m_408;
    Attribute456 m_456;
    char m_460[16];
    Attribute456 m_476;
    char m_480[16];
    Attribute456 m_496;
    char m_500[16];
    Attribute516 m_516;
    Attribute232 m_536;
    char m_568[192];
    Attribute456 m_760;
};

CSPHCarClimateProxy::CSPHCarClimateProxy(int a, int b)
    : CHBClient(a, b, 90, attributeInfo(), reinterpret_cast<char *>(this) + 552, reinterpret_cast<char *>(this) + 732)
{
}
