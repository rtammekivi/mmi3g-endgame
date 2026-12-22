/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV25CSNCNavLocationInputProxy=0x0940f250 _ZN25CSNCNavLocationInputProxyC1Eii=0x081d86d4 _ZN16CNavValue81d7c70C1Ev=0x081d7c70 _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue8e3b37cC1Ei=0x08e3b37c _ZN16CNavValue8e3a9fcC1Ev=0x08e3a9fc _ZN13CHBStringListC1Ev=0x080642b0 _ZN11CHBByteListC1Ev=0x08085636 _ZN16CNavValue8e3a194C1Ev=0x08e3a194 */
#include "CHBString.h"

#pragma interface

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CNavValue81d7c70 {
public:
    CNavValue81d7c70();

private:
    int m_0[8];
};

class CProxyHandle {
public:
    CProxyHandle();

private:
    int m_0[3];
};

class CNavValue8e3b37c {
public:
    CNavValue8e3b37c(int size = 32);

private:
    int m_0[8];
};

class CNavValue8e3a9fc {
public:
    CNavValue8e3a9fc();

private:
    int m_0[14];
};

class CHBStringList {
public:
    CHBStringList();

private:
    int m_0[4];
};

class CHBByteList {
public:
    CHBByteList();

private:
    int m_0[4];
};

class CNavValue8e3a194 {
public:
    CNavValue8e3a194();

private:
    int m_0[26];
};

int *requestMap() __asm__("FUN_081d83f4");

class CSNCNavLocationInputProxy : public CHBProxy {
public:
    CSNCNavLocationInputProxy(int client, int server);
    virtual void onMessage();

private:
    char m_pad100[4];
    CNavValue81d7c70 m_104;
    int m_attributeStates[1];
    char m_pad140[4];
    int m_requestStates[1];
    char m_pad148[112];
    CProxyHandle m_260;
    CHBString m_272;
    CNavValue8e3b37c m_276;
    CNavValue8e3a9fc m_308;
    char m_pad364[12];
    CHBStringList m_376;
    CHBByteList m_392;
    CHBString m_408;
    CHBString m_412;
    char m_pad416[4];
    CNavValue8e3a9fc m_420;
    char m_pad476[4];
    CNavValue8e3a9fc m_480;
    CHBByteList m_536;
    char m_pad552[20];
    CNavValue8e3a194 m_572;
    char m_pad676[12];
    CHBString m_688;
    CHBStringList m_692;
    CHBStringList m_708;
};

CSNCNavLocationInputProxy::CSNCNavLocationInputProxy(int client, int server)
    : CHBProxy(client, server, 29, requestMap(), m_attributeStates, m_requestStates)
{
}
