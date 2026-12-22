/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGHydraInterfaceProxy.h"

void CGHydraInterfaceProxy::requestSetPositionUpdateFrequency(int frequency)
{
    CGHydraRequestMessage *message = createRequest(6);
    CGHydraRequestData &data = message->m_data;
    data.m_updateFrequency = frequency;
    send(message);
}

void CGHydraInterfaceProxy::requestSetPreferredScale(int scale)
{
    CGHydraRequestMessage *message = createRequest(7);
    CGHydraRequestData &data = message->m_data;
    data.m_preferredScale = scale;
    send(message);
}
