/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo traceResponsePINActivation __asm__("d_09d06e1c");
extern const char msgResponsePINActivation[] __asm__("s_09701764");

void CTelephonyDevicePhoneClientBaseImpl::responsePINActivation(const int &result)
{
    CHBTrace trace(&traceResponsePINActivation);
    if (result)
        m_phone->m_pinRequests.removeFailed();
    trace.info(msgResponsePINActivation, m_phone->m_pinRequests.first().m_status,
               m_phone->m_pinRequests.first().m_facility, m_phone->m_pinRequests.first().m_class, result);
    m_phone->responsePINActivation(m_phone->m_pinRequests, convertResult(result));
}
