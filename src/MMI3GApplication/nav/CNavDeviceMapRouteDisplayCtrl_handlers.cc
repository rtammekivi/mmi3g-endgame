/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN29CNavDeviceMapRouteDisplayCtrl12processEventERK10CMostEvent=0x081c8260 _ZN29CNavDeviceMapRouteDisplayCtrl8onUpdateERK14SNCUpdateEvent=0x081c7da0 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 _ZN15CNavSegmentListC1Ev=0x081b030c _ZN15CNavSegmentListD1Ev=0x081b0388 _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListD1Ev=0x0808588c */
#include "CNavDeviceMapRouteDisplayCtrl.h"

extern const CHBTraceInfo sendErrorTrace __asm__("d_09a76074");
extern const CHBTraceInfo onCommandTrace __asm__("d_09a76080");
extern const CHBTraceInfo processEventTrace __asm__("d_09a7608c");
extern const char sendErrorText[] __asm__("s_0940da64");
extern const char unexpectedUpdateId[] __asm__("s_0940da98");
extern const char unexpectedStartAck[] __asm__("s_0940db10");
extern const char unexpectedReason[] __asm__("s_0940db68");

void CNavDeviceMapRouteDisplayCtrl::handleSegments()
{
    CMostHandle handle = m_proxy->m_handle;
    CHBLogdevStream &stream = m_proxy->m_segments;
    stream.rewind();
    unsigned char last = 0;
    stream.readByte(last);
    int size = stream.size();
    const unsigned char *data = stream.data();
    size = size - 1;
    CHBLogdevStream segments(size);
    if ((size > 0) & (data != 0) && size <= 0xffff)
        segments.write(data + 1, size);
    m_device.responseMRD_Segments(handle, last, segments);
}

void CNavDeviceMapRouteDisplayCtrl::handleSendMOSTError()
{
    CHBTrace trace(&sendErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    if (id == 0x80000000) {
        CHBLogdevStream data(4);
        if (info)
            data.appendByte(info);
        m_fblock->mapRouteSegments().sendError(handle, code, data);
    }
    trace.info(sendErrorText, m_proxy->errorId(), code, info);
}

void CNavDeviceMapRouteDisplayCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0x80000000:
        handleSegments();
        break;
    case 0x80000001:
        handleSendMOSTError();
        break;
    case 0xc0000000:
        updateSegmentChanged();
        break;
    }
}

inline void request(CSNCNavMapRouteDisplayProxy *proxy, const CMostHandle &handle, const CNavSegmentList &from, int count, int mode, unsigned char reverse, const CChannelList &channels, unsigned char last, const CNavSegmentList &to)
{
    proxy->requestSegments(handle, from, count, mode, reverse, channels, last, to);
}

void CNavDeviceMapRouteDisplayCtrl::getSegments(const CMostHandle &handle)
{
    CNavSegmentList from;
    int count = 0;
    int mode = 0;
    int reverse = 0;
    CChannelList channels(16);
    int last = 0;
    CNavSegmentList to;
    if (m_device.requestSegments(handle, from, count, mode, reverse, channels, last, to))
        request(m_proxy, handle, from, count, mode, reverse, channels, last, to);
}

void CNavDeviceMapRouteDisplayCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    if (event.m_message.m_opType == 11) {
        if (event.m_message.m_functionId == 0xf7a)
            getSegments(handle);
        else
            trace.info(unexpectedStartAck, event.m_message.m_functionId);
    }
}

void CNavDeviceMapRouteDisplayCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    switch (event.m_message.m_opType) {
    case 12:
        onConnected();
        break;
    case 13:
        onDisconnected();
        break;
    case 0:
    case 1:
    case 2:
    case 8:
    case 11:
        onCommand(event);
        break;
    default:
        trace.error(unexpectedReason);
        break;
    case 14:
        break;
    }
}
