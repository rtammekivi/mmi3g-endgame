/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CNavSegmentListaSERKS_=0x081b03bc _ZN12CChannelListaSERKS_=0x08086194 __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceMapRouteDisplayCtrl.h"
#include "requestValue.h"

struct CSNCNavMapRouteDisplayParameters {
    CMostHandle m_handle;
    CNavSegmentList m_from;
    int m_count;
    int m_mode;
    unsigned char m_reverse;
    CChannelList m_channels;
    unsigned char m_last;
    CNavSegmentList m_to;
};

struct CSNCNavMapRouteDisplayMessage : public CHBRequestMessage {
    CSNCNavMapRouteDisplayParameters m_parameters;
};

void CSNCNavMapRouteDisplayProxy::requestSegments(const CMostHandle &handle, const CNavSegmentList &from, const int count, const int mode, const unsigned char reverse, const CChannelList &channels, const unsigned char last, const CNavSegmentList &to)
{
    CSNCNavMapRouteDisplayMessage *message = createMessage(0);
    CSNCNavMapRouteDisplayParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_from = from;
    parameters.m_count = requestValue(count);
    parameters.m_mode = requestValue(mode);
    parameters.m_reverse = requestValue(reverse);
    parameters.m_channels = channels;
    parameters.m_last = requestValue(last);
    parameters.m_to = to;
    post(message);
}
