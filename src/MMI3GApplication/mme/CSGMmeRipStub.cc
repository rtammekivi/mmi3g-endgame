/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CSGMmeRipMessagenwEj=0x0807e738 _ZN16CSGMmeRipMessageC1ERK10CHBProcessij=0x0845d418 memcpy=0x08049910 */
#include "CHBStub.h"

struct CMmeRipAttribute0 {
    char m_0[52];
};

struct CMmeRipAttribute1 {
    CMmeRipAttribute1 &operator=(const CMmeRipAttribute1 &v) __asm__("FUN_0845ac78");
    char m_0[24];
};

struct CMmeRipAttribute5 {
    CMmeRipAttribute5 &operator=(const CMmeRipAttribute5 &v) __asm__("FUN_0845acb4");
    char m_0[8];
};

struct CMmeRipResponse0Value1 {
    char m_0[24];
};

struct CMmeRipResponse1Value2 {
    char m_0[32];
};

class CSGMmeRipPayload {
public:
    void setAttribute0(const CMmeRipAttribute0 &value) { m_attribute0 = value; }
    void setAttribute1(const CMmeRipAttribute1 &value) { m_attribute1 = value; }
    void setAttribute2(const long long &value) { m_attribute2 = value; }
    void setAttribute3(const int &value) { m_attribute3 = value; }
    void setAttribute4(const int &value) { m_attribute4 = value; }
    void setAttribute5(const CMmeRipAttribute5 &value) { m_attribute5 = value; }
    void setResponse0_0(const int &value) { m_response0_0 = value; }
    void setResponse0_1(const CMmeRipResponse0Value1 &value) { m_response0_1 = value; }
    void setResponse1_0(const int &value) { m_response1_0 = value; }
    void setResponse1_1(const int &value) { m_response1_1 = value; }
    void setResponse1_2(const CMmeRipResponse1Value2 &value) { m_response1_2 = value; }

private:
    CMmeRipAttribute0 m_attribute0;
    CMmeRipAttribute1 m_attribute1;
    long long m_attribute2;
    int m_attribute3;
    int m_attribute4;
    CMmeRipAttribute5 m_attribute5;
    int m_response0_0;
    CMmeRipResponse0Value1 m_response0_1;
    int m_response1_0;
    int m_response1_1;
    CMmeRipResponse1Value2 m_response1_2;
};

class CSGMmeRipMessage : public CHBStubMessage {
public:
    CSGMmeRipMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGMmeRipPayload &payload() { return m_payload; }

private:
    CSGMmeRipPayload m_payload;
    char m_unused[4];
};

class CSGMmeRipStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_0845b1f4");
    void response1(const int &value0, const int &value1, const CMmeRipResponse1Value2 &value2)
        __asm__("FUN_0845b3fc");
    void response0(const int &value0, const CMmeRipResponse0Value1 &value1) __asm__("FUN_0845b4bc");
    void notifyAttribute(unsigned id) __asm__("FUN_0845b56c");

    const CMmeRipAttribute0 &attribute0() const { return m_attribute0; }
    const CMmeRipAttribute1 &attribute1() const { return m_attribute1; }
    const long long &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const int &attribute4() const { return m_attribute4; }
    const CMmeRipAttribute5 &attribute5() const { return m_attribute5; }

private:
    CSGMmeRipMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0845b1b4");

    CMmeRipAttribute0 m_attribute0;
    CMmeRipAttribute1 m_attribute1;
    long long m_attribute2;
    int m_attribute3;
    int m_attribute4;
    CMmeRipAttribute5 m_attribute5;
    int m_attributeState[6];
};

void CSGMmeRipStub::sendError(unsigned id)
{
    unsigned clientId = id;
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
    case 0xc0000002:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_attributeState[4] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000005:
        m_attributeState[5] = 1;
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
    case 20:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(clientId);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGMmeRipMessage(receiver, kind, id));
    }
}

void CSGMmeRipStub::response1(const int &value0, const int &value1, const CMmeRipResponse1Value2 &value2)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeRipMessage *msg = new CSGMmeRipMessage(receiver, CHBStubMessage::Response, 0x80000001);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse1_2(value2);
        sendResponse(client, msg);
    }
}

void CSGMmeRipStub::response0(const int &value0, const CMmeRipResponse0Value1 &value1)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeRipMessage *msg = new CSGMmeRipMessage(receiver, CHBStubMessage::Response, 0x80000000);
        msg->payload().setResponse0_0(value0);
        msg->payload().setResponse0_1(value1);
        sendResponse(client, msg);
    }
}

void CSGMmeRipStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeRipMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeRipMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeRipMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeRipMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeRipMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeRipMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    }
}
