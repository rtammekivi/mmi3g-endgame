/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBStub.h"

class CSGTelephonyDeviceSMSPayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute4(const int &value) { m_attribute4 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setAttribute3(const int &value) { m_attribute3 = value; }

private:
    int m_attribute0;
    int m_attribute4;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
};

class CSGTelephonyDeviceSMSMessage : public CHBStubMessage {
public:
    CSGTelephonyDeviceSMSPayload &payload() { return m_payload; }

private:
    CSGTelephonyDeviceSMSPayload m_payload;
};

class CSGTelephonyDeviceSMSStub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_084d1c94");

    const int &attribute0() const { return m_attribute0; }
    const int &attribute4() const { return m_attribute4; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }

private:
    CSGTelephonyDeviceSMSMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_084d10cc");

    int m_attribute0;
    int m_attribute4;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    int m_attributeState[5];
};

void CSGTelephonyDeviceSMSStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDeviceSMSMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDeviceSMSMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDeviceSMSMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDeviceSMSMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDeviceSMSMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    }
}
