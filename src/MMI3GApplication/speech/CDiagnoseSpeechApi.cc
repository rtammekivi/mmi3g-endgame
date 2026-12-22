/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CSpeechIntListC1Ev=0x08073e7c _ZN18CDiagnoseSpeechApiC1EPKcS1_=0x086047c0 _ZTV18CDiagnoseSpeechApi=0x0959feb4 _ZN7CSssApiC2Ev=0x089eab48 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiApi __asm__("d_09ce2fbc");

extern const char sCDiagnoseSpeechApiCpp[] __asm__("s_095a012c");
extern const char sCDiagnoseSpeechApiConnectionNameOrDescriptio[] __asm__("s_095a1e84");
extern const char sCreateDiagnoseSpeechAPIThreadServiceName[] __asm__("s_095a1ec8");

CDiagnoseSpeechApi::CDiagnoseSpeechApi(const char *thread, const char *service)
    : m_94(0), m_tunerCount(0), m_commandCount(0), m_addressCount(0), m_b4(0), m_b8(0), m_bc(0)
{
    CHBTrace trace(&tiApi);
    m_isConnected = 0;
    if (!service) {
        hbAssert(125, sCDiagnoseSpeechApiCpp);
        hbFatal(127, sCDiagnoseSpeechApiCpp, sCDiagnoseSpeechApiConnectionNameOrDescriptio);
    } else {
        trace.info(sCreateDiagnoseSpeechAPIThreadServiceName, thread, service);
        m_service = service;
    }
}
