/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN27CGResourceEventReceiverBaseC2Ev=0x080b3e68 _ZN27CGResourceEventReceiverBaseD2Ev=0x080b3e04 _ZN23CGResourceEventReceiverC1Ev=0x080b3e84 _ZN23CGResourceEventReceiverD1Ev=0x080b3e4c _ZN23CGResourceEventReceiverD0Ev=0x080b3e20 _ZTV23CGResourceEventReceiver=0x093ddb34 _ZN15CGResourceEventC1EP13CGHydraServer=0x080b3dde _ZN15CGResourceEventD1Ev=0x080b3de6 _ZdlPv=0x0807e414 */
#include "CGHydraEvents.h"
#include "CGHydraServer.h"
#include "CGnTrace.h"

CGResourceEventReceiver::CGResourceEventReceiver()
{
    CGnTraceNull trace;
}

CGResourceEventReceiver::~CGResourceEventReceiver()
{
    CGnTraceNull trace;
}

void CGResourceEventReceiver::processEvent(CGEvent<CGHydraServer *> *event)
{
    CGnTraceNull trace;
    event->m_data->startResourceCheckTimer();
}

CGResourceEvent::CGResourceEvent(CGHydraServer *server) : m_server(server)
{
    CGnTraceNull trace;
}

CGResourceEvent::~CGResourceEvent()
{
    CGnTraceNull trace;
}
