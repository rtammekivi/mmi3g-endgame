/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN28CSGObjectAccessDeviceMessagenwEj=0x0807e738 _ZN28CSGObjectAccessDeviceMessageC1ERK10CHBProcessij=0x084c9e18 */
#include "CHBStub.h"

class CSGObjectAccessDevicePayload {
public:
    void setResult(const int &value) { m_result = value; }
    void setCount(const int &value) { m_count = value; }

private:
    int m_attribute;
    int m_result;
    char m_8[56];
    int m_count;
};

class CSGObjectAccessDeviceMessage : public CHBStubMessage {
public:
    CSGObjectAccessDeviceMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGObjectAccessDevicePayload &payload() { return m_payload; }

private:
    CSGObjectAccessDevicePayload m_payload;
    char m_124[208];
};

class CSGObjectAccessDeviceStub : public CHBStub {
public:
    void respondCount(const int &result, const int &count) __asm__("FUN_084c7b54");
};

void CSGObjectAccessDeviceStub::respondCount(const int &result, const int &count)
{
    int client = findClient(0x80000011);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGObjectAccessDeviceMessage *msg = new CSGObjectAccessDeviceMessage(receiver, CHBStubMessage::Response, 0x80000011);
        msg->payload().setResult(result);
        msg->payload().setCount(count);
        sendResponse(client, msg);
    }
}
