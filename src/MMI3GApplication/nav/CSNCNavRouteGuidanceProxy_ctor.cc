/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV25CSNCNavRouteGuidanceProxy=0x0940eb60 _ZN25CSNCNavRouteGuidanceProxyC1Eii=0x081d0ad0 _ZN16CNavValue81cfb9cC1Ev=0x081cfb9c _ZN13CHBByteBufferC1Ev=0x0807dd08 _ZN16CNavValue81cfeb8C1Ev=0x081cfeb8 _ZN16CNavValue81cfbfeC1Ev=0x081cfbfe _ZN16CNavValue8e33658C1Ei=0x08e33658 _ZN16CNavValue81cfcbcC1Ev=0x081cfcbc _ZN16CNavValue81cfd48C1Ev=0x081cfd48 _ZN16CNavValue81cfdb2C1Ev=0x081cfdb2 _ZN16CNavValue81cfe28C1Ev=0x081cfe28 _ZN16CNavValue81cff18C1Ev=0x081cff18 _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue81cfc56C1Ev=0x081cfc56 _ZN16CNavValue81cfcf4C1Ev=0x081cfcf4 */
#include "CHBString.h"

#pragma interface

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CNavValue81cfb9c {
public:
    CNavValue81cfb9c();

private:
    int m_0[3];
};

class CHBByteBuffer {
public:
    CHBByteBuffer();

private:
    int m_0[6];
};

class CNavValue81cfeb8 {
public:
    CNavValue81cfeb8();

private:
    int m_0[7];
};

class CNavValue81cfbfe {
public:
    CNavValue81cfbfe();

private:
    int m_0;
};

class CNavValue8e33658 {
public:
    CNavValue8e33658(int size = 8);

private:
    int m_0[22];
};

class CNavValue81cfcbc {
public:
    CNavValue81cfcbc();

private:
    int m_0[13];
};

class CNavValue81cfd48 {
public:
    CNavValue81cfd48();

private:
    char m_0[6];
};

class CNavValue81cfdb2 {
public:
    CNavValue81cfdb2();

private:
    int m_0[3];
};

class CNavValue81cfe28 {
public:
    CNavValue81cfe28();

private:
    int m_0[7];
};

class CNavValue81cff18 {
public:
    CNavValue81cff18();

private:
    int m_0[4];
};

class CProxyHandle {
public:
    CProxyHandle();

private:
    int m_0[3];
};

class CNavValue81cfc56 {
public:
    CNavValue81cfc56();

private:
    char m_0[8];
};

class CNavValue81cfcf4 {
public:
    CNavValue81cfcf4();

private:
    int m_0[2];
};

int *requestMap() __asm__("FUN_081d0a74");

class CSNCNavRouteGuidanceProxy : public CHBProxy {
public:
    CSNCNavRouteGuidanceProxy(int client, int server);
    virtual void onMessage();

private:
    CNavValue81cfb9c m_100;
    CHBString m_112;
    CHBString m_116;
    CHBString m_120;
    CHBString m_124;
    CHBByteBuffer m_128;
    CHBByteBuffer m_152;
    CNavValue81cfeb8 m_176;
    CNavValue81cfbfe m_204;
    CNavValue8e33658 m_208;
    CNavValue81cfcbc m_296;
    char m_pad348[10];
    CNavValue81cfd48 m_358;
    CNavValue81cfdb2 m_364;
    CNavValue81cfe28 m_376;
    CHBString m_404;
    CNavValue81cff18 m_408;
    CHBByteBuffer m_424;
    int m_attributeStates[1];
    char m_pad452[80];
    int m_requestStates[1];
    char m_pad536[28];
    CProxyHandle m_564;
    char m_pad576[2];
    CNavValue81cfc56 m_578;
    char m_pad586[14];
    CNavValue81cfcf4 m_600;
};

CSNCNavRouteGuidanceProxy::CSNCNavRouteGuidanceProxy(int client, int server)
    : CHBProxy(client, server, 30, requestMap(), m_attributeStates, m_requestStates)
{
}
