/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlAddressbook.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d048b8");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096da968");
extern const char sOadbCancelling[] __asm__("s_096da9b8");
extern const char sNotInTheSwitch[] __asm__("s_096da9c8");

enum {
    OADB_CANCELLING = 0xc0000
};

void CEngineeringAccessPresCtrlAddressbook::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch (key) {
    case OADB_CANCELLING:
        trace.info(sOadbCancelling);
        mSPProfMgrEngineeringProxyPtr->requestCancelImport(value != 0);
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}
