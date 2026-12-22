/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceEnterSession __asm__("d_09d02ea0");

void CPersistencePresCtrl::requestEnterEngineeringSession(const int &session)
{
    CHBTrace trace(&traceEnterSession);
    m_sessions.add(session);
    diagBus();
    diagBus()->start();
}
