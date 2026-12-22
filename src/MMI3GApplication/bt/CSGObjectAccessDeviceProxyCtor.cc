/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV26CSGObjectAccessDeviceProxy=0x0953bff4 _ZN26CSGObjectAccessDeviceProxyC1Eii=0x084c8f28 _ZN10CHBIntListC1Ev=0x08099b5c _ZN13CHBStringListC1Ev=0x080642b0 _ZN11CHBPairListC1Ev=0x08498710 */
#include "CHBString.h"

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[100];
};

class CHBIntList {
public:
    CHBIntList();

private:
    int m_0[4];
};

class CHBStringList {
public:
    CHBStringList();

private:
    int m_0[4];
};

class CHBPairList {
public:
    CHBPairList();

private:
    int m_0[4];
};

int *objectAccessRequestMap() __asm__("FUN_084c8c74");

class CSGObjectAccessDeviceProxy : public CHBProxy {
public:
    CSGObjectAccessDeviceProxy(int client, int server);
    virtual void onMessage();

private:
    int m_attributeStates[1];
    int m_requestStates[1];
    int m_112[33];
    CHBIntList m_244;
    CHBString m_260;
    int m_264[2];
    CHBIntList m_272;
    CHBString m_288;
    CHBString m_292;
    int m_296[2];
    CHBIntList m_304;
    CHBString m_320;
    CHBString m_324;
    int m_328[2];
    CHBIntList m_336;
    CHBString m_352;
    int m_356[2];
    CHBIntList m_364;
    int m_380[3];
    CHBIntList m_392;
    CHBStringList m_408;
    CHBStringList m_424;
    int m_440;
    CHBIntList m_444;
    CHBStringList m_460;
    int m_476;
    CHBPairList m_480;
};

CSGObjectAccessDeviceProxy::CSGObjectAccessDeviceProxy(int client, int server)
    : CHBProxy(client, server, 111, objectAccessRequestMap(), m_attributeStates, m_requestStates)
{
}
