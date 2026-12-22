/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN14CSPHMediaProxyC1Eii=0x09185fd0 _ZTV14CSPHMediaProxy=0x099d6f98 _ZN12Attribute116C1Ev=0x091825b2 _ZN12Attribute128C1Ev=0x08774414 _ZN12Attribute208C1Ev=0x0879d8ac _ZN12Attribute252C1Ev=0x0879d568 _ZN12Attribute360C1Ev=0x09182524 _ZN12Attribute372C1Ev=0x08774138 _ZN12Attribute416C1Ev=0x09182714 _ZN12Attribute452C1Ev=0x08073e7c _ZN12Attribute704C1Ev=0x09185cf0 */
#include "CHBString.h"

const int *attributeInfo() __asm__("FUN_09185c94");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute116 {
    Attribute116();

    int m_0[3];
};

struct Attribute128 {
    Attribute128();

    int m_0[10];
};

struct Attribute208 {
    Attribute208();

    int m_0[11];
};

struct Attribute252 {
    Attribute252();

    int m_0[27];
};

struct Attribute360 {
    Attribute360();

    int m_0[3];
};

struct Attribute372 {
    Attribute372();

    int m_0[11];
};

struct Attribute416 {
    Attribute416();

    int m_0[9];
};

struct Attribute452 {
    Attribute452();

    int m_0[5];
};

struct Attribute704 {
    Attribute704();

    int m_0[23];
};

class CSPHMediaProxy : public CHBClient {
public:
    CSPHMediaProxy(int a, int b);
    virtual ~CSPHMediaProxy();

private:
    char m_100[16];
    Attribute116 m_116;
    Attribute128 m_128;
    Attribute128 m_168;
    Attribute208 m_208;
    Attribute252 m_252;
    Attribute360 m_360;
    Attribute372 m_372;
    Attribute416 m_416;
    Attribute452 m_452;
    CHBString m_472;
    char m_476[168];
    Attribute128 m_644;
    char m_684[20];
    Attribute704 m_704;
    CHBString m_796;
};

CSPHMediaProxy::CSPHMediaProxy(int a, int b)
    : CHBClient(a, b, 64, attributeInfo(), reinterpret_cast<char *>(this) + 496, reinterpret_cast<char *>(this) + 600)
{
}
