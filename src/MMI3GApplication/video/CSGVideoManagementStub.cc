/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CSGVideoManagementMessagenwEj=0x0807e738 _ZN25CSGVideoManagementMessageC1ERK10CHBProcessij=0x0847edbc */
#include "CHBStub.h"

struct CVideoManagementAttribute1 {
    CVideoManagementAttribute1 &operator=(const CVideoManagementAttribute1 &v) __asm__("FUN_0847d2a0");
    char m_0[16];
};

class CSGVideoManagementPayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute1(const CVideoManagementAttribute1 &value) { m_attribute1 = value; }
    void setResponse1_0(const unsigned char &value) { m_response1_0 = value; }
    void setResponse1_1(const unsigned char &value) { m_response1_1 = value; }
    void setResponse2_2(const int &value) { m_response2_2 = value; }
    void setResponse3_5(const int &value) { m_response3_5 = value; }
    void setResponse0_2(const int &value) { m_response0_2 = value; }
    void setResponse3_2(const int &value) { m_response3_2 = value; }
    void setResponse3_3(const int &value) { m_response3_3 = value; }
    void setResponse3_4(const int &value) { m_response3_4 = value; }
    void setResponse1_2(const int &value) { m_response1_2 = value; }

private:
    int m_attribute0;
    CVideoManagementAttribute1 m_attribute1;
    unsigned char m_response1_0;
    unsigned char m_response1_1;
    char m_pad22[2];
    int m_response2_2;
    int m_response3_5;
    int m_response0_2;
    int m_response3_2;
    int m_response3_3;
    int m_response3_4;
    int m_response1_2;
};

class CSGVideoManagementMessage : public CHBStubMessage {
public:
    CSGVideoManagementMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGVideoManagementPayload &payload() { return m_payload; }

private:
    CSGVideoManagementPayload m_payload;
};

class CSGVideoManagementStub : public CHBStub {
public:
    void response1(const unsigned char &value0, const unsigned char &value1, const int &value2)
        __asm__("FUN_0847d380");
    void response3(const unsigned char &value0, const unsigned char &value1, const int &value2, const int &value3, const int &value4, const int &value5)
        __asm__("FUN_0847d434");
    void response4(const unsigned char &value0, const unsigned char &value1, const int &value2)
        __asm__("FUN_0847d508");
    void response0(const unsigned char &value0, const unsigned char &value1, const int &value2, const int &value3)
        __asm__("FUN_0847d5bc");
    void response2(const unsigned char &value0, const unsigned char &value1, const int &value2, const int &value3)
        __asm__("FUN_0847d67c");
    void notifyAttribute(unsigned id) __asm__("FUN_0847d73c");

    const int &attribute0() const { return m_attribute0; }
    const CVideoManagementAttribute1 &attribute1() const { return m_attribute1; }

private:
    CSGVideoManagementMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0847d100");

    int m_attribute0;
    CVideoManagementAttribute1 m_attribute1;
    int m_attributeState[2];
};

void CSGVideoManagementStub::response1(const unsigned char &value0, const unsigned char &value1, const int &value2)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGVideoManagementMessage *msg = new CSGVideoManagementMessage(receiver, CHBStubMessage::Response, 0x80000001);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse1_2(value2);
        sendResponse(client, msg);
    }
}

void CSGVideoManagementStub::response3(const unsigned char &value0, const unsigned char &value1, const int &value2, const int &value3, const int &value4, const int &value5)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGVideoManagementMessage *msg = new CSGVideoManagementMessage(receiver, CHBStubMessage::Response, 0x80000003);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse3_2(value2);
        msg->payload().setResponse3_3(value3);
        msg->payload().setResponse3_4(value4);
        msg->payload().setResponse3_5(value5);
        sendResponse(client, msg);
    }
}

void CSGVideoManagementStub::response4(const unsigned char &value0, const unsigned char &value1, const int &value2)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGVideoManagementMessage *msg = new CSGVideoManagementMessage(receiver, CHBStubMessage::Response, 0x80000004);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse3_5(value2);
        sendResponse(client, msg);
    }
}

void CSGVideoManagementStub::response0(const unsigned char &value0, const unsigned char &value1, const int &value2, const int &value3)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGVideoManagementMessage *msg = new CSGVideoManagementMessage(receiver, CHBStubMessage::Response, 0x80000000);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse0_2(value2);
        msg->payload().setResponse3_5(value3);
        sendResponse(client, msg);
    }
}

void CSGVideoManagementStub::response2(const unsigned char &value0, const unsigned char &value1, const int &value2, const int &value3)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGVideoManagementMessage *msg = new CSGVideoManagementMessage(receiver, CHBStubMessage::Response, 0x80000002);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse2_2(value2);
        msg->payload().setResponse3_5(value3);
        sendResponse(client, msg);
    }
}

void CSGVideoManagementStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGVideoManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGVideoManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    }
}
