/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHBDebugClientC2Ev=0x08075388 _ZN25CSPHDisplayManagementStubC2Ev=0x0917a4fc _ZN20CSPHSplashscreenStubC2Ev=0x088d3704 _ZN33CSPHDisplayManagementInternalStubC2Ev=0x088d2690 _ZN31CDisplayManagementDevCtrlClientC2EPKc=0x090812c4 _ZN18CHBClient_0871a370C2Ev=0x0871a370 _ZTV26CDisplayManagementPresCtrl=0x096a1d70 _ZN26CDisplayManagementPresCtrlC1Ev=0x088ccdec */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d017b8");

CDisplayManagementPresCtrl::CDisplayManagementPresCtrl()
    : CDisplayManagementDevCtrlClient(devCtrlName), m_persistence(CSPHPersistenceClientBaseBroker::attach(persistenceName)),
      m_lineCoding(0), m_modelCoding(0), m_pendingReads(0)
{
    CHBTrace trace(&traceConstructor);
    if (!m_persistence)
        hbAssertFailed(154, fileName);
    CDisplayManagementDevCtrlClient::request(0x80000003, 1);
}
