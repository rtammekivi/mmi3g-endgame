/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListI19CTelCallInformationEC1ERKS1_=0x08732e9c _ZN8CTelListI19CTelCallInformationED1Ev=0x08732260 _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZNK8CTelListI16CTelCallDurationEixEi=0x0882c708 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern void logTelHfpCallDrop(const char *provider, const char *cause, const char *text, int a, int b)
    __asm__("FUN_09027d74");
extern void logTelDrop(const char *reason, const char *provider, const char *text, int a, int b)
    __asm__("FUN_09027ff0");
extern void logTelCallEnd(int seconds, int a, int b) __asm__("FUN_09027f94");
extern const CHBTraceInfo d_09d072a8 __asm__("d_09d072a8");
extern const CHBTraceInfo d_09d072cc __asm__("d_09d072cc");
extern const char s_0970646c[] __asm__("s_0970646c");
extern const char s_09706470[] __asm__("s_09706470");
extern const char s_097063b4[] __asm__("s_097063b4");
extern const char s_097064b0[] __asm__("s_097064b0");

void CTelephonyCallListActionHandlerImpl::logDrop(const char *reason, const char *provider)
{
    CHBTrace trace(&d_09d072a8);
    CHBString cause;
    cause.format(s_0970646c, m_phone->getCause());
    if (m_phone->getDeviceInfo().m_type == DEVICE_HFP) {
        if (trace.isEnabled(64))
            trace.debug(s_09706470, provider, cause.c_str());
        logTelHfpCallDrop(provider, cause.c_str(), s_097063b4, 0, 0);
    } else {
        trace.info(s_097064b0, reason, provider);
        logTelDrop(reason, provider, s_097063b4, 0, 0);
    }
}

void CTelephonyCallListActionHandlerImpl::saveLastDisconnectReason(const int &reason)
{
    CHBTrace trace(&d_09d072cc);
    CTelCallList calls(m_callList);
    int active = 0;
    for (int i = 0; i < calls.count(); i++) {
        if (calls[i].m_state != CALLSTATE_IDLE)
            active = 1;
    }
    if (active)
        m_phone->getCallListFSM()->m_lastDisconnectReason = reason;
}
