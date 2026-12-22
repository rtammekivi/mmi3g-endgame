/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBRequestProxy.h"
#include "CHBString.h"

struct CSGDeviceDataRequestData {
    char m_0[36];
    int m_serviceType;
    CHBString m_userId;
    CHBString m_pin;
};

struct CSGDeviceDataRequestMessage : public CHBRequestMessage {
    CSGDeviceDataRequestData &data() { return m_data; }

    CSGDeviceDataRequestData m_data;
};

class CSGDeviceDataProxyRequests : public CHBRequestProxy {
public:
    int requestAuthenticate(const void *owner, const int &serviceType, const CHBString &userId, const CHBString &pin)
        __asm__("FUN_084cedc0");

private:
    CSGDeviceDataRequestMessage *createMessage(int kind) __asm__("FUN_084cebc0");
};

int CSGDeviceDataProxyRequests::requestAuthenticate(const void *owner, const int &serviceType,
                                                    const CHBString &userId, const CHBString &pin)
{
    attach(0x8000000b, ++m_sequence, owner);
    CSGDeviceDataRequestMessage *message = createMessage(10);
    message->data().m_serviceType = serviceType;
    message->data().m_userId = userId;
    message->data().m_pin = pin;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}
