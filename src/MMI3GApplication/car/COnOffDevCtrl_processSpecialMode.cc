/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-regmove */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffDevCtrl.h"

extern const char sDiagModeReq[] __asm__("s_0959ca34");
extern const CHBTraceInfo traceSpecialMode __asm__("d_09ce2d34");
extern const char sDiagModeRBDReq[] __asm__("s_0959cba8");
extern const char sDiagModeOffReq[] __asm__("s_0959cbf0");
extern const char sBiosModeReq[] __asm__("s_0959cc38");
extern const char sQMsgTransport[] __asm__("s_0959cc7c");
extern const char sQMsgCritical[] __asm__("s_0959ccc4");
extern const char sQModeFalse[] __asm__("s_0959cd0c");
extern const char sNormalModeReq[] __asm__("s_0959cd38");
extern const char sInvalidSpecialMode[] __asm__("s_0959cd80");

int COnOffDevCtrl::processSpecialMode(const SOnOffIPCData *d)
{
    int handled = 0;
    CHBTrace trace(&traceSpecialMode);
    switch (d->specialMode) {
    case 3:
        trace.info(sDiagModeRBDReq);
        sendShutDownRequest(0);
        setSystemState(11);
        break;
    case 1:
        trace.info(sDiagModeReq);
        if (!m_shutdownRequested)
            sendShutDownRequest(0);
        setSystemState(15);
        break;
    case 2:
        trace.info(sDiagModeOffReq);
        setSystemState(16);
        break;
    case 5:
        trace.info(sBiosModeReq);
        sendShutDownRequest(0);
        m_shutdownRequested = 0;
        setSystemState(17);
        break;
    case 9:
        trace.info(sQMsgTransport);
        setSystemState(30);
        break;
    case 11:
        trace.info(sQMsgCritical);
        setSystemState(28);
        break;
    case 10:
        trace.info(sQModeFalse);
        break;
    case 6: {
        int mode = ((d->specialData[0] << 8 | d->specialData[1]) << 8 | d->specialData[2]) << 8 | d->specialData[3];
        handled = 1;
        setSpecialMode(mode);
        break;
    }
    case 0:
        sendResponse(0);
        trace.info(sNormalModeReq);
        setSystemState(18);
        break;
    default:
        trace.error(sInvalidSpecialMode);
        break;
    }
    m_lastSpecialMode = d->specialMode;
    return handled;
}
