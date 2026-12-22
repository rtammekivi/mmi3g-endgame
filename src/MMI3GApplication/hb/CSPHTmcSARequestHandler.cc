/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo requestTrace __asm__("d_09d7de98");
extern const char sourceFile[] __asm__("s_09989954");
extern const char phonemesForTmcMsgRequest[] __asm__("s_0998a094");
extern const char setTmcWindowOneRequest[] __asm__("s_0998a0c0");
extern const char setTmcWindowTwoRequest[] __asm__("s_0998a0ec");
extern const char setTmcWindowThreeRequest[] __asm__("s_0998a118");

struct SetTmcWindowOneValue3 {
    int m_0[4];
};

struct SetTmcWindowTwoValue3 {
    int m_0[4];
};

struct SetTmcWindowThreeValue3 {
    int m_0[1];
};

class CSPHTmcSAListener {
    char m_0[32];
};

class CSPHTmcSAProxy {
public:
    int requestPhonemesForTmcMsg(CSPHTmcSAListener *listener, int value) __asm__("FUN_0906b5e0");
    int requestSetTmcWindowOne(CSPHTmcSAListener *listener, int value, int value2, const SetTmcWindowOneValue3 &value3) __asm__("FUN_0906b9a8");
    int requestSetTmcWindowTwo(CSPHTmcSAListener *listener, int value, int value2, const SetTmcWindowTwoValue3 &value3) __asm__("FUN_0906b934");
    int requestSetTmcWindowThree(CSPHTmcSAListener *listener, int value, int value2, const SetTmcWindowThreeValue3 &value3) __asm__("FUN_0906b8c0");
};

struct CSPHTmcSARequest {
    short m_client;
    short m_type;
    char m_4[4];
    int m_phonemesForTmcMsgValue;
    int m_setTmcWindowOneValue;
    int m_setTmcWindowOneValue2;
    SetTmcWindowOneValue3 m_setTmcWindowOneValue3;
    int m_setTmcWindowTwoValue;
    int m_setTmcWindowTwoValue2;
    SetTmcWindowTwoValue3 m_setTmcWindowTwoValue3;
    int m_setTmcWindowThreeValue;
    int m_setTmcWindowThreeValue2;
    SetTmcWindowThreeValue3 m_setTmcWindowThreeValue3;
};

struct CSPHTmcSAMessage {
    char m_0[20];
    CSPHTmcSARequest m_request;
};

class CSPHTmcSA {
public:
    void onMessage(CSPHTmcSAMessage *const message) __asm__("FUN_0905ade8");

private:
    bool isForeign(CSPHTmcSARequest *request) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");

    char m_0[148];
    CSPHTmcSAListener m_listener;
    CSPHTmcSAProxy *m_proxy;
};

void CSPHTmcSA::onMessage(CSPHTmcSAMessage *const message)
{
    CHBTrace trace(&requestTrace);
    CSPHTmcSARequest *request = &message->m_request;
    if (isForeign(request))
        return;
    if (request->m_type == 1003) {
        trace.info(phonemesForTmcMsgRequest, name());
        if (!m_proxy)
            hbAssertFailed(1163, sourceFile);
        m_proxy->requestPhonemesForTmcMsg(&m_listener, request->m_phonemesForTmcMsgValue);
    } else if (request->m_type == 1000) {
        trace.info(setTmcWindowOneRequest, name());
        if (!m_proxy)
            hbAssertFailed(1171, sourceFile);
        m_proxy->requestSetTmcWindowOne(&m_listener, request->m_setTmcWindowOneValue, request->m_setTmcWindowOneValue2, request->m_setTmcWindowOneValue3);
    } else if (request->m_type == 1001) {
        trace.info(setTmcWindowTwoRequest, name());
        if (!m_proxy)
            hbAssertFailed(1179, sourceFile);
        m_proxy->requestSetTmcWindowTwo(&m_listener, request->m_setTmcWindowTwoValue, request->m_setTmcWindowTwoValue2, request->m_setTmcWindowTwoValue3);
    } else if (request->m_type == 1002) {
        trace.info(setTmcWindowThreeRequest, name());
        if (!m_proxy)
            hbAssertFailed(1187, sourceFile);
        m_proxy->requestSetTmcWindowThree(&m_listener, request->m_setTmcWindowThreeValue, request->m_setTmcWindowThreeValue2, request->m_setTmcWindowThreeValue3);
    }
}
