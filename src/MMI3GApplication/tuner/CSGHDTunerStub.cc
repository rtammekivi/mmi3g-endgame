/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBStub.h"

struct CHDTunerAttribute1 {
    CHDTunerAttribute1 &operator=(const CHDTunerAttribute1 &v) __asm__("FUN_08f6c77c");
    char m_0[28];
};

class CSGHDTunerPayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute1(const CHDTunerAttribute1 &value) { m_attribute1 = value; }

private:
    int m_attribute0;
    CHDTunerAttribute1 m_attribute1;
};

class CSGHDTunerMessage : public CHBStubMessage {
public:
    CSGHDTunerPayload &payload() { return m_payload; }

private:
    CSGHDTunerPayload m_payload;
};

class CSGHDTunerStub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_08443140");

    const int &attribute0() const { return m_attribute0; }
    const CHDTunerAttribute1 &attribute1() const { return m_attribute1; }

private:
    CSGHDTunerMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08443100");

    int m_attribute0;
    CHDTunerAttribute1 m_attribute1;
    int m_attributeState[2];
};

void CSGHDTunerStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGHDTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGHDTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    }
}
