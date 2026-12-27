/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CAKEKeyC1ERKtS1_=0x08436fb0 _ZN7CAKEKeyD1Ev=0x08436fc8 */
#include "CGDTCPDevCtrl.h"

extern const char s_triggerAKEQ[] __asm__("s_09518c34");
extern const char s_authenticateForContentKey[] __asm__("s_09518c54");

void CGDTCPDevCtrl::triggerAuthentication()
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(s_triggerAKEQ);
    int i;
    for (i = 0; i < m_contentKeys.count(); i++) {
        CAKEKey key(m_contentKeys.at(i).sourceFBlockKey(), m_contentKeys.at(i).sinkFBlockKey());
        if (m_authentications.find(key) == -1) {
            trace.info(s_authenticateForContentKey, key.m_source, key.m_sink);
            initAuthentication(key.m_sink >> 8, key.m_sink, key.m_source >> 8, key.m_source);
        }
    }
    for (i = 0; i < m_connections.count(); i++)
        initAuthentication(m_connections[i].sinkFBlock(), m_connections[i].sinkInstance(), m_connections[i].sourceFBlock(),
            m_connections[i].sourceInstance());
}
