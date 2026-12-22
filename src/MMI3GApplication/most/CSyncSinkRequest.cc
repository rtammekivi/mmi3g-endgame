/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSyncResourceRecordC2Ei=0x090453e8 _ZTV16CSyncSinkRequest=0x0997f1d8 _ZN16CSyncSinkRequestC1EtjjRK12CChannelListh=0x09036ff4 _ZN12CChannelListC1Ev=0x08085636 */
#include "CSyncSinkRequest.h"

CSyncSinkRequest::CSyncSinkRequest(unsigned short kind, unsigned sourceKey, unsigned sinkKey, const CChannelList &channels, unsigned char delay)
    : CSyncResourceRecord(kind)
{
    m_sourceKey = sourceKey;
    m_sinkKey = sinkKey;
    m_channels = channels;
    m_delay = delay;
}
