/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGDTCPDevCtrl.h"

extern const char msgCipherState[] __asm__("s_09518770");

void CGDTCPDevCtrl::repDTCPCipherState(unsigned char sinkFBlock, unsigned char sinkInstance, unsigned char sinkPlug)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    unsigned sink = sinkFBlock << 24 | sinkInstance << 16 | sinkPlug;
    unsigned char sourceFBlock = 0xff;
    unsigned char sourceInstance = 0xff;
    for (int i = 0; i < m_contentKeys.count() && sourceFBlock == 0xff; i++) {
        if (sink == m_contentKeys.at(i).m_sink) {
            sourceFBlock = m_contentKeys.at(i).m_source >> 24;
            sourceInstance = m_contentKeys.at(i).m_source >> 16;
        }
    }
    trace.info(msgCipherState, sourceFBlock, sourceInstance, sinkFBlock, sinkInstance, sinkPlug);
}
