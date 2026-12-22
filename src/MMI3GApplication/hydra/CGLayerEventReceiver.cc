/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN24CGLayerEventReceiverBaseC2Ev=0x080b5090 _ZN24CGLayerEventReceiverBaseD2Ev=0x080b502c _ZN20CGLayerEventReceiverC1Ev=0x080b50ac _ZN20CGLayerEventReceiverD1Ev=0x080b5074 _ZN20CGLayerEventReceiverD0Ev=0x080b5048 _ZTV20CGLayerEventReceiver=0x093de260 _ZN12CGLayerEventC1EP13CGHydraServer=0x080b5004 _ZN12CGLayerEventD1Ev=0x080b500c _ZdlPv=0x0807e414 */
#include "CGHydraEvents.h"
#include "CGHydraServer.h"
#include "CGnTrace.h"

CGLayerEventReceiver::CGLayerEventReceiver()
{
    CGnTraceNull trace;
}

CGLayerEventReceiver::~CGLayerEventReceiver()
{
    CGnTraceNull trace;
}

void CGLayerEventReceiver::processEvent(CGEvent<CGHydraServer *> *event)
{
    CGnTraceNull trace;
    event->m_data->updateLayers();
}

CGLayerEvent::CGLayerEvent(CGHydraServer *server) : m_server(server)
{
    CGnTraceNull trace;
}

CGLayerEvent::~CGLayerEvent()
{
    CGnTraceNull trace;
}
