/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN18CSPHMapViewerProxyC1Eii=0x09065ee4 _ZTV18CSPHMapViewerProxy=0x0998b720 _ZN12Attribute116C1Ev=0x08085636 _ZN12Attribute132C1Ev=0x0855e094 _ZN12Attribute160C1Ev=0x0810f770 _ZN12Attribute196C1Ev=0x081231d0 _ZN12Attribute220C1Ev=0x08560280 _ZN12Attribute232C1Ev=0x0856025c _ZN12Attribute244C1Ev=0x08560c58 _ZN12Attribute304C1Ev=0x09061b78 _ZN12Attribute316C1Ev=0x0855e2a0 _ZN12Attribute456C1Ev=0x0855e124 _ZN12Attribute492C1Ev=0x09061bd4 _ZN12Attribute656C1Ev=0x08073e7c _ZN12Attribute676C1Ev=0x08562b14 */

const int *attributeInfo() __asm__("FUN_09065c18");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute116 {
    Attribute116();

    int m_0[4];
};

struct Attribute132 {
    Attribute132();

    int m_0[7];
};

struct Attribute160 {
    Attribute160();

    int m_0[4];
};

struct Attribute196 {
    Attribute196();

    int m_0[6];
};

struct Attribute220 {
    Attribute220();

    int m_0[3];
};

struct Attribute232 {
    Attribute232();

    int m_0[3];
};

struct Attribute244 {
    Attribute244();

    int m_0[9];
};

struct Attribute304 {
    Attribute304();

    int m_0[3];
};

struct Attribute316 {
    Attribute316();

    int m_0[35];
};

struct Attribute456 {
    Attribute456();

    int m_0[9];
};

struct Attribute492 {
    Attribute492();

    int m_0[41];
};

struct Attribute656 {
    Attribute656();

    int m_0[5];
};

struct Attribute676 {
    Attribute676();

    int m_0;
};

class CSPHMapViewerProxy : public CHBClient {
public:
    CSPHMapViewerProxy(int a, int b);
    virtual ~CSPHMapViewerProxy();

private:
    char m_100[16];
    Attribute116 m_116;
    Attribute132 m_132;
    Attribute160 m_160;
    Attribute160 m_176;
    char m_192[4];
    Attribute196 m_196;
    Attribute220 m_220;
    Attribute232 m_232;
    Attribute244 m_244;
    Attribute116 m_280;
    char m_296[8];
    Attribute304 m_304;
    Attribute316 m_316;
    Attribute456 m_456;
    Attribute492 m_492;
    Attribute656 m_656;
    Attribute676 m_676;
};

CSPHMapViewerProxy::CSPHMapViewerProxy(int a, int b)
    : CHBClient(a, b, 89, attributeInfo(), reinterpret_cast<char *>(this) + 508, reinterpret_cast<char *>(this) + 628)
{
}
