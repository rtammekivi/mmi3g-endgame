/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceRouteGuidanceCtrl.h"
#include "requestValue.h"

struct CSNCNavRouteGuidanceParameters {
    CMostHandle m_handle;
    unsigned short m_routeHandle;
    unsigned char m_count;
};

struct CSNCNavRouteGuidanceMessage : public CHBRequestMessage {
    CSNCNavRouteGuidanceParameters m_parameters;
};

void CSNCNavRouteGuidanceProxy::requestTurnList(const CMostHandle &handle, const unsigned short routeHandle, const unsigned char count)
{
    CSNCNavRouteGuidanceMessage *message = createMessage(2);
    CSNCNavRouteGuidanceParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_routeHandle = requestValue(routeHandle);
    parameters.m_count = requestValue(count);
    post(message);
}
