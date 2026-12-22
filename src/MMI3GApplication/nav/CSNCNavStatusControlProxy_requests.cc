/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceStatusControlCtrl.h"
#include "requestValue.h"

struct CSNCNavStatusControlParameters {
    CMostHandle m_handle;
    int m_12[11];
    unsigned short m_region;
    unsigned short m_version;
    CHBString m_code;
};

struct CSNCNavStatusControlMessage : public CHBRequestMessage {
    CSNCNavStatusControlParameters m_parameters;
};

void CSNCNavStatusControlProxy::activateDatabase(const CMostHandle &handle, const unsigned short region, const unsigned short version, const CHBString &code)
{
    CSNCNavStatusControlMessage *message = createMessage(9);
    CSNCNavStatusControlParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_region = requestValue(region);
    parameters.m_version = requestValue(version);
    parameters.m_code = code;
    post(message);
}
