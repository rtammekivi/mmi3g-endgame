/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV23CSNCNavPositioningProxy=0x0940f098 _ZN23CSNCNavPositioningProxyC1Eii=0x081d652c _ZN16CNavValue8e3ca5cC1Ev=0x08e3ca5c _ZN16CNavValue8defe44C1Ei=0x08defe44 _ZN16CNavValue81d59d4C1Ev=0x081d59d4 _ZN16CNavValue81d5a9cC1Ev=0x081d5a9c _ZN16CNavValue81d5c34C1Ev=0x081d5c34 _ZN16CNavValue81d5cdcC1Ev=0x081d5cdc _ZN16CNavValue81d5bccC1Ev=0x081d5bcc _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue8e3a9fcC1Ev=0x08e3a9fc _ZN13CHBByteBufferC1Ev=0x0807dd08 */
#include "CHBString.h"

#pragma interface

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CNavValue8e3ca5c {
public:
    CNavValue8e3ca5c();

private:
    int m_0[12];
};

class CNavValue8defe44 {
public:
    CNavValue8defe44(int size = 256);

private:
    int m_0[9];
};

class CNavValue81d59d4 {
public:
    CNavValue81d59d4();

private:
    char m_0[6];
};

class CNavValue81d5a9c {
public:
    CNavValue81d5a9c();

private:
    int m_0[10];
};

class CNavValue81d5c34 {
public:
    CNavValue81d5c34();

private:
    int m_0[11];
};

class CNavValue81d5cdc {
public:
    CNavValue81d5cdc();

private:
    int m_0[14];
};

class CNavValue81d5bcc {
public:
    CNavValue81d5bcc();

private:
    int m_0[4];
};

class CProxyHandle {
public:
    CProxyHandle();

private:
    int m_0[3];
};

class CNavValue8e3a9fc {
public:
    CNavValue8e3a9fc();

private:
    int m_0[14];
};

class CHBByteBuffer {
public:
    CHBByteBuffer();

private:
    int m_0[6];
};

int *requestMap() __asm__("FUN_081d64d0");

class CSNCNavPositioningProxy : public CHBProxy {
public:
    CSNCNavPositioningProxy(int client, int server);
    virtual void onMessage();

private:
    CNavValue8e3ca5c m_100;
    CNavValue8defe44 m_148;
    CNavValue81d59d4 m_184;
    char m_pad190[2];
    CNavValue81d5a9c m_192;
    char m_pad232[4];
    CNavValue81d5c34 m_236;
    char m_pad280[4];
    CNavValue81d5cdc m_284;
    int m_attributeStates[1];
    char m_pad344[32];
    int m_requestStates[1];
    char m_pad380[24];
    CNavValue81d5bcc m_404;
    CProxyHandle m_420;
    CNavValue8e3a9fc m_432;
    char m_pad488[12];
    CHBByteBuffer m_500;
};

CSNCNavPositioningProxy::CSNCNavPositioningProxy(int client, int server)
    : CHBProxy(client, server, 17, requestMap(), m_attributeStates, m_requestStates)
{
}
