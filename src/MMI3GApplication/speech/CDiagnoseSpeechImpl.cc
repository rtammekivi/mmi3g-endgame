/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN18CDiagnoseSpeechApiC1EPKcS1_=0x086047c0 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechImpl.h"

extern const CHBTraceInfo tiCreateApi __asm__("d_09ce2ea8");

extern const char sCDiagnoseSpeechImplCreateApiWasCalled[] __asm__("s_0959eba0");
extern const char sCDiagnoseSpeechImplCreateApiApiAlreadyCreate[] __asm__("s_0959ebd0");
extern const char sReader[] __asm__("s_0959ec08");
extern const char sDiagnoseSpeech[] __asm__("s_0959ec10");
extern const char sCDiagnoseSpeechImplCreateApiThreadnameConnec[] __asm__("s_0959ec20");

void *operator new(unsigned size) throw();
int sssSession() __asm__("FUN_0897a8b4");

int CDiagnoseSpeechImpl::createApi()
{
    CHBTrace trace(&tiCreateApi);
    CHBString thread;
    trace.info(sCDiagnoseSpeechImplCreateApiWasCalled);
    if (m_api) {
        trace.info(sCDiagnoseSpeechImplCreateApiApiAlreadyCreate);
        return 0;
    }
    thread = CHBString(sReader) + CHBString(sDiagnoseSpeech);
    if (trace.isEnabled(64))
        trace.debug(sCDiagnoseSpeechImplCreateApiThreadnameConnec, thread.c_str(), m_connection.c_str());
    m_api = new CDiagnoseSpeechApi(thread.c_str(), m_connection.c_str());
    if (m_api)
        m_api->attach(sssSession(), m_listener);
    return 1;
}
