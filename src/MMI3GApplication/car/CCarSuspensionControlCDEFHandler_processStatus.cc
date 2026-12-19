/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatus __asm__("d_09cff234");
extern const char s_0967e774[] __asm__("s_0967e774");

struct CCarMessage {
    char m_pad0[26];
    unsigned short m_funcId;
};

class CCarSuspensionControlCDEFHandler {
public:
    void processStatus(const CCarMessage &msg, int error) __asm__("FUN_08876794");
    void processStatusVierCLProfil(int error) __asm__("FUN_08876340");
    void processStatusVierCLConfig(int error) __asm__("FUN_088763e0");
    void processStatusVierCLSetup(int error) __asm__("FUN_08876608");
};

void CCarSuspensionControlCDEFHandler::processStatus(const CCarMessage &msg, int error)
{
    CHBTrace trace(&traceProcessStatus);
    switch (msg.m_funcId) {
    case 0x440:
        processStatusVierCLProfil(error);
        break;
    case 0x441:
        processStatusVierCLConfig(error);
        break;
    case 0x442:
        processStatusVierCLSetup(error);
        break;
    default:
        trace.warning(s_0967e774, msg.m_funcId);
        break;
    }
}
