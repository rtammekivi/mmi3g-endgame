/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN23CSPHPersistenceListenerC2Ev=0x0871a370 _ZTV32CEngineeringAccessPresCtrlConfig=0x096dcd44 _ZN32CEngineeringAccessPresCtrlConfigC1EP26CEngineeringAccessListener=0x0893becc */
#include "CEngineeringAccessPresCtrlConfig.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d0496c");
extern const char sPersistencePresCtrl[] __asm__("s_096dcda4");
extern const char sConstructorMPersistenceProxyPtrIsNull[] __asm__("s_096dcdb8");
extern const char sCpp[] __asm__("s_096dce0c");

CEngineeringAccessPresCtrlConfig::CEngineeringAccessPresCtrlConfig(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHPersistenceProxyPtr(CSPHPersistenceProxy::createProxy(sPersistencePresCtrl))
{
    CHBTrace trace(&traceCtor);
    if (mSPHPersistenceProxyPtr == 0)
        trace.error(sConstructorMPersistenceProxyPtrIsNull);
    if (mSPHPersistenceProxyPtr == 0)
        hbAssertFailed(60, sCpp);
    registerNotifications();
}
