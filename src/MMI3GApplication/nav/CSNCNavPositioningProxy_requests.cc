/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CNavDevicePositioningCtrl.h"
#include "requestValue.h"

struct CSNCNavPositioningParameters {
    CWgsPosition m_position;
    CMostHandle m_handle;
    int m_28[6];
    int m_direction;
};

struct CSNCNavPositioningMessage : public CHBRequestMessage {
    CSNCNavPositioningParameters m_parameters;
};

void CSNCNavPositioningProxy::searchPosition(const CMostHandle &handle, const int direction)
{
    CSNCNavPositioningMessage *message = createMessage(3);
    CSNCNavPositioningParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_direction = requestValue(direction);
    post(message);
}
