/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -Isrc/MMI3GApplication/diag -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CPDiagnosisC1Ev=0x086f2c30 _ZTV11CPDiagnosis=0x095d0e04 _ZN11CDiagFblockC2Ev=0x08fd3908 _ZN13CTimerHandlerC2Ev=0x08075388 _ZN13COnOffHandlerC2Ev=0x08182f60 _ZN13CDiagObserverC2Ev=0x08c55ea4 _ZN14CPowerObserverC2Ev=0x0871a370 _ZN13CLockObserverC2Ev=0x08706ec8 _ZN13CTriggerPanelC2Ev=0x086f1e40 _ZN11CDiagStreamC1Ev=0x0807dd08 _ZN14CDiagFunctionsC1Ei=0x086f2b6c _ZN16CDiagDescriptorsC1Ev=0x086f2c1c printf=0x08048fc4 */
#include "CPDiagnosis.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
extern "C" int printf(const char *format, ...);
extern const char s_client[] __asm__("s_095d1788");
extern const char s_temporary[] __asm__("s_095d179c");
extern const char s_configuration[] __asm__("s_095d17a4");
extern const char s_started[] __asm__("s_095d17bc");

CPDiagnosis::CPDiagnosis()
    : m_power(powerSubject(s_client)), m_lock(lockSubject(s_client)), m_timer(createTimer(1, self(), 0)), m_f8(0), m_functions(100)
{
    m_timer->start(self());
    readRanges();
    m_descriptors = new CDiagDescriptors;
    m_descriptors->createAll(1, 21, s_temporary);
    readConfiguration(s_configuration);
    m_power->attach(0x80000000, this);
    m_power->attach(0x80000001, this);
    m_power->attach(0x80000002, this);
    m_power->attach(0x80000003, this);
    m_power->attach(0x80000004, this);
    m_power->attach(0x80000005, this);
    m_power->attach(0x80000006, this);
    m_power->attach(0x80000007, this);
    m_lock->attach(0x80000000, this);
    start();
    printf(s_started);
    open();
}
