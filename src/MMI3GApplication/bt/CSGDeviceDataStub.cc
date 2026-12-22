/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CSGDeviceDataMessagenwEj=0x0807e738 _ZN20CSGDeviceDataMessageC1ERK10CHBProcessij=0x084cfd28 */
#include "CHBStub.h"

class CSGDeviceDataPayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }

private:
    int m_attribute0;
    int m_attribute2;
    int m_attribute1;
};

class CSGDeviceDataMessage : public CHBStubMessage {
public:
    CSGDeviceDataMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGDeviceDataPayload &payload() { return m_payload; }

private:
    CSGDeviceDataPayload m_payload;
    char m_responses[152];
};

class CSGDeviceDataStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_084cda78");
    void notifyAttribute(unsigned id) __asm__("FUN_084ce5a4");

    const int &attribute0() const { return m_attribute0; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute1() const { return m_attribute1; }

private:
    CSGDeviceDataMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_084cd648");

    int m_attribute0;
    int m_attribute2;
    int m_attribute1;
    int m_attributeState[3];
};

void CSGDeviceDataStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000007:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000008:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000009:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000a:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000b:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000c:
        kind = CHBStubMessage::RequestError;
        break;
    case 0:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 1:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 2:
        request = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 3:
        request = 0x80000003;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 4:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 5:
        request = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 7:
        request = 0x80000008;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 8:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 9:
        request = 0x8000000a;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 10:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGDeviceDataMessage(receiver, kind, id));
    }
}

void CSGDeviceDataStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDeviceDataMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDeviceDataMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDeviceDataMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    }
}
