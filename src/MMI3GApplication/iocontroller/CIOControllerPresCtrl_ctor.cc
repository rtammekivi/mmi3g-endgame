/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN20CSPHIOControllerStubC2Ev=0x09180e7c _ZN20CSPHIOControllerStubD2Ev=0x09180e4c _ZN26CIOControllerEventConsumerC2Ev=0x088d4bbc _ZN26CIOControllerEventConsumerD2Ev=0x088d4988 _ZN6CHBIpcC1Ev=0x0807ff34 _ZN6CHBIpcD1Ev=0x0807ff4c _ZTV21CIOControllerPresCtrl=0x096a5884 _ZN21CIOControllerPresCtrlC1Ev=0x088d4be0 _ZN21CIOControllerPresCtrlD1Ev=0x088d4ad4 _ZN21CIOControllerPresCtrlD0Ev=0x088d49c4 */
#include "CIOControllerPresCtrl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d0195c");
extern const CHBTraceInfo traceDestructor __asm__("d_09d01950");
extern const char textCloseFailed[] __asm__("s_096a5938");

CIOControllerPresCtrl::CIOControllerPresCtrl()
{
    CHBTrace trace(&traceConstructor);
}

CIOControllerPresCtrl::~CIOControllerPresCtrl()
{
    CHBTrace trace(&traceDestructor);
    if (m_ipc.isOpen() && !m_ipc.close())
        trace.error(textCloseFailed);
    unsubscribe();
    m_thread.cancel();
}
