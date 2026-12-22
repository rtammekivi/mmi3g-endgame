/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -Isrc/MMI3GApplication/diag */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CPDiagnosisD0Ev=0x086f2894 _ZN11CPDiagnosisD1Ev=0x086f2a0c _ZTV11CPDiagnosis=0x095d0e04 _ZN11CDiagFblockD2Ev=0x08fd3954 _ZN13CTimerHandlerD2Ev=0x080753b4 _ZN13COnOffHandlerD2Ev=0x08182f1c _ZN13CDiagObserverD2Ev=0x08c55ed0 _ZN14CPowerObserverD2Ev=0x0871a394 _ZN13CLockObserverD2Ev=0x08706eec _ZN13CTriggerPanelD2Ev=0x086f1e20 _ZN11CDiagStreamD1Ev=0x0807d524 _ZN15CDiagFunctionsD1Ev=0x086f2828 _ZN14CDiagFunctionsD1Ev=0x086f2828 */
#include "CPDiagnosis.h"

CPDiagnosis::~CPDiagnosis()
{
    m_power->detach(this);
    m_power->release();
    m_lock->detach(this);
    m_lock->release();
    close();
}
