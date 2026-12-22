/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV25CSNCNavStatusControlProxy=0x0940e6d8 _ZN25CSNCNavStatusControlProxyC1Eii=0x081cc634 _ZN16CNavValue81cbdacC1Ev=0x081cbdac _ZN16CNavValue8e3b8acC1Ei=0x08e3b8ac _ZN16CNavValue8e3f498C1Ev=0x08e3f498 _ZN16CNavValue8e38b28C1Ev=0x08e38b28 _ZN16CNavValue81cbe84C1Ev=0x081cbe84 _ZN16CNavValue8e3e8a4C1Ev=0x08e3e8a4 _ZN16CNavValue81cbefeC1Ev=0x081cbefe _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue8e3bfb4C1Ev=0x08e3bfb4 _ZN16CNavValue8defe44C1Ei=0x08defe44 */
#include "CHBString.h"

#pragma interface

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CNavValue81cbdac {
public:
    CNavValue81cbdac();

private:
    int m_0[7];
};

class CNavValue8e3b8ac {
public:
    CNavValue8e3b8ac(int size = 16);

private:
    int m_0[12];
};

class CNavValue8e3f498 {
public:
    CNavValue8e3f498();

private:
    int m_0[6];
};

class CNavValue8e38b28 {
public:
    CNavValue8e38b28();

private:
    int m_0[6];
};

class CNavValue81cbe84 {
public:
    CNavValue81cbe84();

private:
    int m_0;
};

class CNavValue8e3e8a4 {
public:
    CNavValue8e3e8a4();

private:
    int m_0[5];
};

class CNavValue81cbefe {
public:
    CNavValue81cbefe();

private:
    int m_0[3];
};

class CProxyHandle {
public:
    CProxyHandle();

private:
    int m_0[3];
};

class CNavValue8e3bfb4 {
public:
    CNavValue8e3bfb4();

private:
    int m_0[2];
};

class CNavValue8defe44 {
public:
    CNavValue8defe44(int size = 256);

private:
    int m_0[9];
};

int *requestMap() __asm__("FUN_081cc5d8");

class CSNCNavStatusControlProxy : public CHBProxy {
public:
    CSNCNavStatusControlProxy(int client, int server);
    virtual void onMessage();

private:
    char m_pad100[4];
    CNavValue81cbdac m_104;
    CNavValue8e3b8ac m_132;
    CNavValue8e3b8ac m_180;
    CNavValue8e3f498 m_228;
    CNavValue8e38b28 m_252;
    CNavValue81cbe84 m_276;
    char m_pad280[4];
    CNavValue8e3e8a4 m_284;
    CNavValue81cbefe m_304;
    int m_attributeStates[1];
    char m_pad320[40];
    int m_requestStates[1];
    char m_pad364[52];
    CProxyHandle m_416;
    char m_pad428[4];
    CNavValue8e3bfb4 m_432;
    char m_pad440[4];
    CNavValue8defe44 m_444;
    CHBString m_480;
    char m_pad484[12];
    CNavValue8defe44 m_496;
};

CSNCNavStatusControlProxy::CSNCNavStatusControlProxy(int client, int server)
    : CHBProxy(client, server, 31, requestMap(), m_attributeStates, m_requestStates)
{
}
