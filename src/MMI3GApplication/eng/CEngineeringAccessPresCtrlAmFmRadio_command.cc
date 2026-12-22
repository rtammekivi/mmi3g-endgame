/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04cf0");
extern const char sRequestWriteStringWriteString[] __asm__("s_096e4c90");

extern const char *writeStringName __asm__("d_09a503fc");

void CEngineeringAccessPresCtrlAmFmRadio::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    m_status = ENG_OK;
    if (mSPHAMFMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x10009:
        case 0x10700:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(2);
            break;
        case 0x1000a:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(3);
            break;
        case 0x1000b:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(4);
            break;
        case 0x1000c:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(5);
            break;
        case 0x1000d:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(6);
            break;
        case 0x1000e:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(7);
            break;
        case 0x1000f:
        case 0x10701:
            mSPHAMFMTunerEngineeringProxyPtr->requestCommand(1);
            break;
        case 0x1080e:
            mSPHAMFMTunerEngineeringProxyPtr->requestScan(1);
            break;
        case 0x1080f:
            mSPHAMFMTunerEngineeringProxyPtr->requestScan(2);
            break;
        case 0x10810:
            mSPHAMFMTunerEngineeringProxyPtr->requestScan(3);
            break;
        case 0x11029:
            mSPHAMFMTunerEngineeringProxyPtr->requestReset();
            break;
        default:
            trace.warning(sRequestWriteStringWriteString, writeStringName);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    if (m_status != ENG_OK)
        m_listener->responseWriteString(1, key, m_status);
}
