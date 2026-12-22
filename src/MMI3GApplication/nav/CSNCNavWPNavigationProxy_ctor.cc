/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV24CSNCNavWPNavigationProxy=0x0940fa90 _ZN24CSNCNavWPNavigationProxyC1Eii=0x081df264 _ZN16CNavValue81de51cC1Ev=0x081de51c _ZN16CNavValue81de576C1Ev=0x081de576 _ZN16CNavValue8e3a9fcC1Ev=0x08e3a9fc _ZN16CNavValue81de5caC1Ev=0x081de5ca _ZN16CNavValue81de62aC1Ev=0x081de62a _ZN16CNavValue81de68aC1Ev=0x081de68a _ZN16CNavValue81de6eeC1Ev=0x081de6ee _ZN16CNavValue81de748C1Ev=0x081de748 _ZN16CNavValue81de820C1Ev=0x081de820 _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue8e30234C1Ev=0x08e30234 _ZN16CNavValue8e310a8C1Ev=0x08e310a8 */
#include "CHBString.h"

#pragma interface

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CNavValue81de51c {
public:
    CNavValue81de51c();

private:
    int m_0[3];
};

class CNavValue81de576 {
public:
    CNavValue81de576();

private:
    int m_0[2];
};

class CNavValue8e3a9fc {
public:
    CNavValue8e3a9fc();

private:
    int m_0[14];
};

class CNavValue81de5ca {
public:
    CNavValue81de5ca();

private:
    int m_0[4];
};

class CNavValue81de62a {
public:
    CNavValue81de62a();

private:
    int m_0[4];
};

class CNavValue81de68a {
public:
    CNavValue81de68a();

private:
    int m_0[3];
};

class CNavValue81de6ee {
public:
    CNavValue81de6ee();

private:
    int m_0;
};

class CNavValue81de748 {
public:
    CNavValue81de748();

private:
    int m_0[9];
};

class CNavValue81de820 {
public:
    CNavValue81de820();

private:
    char m_0[10];
};

class CProxyHandle {
public:
    CProxyHandle();

private:
    int m_0[3];
};

class CNavValue8e30234 {
public:
    CNavValue8e30234();

private:
    int m_0[277];
};

class CNavValue8e310a8 {
public:
    CNavValue8e310a8();

private:
    int m_0[8];
};

int *requestMap() __asm__("FUN_081df208");

class CSNCNavWPNavigationProxy : public CHBProxy {
public:
    CSNCNavWPNavigationProxy(int client, int server);
    virtual void onMessage();

private:
    CNavValue81de51c m_100;
    CNavValue81de576 m_112;
    CNavValue8e3a9fc m_120;
    CNavValue81de5ca m_176;
    CNavValue81de62a m_192;
    CNavValue81de68a m_208;
    CNavValue81de68a m_220;
    CNavValue81de6ee m_232;
    CNavValue81de748 m_236;
    CNavValue81de748 m_272;
    CNavValue81de820 m_308;
    CNavValue81de820 m_318;
    int m_attributeStates[1];
    char m_pad332[44];
    int m_requestStates[1];
    char m_pad380[96];
    CProxyHandle m_476;
    char m_pad488[4];
    CNavValue8e30234 m_492;
    CNavValue8e3a9fc m_1600;
    char m_pad1656[28];
    CNavValue8e30234 m_1684;
    char m_pad2792[4];
    CNavValue8e310a8 m_2796;
    CNavValue81de820 m_2828;
};

CSNCNavWPNavigationProxy::CSNCNavWPNavigationProxy(int client, int server)
    : CHBProxy(client, server, 37, requestMap(), m_attributeStates, m_requestStates)
{
}
