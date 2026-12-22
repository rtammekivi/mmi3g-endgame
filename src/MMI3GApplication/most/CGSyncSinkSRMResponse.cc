/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncSinkSRM.h"

extern const char connectUnexpectedText[] __asm__("d_0997f3f4");
extern const char connectNotFoundText[] __asm__("d_0997f434");
extern const char disconnectUnexpectedText[] __asm__("d_0997f474");
extern const char disconnectNotFoundText[] __asm__("d_0997f4bc");

void CGSyncSinkSRM::handleConnRes(unsigned address, unsigned sink, int success)
{
    CHBTrace trace(&syncSinkInfo);
    int index = m_64.indexOf(makeSinkKey(address, sink));
    if (index != -1) {
        CSyncSinkState *entry = m_64.at(index).m_sink;
        if (entry->m_12) {
            if (entry->m_12->state() == 8 || entry->m_12->state() == 9)
                allocated((CSyncJob *)entry->m_4, 5);
            else
                allocated((CSyncJob *)entry->m_4, success ? 0 : 2);
            entry->m_12 = 0;
        } else {
            trace.warning(connectUnexpectedText, address, sink);
        }
    } else {
        trace.error(connectNotFoundText, address);
    }
}

void CGSyncSinkSRM::handleDisconnRes(unsigned address, unsigned sink, int success)
{
    CHBTrace trace(&syncSinkInfo);
    int index = m_64.indexOf(makeSinkKey(address, sink));
    if (index != -1) {
        CSyncSinkState *entry = m_64.at(index).m_sink;
        if (entry->m_16) {
            if (success) {
                deallocated((CSyncJob *)entry->m_4, 0);
                entry->m_4 = 0;
                entry->m_16 = 0;
            } else {
                deallocated((CSyncJob *)entry->m_4, 2);
            }
        } else {
            trace.warning(disconnectUnexpectedText, address, sink);
        }
    } else {
        trace.error(disconnectNotFoundText, address);
    }
}
