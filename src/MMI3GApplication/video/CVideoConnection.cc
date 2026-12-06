/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");
extern const char msgIsFeatureValidNoChannel[] __asm__("s_095166e0");

struct CVideoChannel {
    int isFeatureValid(unsigned char src, unsigned char sink, int feature) __asm__("FUN_0842e384");
};

class CVideoConnection {
public:
    int isFeatureValid(int feature) __asm__("FUN_08433420");

private:
    CVideoChannel *m_channel;
    unsigned char m_src;
    unsigned char m_sink;
};

int CVideoConnection::isFeatureValid(int feature)
{
    CHBTrace trace(&traceVideoConnection);
    int result = 0;
    if (m_channel)
        result = m_channel->isFeatureValid(m_src, m_sink, feature);
    else
        trace.error(msgIsFeatureValidNoChannel);
    return result;
}
