/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceRequestCheckSet __asm__("d_09d0165c");
extern const CHBTraceInfo traceResponseCheckSet __asm__("d_09d01650");
extern const char textCheckSet[] __asm__("s_096a2628");
extern const char textNotifications[] __asm__("s_096a2674");
extern const char textLineCoding[] __asm__("s_096a26a8");
extern const char textModelCoding[] __asm__("s_096a26d4");
extern const char textDerivatCoding[] __asm__("s_096a26f8");

void CDisplayManagementPresCtrl::requestCheckSetSplashscreen()
{
    CHBTrace trace(&traceRequestCheckSet);
    trace.info(textCheckSet);
    trace.info(textNotifications);
    CDisplayManagementPresCtrl *self = this;
    requestNotification(0x80000001, self);
    trace.info(textLineCoding);
    m_persistence->requestReadInt(3, 0x100004);
    m_pendingReads++;
    trace.info(textModelCoding);
    m_persistence->requestReadInt(3, 0x100006);
    m_pendingReads++;
    trace.info(textDerivatCoding);
    m_persistence->requestReadInt(3, 0x100008);
    m_pendingReads++;
}

void CDisplayManagementPresCtrl::responseCheckSetSplashscreen()
{
    CHBTrace trace(&traceResponseCheckSet);
    CSPHSplashscreenStub::responseCheckSetSplashscreen();
}
