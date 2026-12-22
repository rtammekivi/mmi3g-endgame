/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBStub.h"

class CSGTextToSpeechDevicePayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }

private:
    int m_attribute0;
    int m_attribute1;
};

class CSGTextToSpeechDeviceMessage : public CHBStubMessage {
public:
    CSGTextToSpeechDevicePayload &payload() { return m_payload; }

private:
    CSGTextToSpeechDevicePayload m_payload;
};

class CSGTextToSpeechDeviceStub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_0848e474");

    const int &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }

private:
    CSGTextToSpeechDeviceMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0848de48");

    int m_attribute0;
    int m_attribute1;
    int m_attributeState[2];
};

void CSGTextToSpeechDeviceStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTextToSpeechDeviceMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTextToSpeechDeviceMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    }
}
