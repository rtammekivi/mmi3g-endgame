/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CSGBTTelephonyMessagenwEj=0x0807e738 _ZN21CSGBTTelephonyMessageC1ERK10CHBProcessij=0x0846b35c */
#include "CHBStub.h"

struct CBTTelephonyAttribute2 {
    CBTTelephonyAttribute2 &operator=(const CBTTelephonyAttribute2 &v) __asm__("FUN_080b1208");
    char m_0[16];
};

class CSGBTTelephonyPayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute3(const int &value) { m_attribute3 = value; }
    void setAttribute2(const CBTTelephonyAttribute2 &value) { m_attribute2 = value; }

private:
    int m_attribute0;
    int m_attribute1;
    int m_attribute3;
    CBTTelephonyAttribute2 m_attribute2;
};

class CSGBTTelephonyMessage : public CHBStubMessage {
public:
    CSGBTTelephonyMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGBTTelephonyPayload &payload() { return m_payload; }

private:
    CSGBTTelephonyPayload m_payload;
};

class CSGBTTelephonyStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_0846abd4");
    void notifyAttribute(unsigned id) __asm__("FUN_0846aca4");

    const int &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute3() const { return m_attribute3; }
    const CBTTelephonyAttribute2 &attribute2() const { return m_attribute2; }

private:
    CSGBTTelephonyMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0846aab8");

    int m_attribute0;
    int m_attribute1;
    int m_attribute3;
    CBTTelephonyAttribute2 m_attribute2;
    int m_attributeState[4];
};

void CSGBTTelephonyStub::sendError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    }
    int client = findClient(id);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGBTTelephonyMessage(receiver, kind, id));
    }
}

void CSGBTTelephonyStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBTTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBTTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBTTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBTTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    }
}
