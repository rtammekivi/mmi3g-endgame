/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSGMmeMessagenwEj=0x0807e738 _ZN13CSGMmeMessageC1ERK10CHBProcessij=0x08466bf0 memcpy=0x08049910 */
#include "CHBStub.h"

struct CMmeAttribute0 {
    CMmeAttribute0 &operator=(const CMmeAttribute0 &v) __asm__("FUN_08464d0c");
    char m_0[36];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CMmeResponse1Value5 {
    char m_0[28];
};

class CSGMmePayload {
public:
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute0(const CMmeAttribute0 &value) { m_attribute0 = value; }
    void setAttribute4(const int &value) { m_attribute4 = value; }
    void setAttribute2(const CHBString &value) { m_attribute2 = value; }
    void setAttribute3(const int &value) { m_attribute3 = value; }
    void setResponse1_0(const int &value) { m_response1_0 = value; }
    void setResponse4_1(const long long &value) { m_response4_1 = value; }
    void setResponse5_0(const int &value) { m_response5_0 = value; }
    void setResponse1_3(const int &value) { m_response1_3 = value; }
    void setResponse1_4(const int &value) { m_response1_4 = value; }
    void setResponse1_5(const CMmeResponse1Value5 &value) { m_response1_5 = value; }
    void setResponse0_0(const int &value) { m_response0_0 = value; }
    void setResponse0_1(const int &value) { m_response0_1 = value; }
    void setResponse0_2(const long long &value) { m_response0_2 = value; }
    void setResponse2_0(const long long &value) { m_response2_0 = value; }
    void setResponse4_0(const int &value) { m_response4_0 = value; }
    void setResponse4_2(const long long &value) { m_response4_2 = value; }
    void setResponse4_3(const int &value) { m_response4_3 = value; }
    void setResponse4_4(const int &value) { m_response4_4 = value; }
    void setResponse4_5(const int &value) { m_response4_5 = value; }

private:
    int m_attribute1;
    CMmeAttribute0 m_attribute0;
    int m_attribute4;
    CHBString m_attribute2;
    int m_attribute3;
    int m_response1_0;
    long long m_response4_1;
    int m_response5_0;
    int m_response1_3;
    int m_response1_4;
    CMmeResponse1Value5 m_response1_5;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    long long m_response2_0;
    int m_response4_0;
    long long m_response4_2;
    int m_response4_3;
    int m_response4_4;
    int m_response4_5;
};

class CSGMmeMessage : public CHBStubMessage {
public:
    CSGMmeMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGMmePayload &payload() { return m_payload; }

private:
    CSGMmePayload m_payload;
};

class CSGMmeStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_08464df0");
    void response5(const int &value) __asm__("FUN_08464f5c");
    void response4(const int &value0, const long long &value1, const long long &value2, const int &value3, const int &value4, const int &value5)
        __asm__("FUN_08464ff4");
    void response3(const int &value) __asm__("FUN_084650d0");
    void response2(const long long &value) __asm__("FUN_08465168");
    void response0(const int &value0, const int &value1, const long long &value2) __asm__("FUN_08465204");
    void response1(const int &value0, const long long &value1, const int &value2, const int &value3, const int &value4, const CMmeResponse1Value5 &value5)
        __asm__("FUN_084652b8");
    void notifyAttribute(unsigned id) __asm__("FUN_08465398");

    const int &attribute1() const { return m_attribute1; }
    const CMmeAttribute0 &attribute0() const { return m_attribute0; }
    const int &attribute4() const { return m_attribute4; }
    const CHBString &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }

private:
    CSGMmeMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08464b24");

    int m_attribute1;
    CMmeAttribute0 m_attribute0;
    int m_attribute4;
    CHBString m_attribute2;
    int m_attribute3;
    int m_attributeState[5];
};

void CSGMmeStub::sendError(unsigned id)
{
    unsigned clientId = id;
    int kind = 0;
    switch (id) {
    case 0xc0000001:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[4] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 6:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 13:
        clientId = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    }
    int client = findClient(clientId);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGMmeMessage(receiver, kind, id));
    }
}

void CSGMmeStub::response5(const int &value)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeMessage *msg = new CSGMmeMessage(receiver, CHBStubMessage::Response, 0x80000005);
        msg->payload().setResponse5_0(value);
        sendResponse(client, msg);
    }
}

void CSGMmeStub::response4(const int &value0, const long long &value1, const long long &value2, const int &value3, const int &value4, const int &value5)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeMessage *msg = new CSGMmeMessage(receiver, CHBStubMessage::Response, 0x80000004);
        msg->payload().setResponse4_0(value0);
        msg->payload().setResponse4_1(value1);
        msg->payload().setResponse4_2(value2);
        msg->payload().setResponse4_3(value3);
        msg->payload().setResponse4_4(value4);
        msg->payload().setResponse4_5(value5);
        sendResponse(client, msg);
    }
}

void CSGMmeStub::response3(const int &value)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeMessage *msg = new CSGMmeMessage(receiver, CHBStubMessage::Response, 0x80000003);
        msg->payload().setResponse5_0(value);
        sendResponse(client, msg);
    }
}

void CSGMmeStub::response2(const long long &value)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeMessage *msg = new CSGMmeMessage(receiver, CHBStubMessage::Response, 0x80000002);
        msg->payload().setResponse2_0(value);
        sendResponse(client, msg);
    }
}

void CSGMmeStub::response0(const int &value0, const int &value1, const long long &value2)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeMessage *msg = new CSGMmeMessage(receiver, CHBStubMessage::Response, 0x80000000);
        msg->payload().setResponse0_0(value0);
        msg->payload().setResponse0_1(value1);
        msg->payload().setResponse0_2(value2);
        sendResponse(client, msg);
    }
}

void CSGMmeStub::response1(const int &value0, const long long &value1, const int &value2, const int &value3, const int &value4, const CMmeResponse1Value5 &value5)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeMessage *msg = new CSGMmeMessage(receiver, CHBStubMessage::Response, 0x80000001);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse4_1(value1);
        msg->payload().setResponse5_0(value2);
        msg->payload().setResponse1_3(value3);
        msg->payload().setResponse1_4(value4);
        msg->payload().setResponse1_5(value5);
        sendResponse(client, msg);
    }
}

void CSGMmeStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000001:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    }
}
