/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGSM.h"

extern const char s_callValueDetailGetWithLdHandle[] __asm__("s_09848540");
extern const char s_receivedLocationDescriptor[] __asm__("s_0984856c");
extern const CHBTraceInfo traceBaseCommandsCGNavDevDetailGetCommand __asm__("d_09d0f7ac");

void CGNavDevDetailGet::execute(CGNavDevMachine *machine)
{
    CHBTrace trace(&traceBaseCommandsCGNavDevDetailGetCommand);
    if (trace.isEnabled(64))
        trace.debug(s_callValueDetailGetWithLdHandle, m_location.toString().c_str(), m_requestHandle);
    m_machine = machine;
    if (m_machine) {
        m_machine->observe(0x456, 1);
        CNavTripStart start;
        start = navTripStart(start, m_location);
        m_machine->controller()->notifications().getDetail(start);
    }
}

int CGNavDevDetailGet::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceBaseCommandsCGNavDevDetailGetCommand);
    CNavTripStart start;
    if (m_machine) {
        m_machine->controller()->device().lists().detail(message.data()->m_senderHandle, start, 1);
        m_result = navLocation(m_result, start);
        m_machine = 0;
    }
    if (trace.isEnabled(64))
        trace.debug(s_receivedLocationDescriptor, m_result.toString().c_str());
    notify();
    return 1;
}
