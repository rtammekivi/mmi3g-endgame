/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiDvdWriteString __asm__("d_09d0445c");
extern const char sWriteString[] __asm__("s_096d2c5c");
extern const char sResetPassword[] __asm__("s_096d2c98");
extern const char sDeleteParentalLevel[] __asm__("s_096d2cc0");
extern const char sInvalidKey[] __asm__("s_096d2cec");

void CEngineeringAccessDvd::writeString(const long long &key, const CHBString &text)
{
    CHBTrace trace(&tiDvdWriteString);
    trace.info(sWriteString, key);
    switch (key) {
    case 0x160022:
        trace.info(sResetPassword);
        m_client->resetPassword();
        m_result = 0;
        m_stub->responseWriteString(1, key, m_result);
        break;
    case 0x160013:
        trace.info(sDeleteParentalLevel);
        m_client->deleteParentalLevel();
        m_result = 0;
        m_stub->responseWriteString(1, key, m_result);
        break;
    default:
        trace.info(sInvalidKey);
        m_stub->responseWriteString(1, key, 2);
        break;
    }
}
