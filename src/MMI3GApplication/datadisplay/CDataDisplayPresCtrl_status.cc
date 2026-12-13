/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatus __asm__("d_09d00eb4");
extern const char s_0969ccc4[] __asm__("s_0969ccc4");
extern const char s_0969cce0[] __asm__("s_0969cce0");
extern const char s_0969ccf8[] __asm__("s_0969ccf8");

void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

struct CDDMessage {
    char m_pad0[26];
    unsigned short m_funcId;
};

class CDataDisplayPresCtrl {
public:
    void processStatus(const CDDMessage &msg) __asm__("FUN_088c5b28");
    void processStatusPower(int error) __asm__("FUN_088c534c");
    void processStatusVersion(int error) __asm__("FUN_088c44cc");
    void processStatusFrameRequest(int error) __asm__("FUN_088c4220");
    void processStatusFrame(int error) __asm__("FUN_088c4f08");
    void processStatusTxBuffer(int error) __asm__("FUN_088c4d74");

    char m_pad0[0x21c];
    int m_mainState;
};

void CDataDisplayPresCtrl::processStatus(const CDDMessage &msg)
{
    CHBTrace trace(&traceProcessStatus);
    if (m_mainState != 4) {
        if (trace.isEnabled(32))
            traceNotice(&trace, s_0969ccc4, msg.m_funcId);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_0969cce0, msg.m_funcId);
    }
    switch (msg.m_funcId) {
    case 0x300:
        processStatusPower(0);
        break;
    case 0x302:
        processStatusVersion(0);
        break;
    case 0x330:
        processStatusFrameRequest(0);
        break;
    case 0x332:
        processStatusFrame(0);
        break;
    case 0x405:
        processStatusTxBuffer(0);
        break;
    default:
        trace.error(s_0969ccf8, msg.m_funcId);
        break;
    }
}
