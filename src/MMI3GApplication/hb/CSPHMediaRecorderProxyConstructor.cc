/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN22CSPHMediaRecorderProxyC1Eii=0x091916d0 _ZTV22CSPHMediaRecorderProxy=0x099d7a0c _ZN12Attribute100C1Ev=0x0879d568 _ZN12Attribute136C1Ev=0x0879d8ac _ZN12Attribute184C1Ev=0x0918ec7c _ZN12Attribute196C1Ev=0x08774414 _ZN12Attribute252C1Ev=0x0918ecf4 _ZN12Attribute284C1Ev=0x0918ed9a _ZN12Attribute300C1Ev=0x0918ee20 _ZN12Attribute332C1Ev=0x0918eec0 _ZN12Attribute364C1Ev=0x0918ef60 */
#include "CHBString.h"

const int *attributeInfo() __asm__("FUN_09191428");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute100 {
    Attribute100();

    int m_0[9];
};

struct Attribute136 {
    Attribute136();

    int m_0[12];
};

struct Attribute184 {
    Attribute184();

    int m_0[3];
};

struct Attribute196 {
    Attribute196();

    int m_0;
};

struct Attribute252 {
    Attribute252();

    int m_0[6];
};

struct Attribute284 {
    Attribute284();

    int m_0[4];
};

struct Attribute300 {
    Attribute300();

    int m_0[8];
};

struct Attribute332 {
    Attribute332();

    int m_0[8];
};

struct Attribute364 {
    Attribute364();

    int m_0[29];
};

class CSPHMediaRecorderProxy : public CHBClient {
public:
    CSPHMediaRecorderProxy(int a, int b);
    virtual ~CSPHMediaRecorderProxy();

private:
    Attribute100 m_100;
    Attribute136 m_136;
    Attribute184 m_184;
    Attribute196 m_196;
    char m_200[52];
    Attribute252 m_252;
    CHBString m_276;
    CHBString m_280;
    Attribute284 m_284;
    Attribute300 m_300;
    Attribute332 m_332;
    Attribute364 m_364;
    Attribute196 m_480;
};

CSPHMediaRecorderProxy::CSPHMediaRecorderProxy(int a, int b)
    : CHBClient(a, b, 37, attributeInfo(), reinterpret_cast<char *>(this) + 388, reinterpret_cast<char *>(this) + 460)
{
}
