/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"
#include "CMmeAudioSource.h"

extern const CHBTraceInfo traceHdd __asm__("d_09cda760");
extern const char sHddState[] __asm__("s_094fd69c");

void CMmeHddClient::onAttribute(const CHddEvent &event)
{
    CHBTrace trace(&traceHdd);
    if (m_proxy && event.m_attribute == 0xc0000000) {
        int status;
        int state = m_proxy->hddState(status);
        if (status == 2) {
            trace.info(sHddState, state);
            m_state = state;
            m_devCtrl->onHddState();
        }
    }
}
