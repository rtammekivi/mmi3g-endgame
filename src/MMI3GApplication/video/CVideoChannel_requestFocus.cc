/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CVideoChannel.h"

extern int videoFocusByPriority __asm__("d_095d00b8");
extern int videoRestoreFeatures __asm__("d_095d00b0");
extern const char msgRequestVideoFocus[] __asm__("s_09517c38");

void CVideoChannel::requestFocus(CVideoConnection *connection)
{
    CHBTrace trace(&traceVideoChannel);
    CVideoConnection *active = m_active;
    int hasActive = active != 0;
    int hasConnection = connection != 0;
    if (hasActive & hasConnection) {
        if (active != connection) {
            if (videoFocusByPriority) {
                unsigned char requested = connection->m_client;
                unsigned char current = active->m_client;
                trace.info(msgRequestVideoFocus, connection->m_source, connection->m_sink, requested, current);
                if (requested <= current) {
                    suspendActive();
                    activate(connection);
                } else {
                    queue(connection);
                }
            } else {
                deactivate(0);
                activate(connection);
            }
        } else {
            connection->focusGranted();
            int restore = 0;
            if (videoRestoreFeatures)
                restore = 1;
            applyFeatures(restore);
        }
    } else {
        activate(connection);
    }
}
