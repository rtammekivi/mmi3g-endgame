/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceIntersectionZoomCtrl.h"
#include "requestValue.h"

struct CSNCNavIntersectionZoomParameters {
    CMostHandle m_handle;
    unsigned short m_session;
    unsigned char m_width;
    unsigned char m_height;
    int m_scale;
    CZoomFormat m_format;
};

struct CSNCNavIntersectionZoomMessage : public CHBRequestMessage {
    CSNCNavIntersectionZoomParameters m_parameters;
};

void CSNCNavIntersectionZoomProxy::requestZoom(const CMostHandle &handle, const unsigned short session, const unsigned char width, const unsigned char height, const int scale, const CZoomFormat &format)
{
    CSNCNavIntersectionZoomMessage *message = createMessage(1);
    CSNCNavIntersectionZoomParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_session = requestValue(session);
    parameters.m_width = requestValue(width);
    parameters.m_height = requestValue(height);
    parameters.m_scale = requestValue(scale);
    parameters.m_format = format;
    post(message);
}

void CSNCNavIntersectionZoomProxy::requestImage(const CMostHandle &handle, const unsigned short session, const unsigned char width, const unsigned char height, const int scale, const CZoomFormat &format)
{
    CSNCNavIntersectionZoomMessage *message = createMessage(2);
    CSNCNavIntersectionZoomParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_session = requestValue(session);
    parameters.m_width = requestValue(width);
    parameters.m_height = requestValue(height);
    parameters.m_scale = requestValue(scale);
    parameters.m_format = format;
    post(message);
}
