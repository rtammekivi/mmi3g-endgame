/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI12CGcfApiEntryEixEi=0x08f70c34 _ZN8CGScpApi18mapGCFMessageToApiEP20CtemicscpapiListenerRK9CHBStringP9GCFStructP17CtemicscpCallback=0x08f70c6c _ZN8CGScpApi9connectedEP12Ctemicscpapi=0x08f70d1c */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGScpApi.h"

extern const CHBTraceInfo traceScpApi __asm__("d_09d76a10");
extern const char scpApiMapMessage[] __asm__("s_09931f64");

void CGScpApi::mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                  CtemicscpCallback *callback)
{
    CHBTrace trace(&traceScpApi);
    trace.info(scpApiMapMessage, name.c_str());
    for (int i = 0; i < m_apis.count(); i++) {
        CGcfApiEntry &entry = m_apis[i];
        if ((entry.api->*entry.messageReceived)(gcf) == 1)
            break;
    }
}

void avrcpVolumeLink(CGScpApi *link);

void CGScpApi::connected(Ctemicscpapi *api)
{
    CHBTrace trace(&traceScpApi);
    avrcpVolumeLink(this);
    for (int i = 0; i < m_apis.count(); i++) {
        CGcfApiEntry &entry = m_apis[i];
        (entry.api->*entry.onConnected)();
    }
}
