/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGGenLogDevCtrlC2EiP18CLogDevDiagnostics=0x0903d15c _ZTV15CGGenLogDevCtrl=0x099807fc _ZN18CLogDevEventClientC2Ev=0x080b44a4 _ZN19CLogDevEventHandlerC2Ev=0x08084be0 _ZN14CLogDevDataMapC1Ev=0x0903d144 _ZN15CSinkConnectionC1Ev=0x0903be5c _ZN19CLogDevStateClientsC1Ev=0x09038b34 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGGenLogDevCtrl.h"

extern const char createdText[] __asm__("d_09981100");

CGGenLogDevCtrl::CGGenLogDevCtrl(int address, CLogDevDiagnostics *diagnostics)
    : m_state(0), m_pending(PENDING_NONE), m_address(address), m_device(findLogDev(address, self(), 0)),
      m_diagnostics(diagnostics), m_retries(0), m_source(0), m_instance(0), m_net(0), m_client(0),
      m_connectPending(PENDING_NONE), m_sink(0), m_connectClient(0), m_connect(connectMethod(m_device)),
      m_disconnect(disconnectMethod(m_device))
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(createdText, m_address);
    m_connect->addListener(this);
    m_disconnect->addListener(this);
}
