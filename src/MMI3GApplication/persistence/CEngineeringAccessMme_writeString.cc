/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiMmeWriteString __asm__("d_09d045dc");
extern const char sWriteString[] __asm__("s_096d61c4");
extern const char sActivateAmFm[] __asm__("s_096d6200");
extern const char sDeactivateAmFm[] __asm__("s_096d6218");
extern const char sActivateCdc[] __asm__("s_096d6230");
extern const char sDeactivateCdc[] __asm__("s_096d6244");
extern const char sActivateDvdc[] __asm__("s_096d625c");
extern const char sDeactivateDvdc[] __asm__("s_096d6274");
extern const char sWrongKey[] __asm__("s_096d628c");

void CEngineeringAccessMme::requestWriteString(const long long &key, const CHBString &text)
{
    CHBTrace trace(&tiMmeWriteString);
    trace.info(sWriteString, key);
    m_request.m_value = 0;
    int result = 0;
    switch (key) {
    case 0x100000:
        trace.info(sActivateAmFm);
        m_cluster->activateAmFm(1);
        break;
    case 0x100001:
        trace.info(sDeactivateAmFm);
        m_cluster->activateAmFm(0);
        break;
    case 0x100002:
        trace.info(sActivateCdc);
        m_cluster->activateCdc(1);
        break;
    case 0x100003:
        trace.info(sDeactivateCdc);
        m_cluster->activateCdc(0);
        break;
    case 0x100004:
        trace.info(sActivateDvdc);
        m_cluster->activateDvdc(1);
        break;
    case 0x100005:
        trace.info(sDeactivateDvdc);
        m_cluster->activateDvdc(0);
        break;
    default:
        trace.warning(sWrongKey);
        result = 2;
        break;
    }
    m_stub->responseWriteString(1, key, result);
}
