/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListD1Ev=0x0808588c */
#include "CSDTPDevController.h"

void CSDTPDevController::requestSetFilterPSI(const CSDTPFilterRequest *const request)
{
    unsigned short channel = request->m_channel;
    CChannelList filter(32);
    filter.insert(0, 32, request->m_data);
    m_proxy->setFilterPSI(channel, filter);
}
