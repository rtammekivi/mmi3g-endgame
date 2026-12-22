/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo requestTrace __asm__("d_09d7dd58");
extern const char sourceFile[] __asm__("s_09985e18");
extern const char resourceIdForTMCEventIconRequest[] __asm__("s_09986398");
extern const char resourceIdForPOIIconRequest[] __asm__("s_099863cc");
extern const char renderingInformationForRoadIconRequest[] __asm__("s_099863fc");

class CSPHIconrendererSAListener {
    char m_0[32];
};

class CSPHIconrendererSAProxy {
public:
    int requestResourceIdForTMCEventIcon(CSPHIconrendererSAListener *listener, int value, int value2) __asm__("FUN_0905ee48");
    int requestResourceIdForPOIIcon(CSPHIconrendererSAListener *listener, int value, int value2) __asm__("FUN_0905eea4");
    int requestRenderingInformationForRoadIcon(CSPHIconrendererSAListener *listener, int value, int value2) __asm__("FUN_0905ef04");
};

struct CSPHIconrendererSARequest {
    short m_client;
    short m_type;
    char m_4[4];
    int m_resourceIdForTMCEventIconValue;
    int m_resourceIdForTMCEventIconValue2;
    int m_resourceIdForPOIIconValue;
    int m_resourceIdForPOIIconValue2;
    int m_renderingInformationForRoadIconValue;
    int m_renderingInformationForRoadIconValue2;
};

struct CSPHIconrendererSAMessage {
    char m_0[20];
    CSPHIconrendererSARequest m_request;
};

class CSPHIconrendererSA {
public:
    void onMessage(CSPHIconrendererSAMessage *const message) __asm__("FUN_09051dc0");

private:
    bool isForeign(CSPHIconrendererSARequest *request) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");

    char m_0[148];
    CSPHIconrendererSAListener m_listener;
    CSPHIconrendererSAProxy *m_proxy;
};

void CSPHIconrendererSA::onMessage(CSPHIconrendererSAMessage *const message)
{
    CHBTrace trace(&requestTrace);
    CSPHIconrendererSARequest *request = &message->m_request;
    if (isForeign(request))
        return;
    if (request->m_type == 1000) {
        trace.info(resourceIdForTMCEventIconRequest, name());
        if (!m_proxy)
            hbAssertFailed(507, sourceFile);
        m_proxy->requestResourceIdForTMCEventIcon(&m_listener, request->m_resourceIdForTMCEventIconValue, request->m_resourceIdForTMCEventIconValue2);
    } else if (request->m_type == 1001) {
        trace.info(resourceIdForPOIIconRequest, name());
        if (!m_proxy)
            hbAssertFailed(515, sourceFile);
        m_proxy->requestResourceIdForPOIIcon(&m_listener, request->m_resourceIdForPOIIconValue, request->m_resourceIdForPOIIconValue2);
    } else if (request->m_type == 1002) {
        trace.info(renderingInformationForRoadIconRequest, name());
        if (!m_proxy)
            hbAssertFailed(523, sourceFile);
        m_proxy->requestRenderingInformationForRoadIcon(&m_listener, request->m_renderingInformationForRoadIconValue, request->m_renderingInformationForRoadIconValue2);
    }
}
