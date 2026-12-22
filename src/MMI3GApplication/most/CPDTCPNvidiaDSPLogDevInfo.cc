/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo logDevInfo __asm__("d_09cf6a90");
extern const char responseText[] __asm__("d_095dc41c");
extern const char internalErrorText[] __asm__("d_095dc460");
extern const char reasonText[] __asm__("d_095dc498");

struct CLogDevReason {
    int m_reason;
    unsigned short m_block;
    unsigned short m_function;
};

struct CLogDevEvent {
    int m_0[5];
    CLogDevReason m_20;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processLogDevInfoEvent(const CLogDevEvent &event) __asm__("FUN_0873ea54");

private:
    void processMOSTResponseFromRemoteDevice(const CLogDevReason &reason) __asm__("FUN_0873e4d0");
    void onDeviceDetached(unsigned short key) __asm__("FUN_0873cf54");
};

void CPDTCPCommunicationNvidiaDSP::processLogDevInfoEvent(const CLogDevEvent &event)
{
    CHBTrace trace(&logDevInfo);
    const CLogDevReason &reason = event.m_20;
    if (trace.isEnabled(64))
        trace.debug(responseText, event.m_20.m_block, event.m_20.m_function, event.m_20.m_reason);
    switch (event.m_20.m_reason) {
    case 1:
    case 4:
    case 7:
        processMOSTResponseFromRemoteDevice(reason);
        break;
    case 12:
        onDeviceDetached(reason.m_block);
        break;
    case 14:
        trace.error(internalErrorText, reason.m_function);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(reasonText, reason.m_reason);
        break;
    case 6:
        break;
    }
}
