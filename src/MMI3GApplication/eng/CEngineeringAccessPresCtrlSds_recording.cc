/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiED1Ev=0x0804d504 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04730");
extern const char sRequestWriteStringKey[] __asm__("s_096da544");
extern const char sStartRecord[] __asm__("s_096da580");
extern const char sStopRecord[] __asm__("s_096da590");
extern const char sInvalidKey[] __asm__("s_096da59c");

void CEngineeringAccessPresCtrlSds::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0xd0032: {
        trace.info(sStartRecord);
        CHBList<int> channels;
        for (unsigned char i = 0; i < 12; i++) {
            if (mActiveAudioArrayForRecord[i])
                channels.append(i);
        }
        mDiagnoseSpeechProxyPtr->requestStartMonitoring(this, channels, value);
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    }
    case 0xd0033: {
        trace.info(sStopRecord);
        CHBList<int> channels;
        for (unsigned char i = 0; i < 12; i++) {
            if (mActiveAudioArrayForRecord[i])
                channels.append(i);
        }
        mDiagnoseSpeechProxyPtr->requestStopMonitoring(this, channels, value);
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    }
    default:
        trace.info(sInvalidKey);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}
