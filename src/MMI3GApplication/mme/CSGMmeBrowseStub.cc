/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSGMmeBrowseMessagenwEj=0x0807e738 _ZN19CSGMmeBrowseMessageC1ERK10CHBProcessij=0x0845f4d4 */
#include "CHBStub.h"

class CSGMmeBrowsePayload {
public:
    void setAttribute0(const long long &value) { m_attribute0 = value; }
    void setAttribute1(const long long &value) { m_attribute1 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setResponse0_0(const int &value) { m_response0_0 = value; }
    void setResponse0_1(const int &value) { m_response0_1 = value; }
    void setResponse0_2(const long long &value) { m_response0_2 = value; }
    void setResponse1_0(const int &value) { m_response1_0 = value; }
    void setResponse1_1(const long long &value) { m_response1_1 = value; }

private:
    long long m_attribute0;
    long long m_attribute1;
    int m_attribute2;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
};

class CSGMmeBrowseMessage : public CHBStubMessage {
public:
    CSGMmeBrowseMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGMmeBrowsePayload &payload() { return m_payload; }

private:
    CSGMmeBrowsePayload m_payload;
};

class CSGMmeBrowseStub : public CHBStub {
public:
    void response1(const int &value0, const long long &value1) __asm__("FUN_0845e448");
    void response0(const int &value0, const int &value1, const long long &value2) __asm__("FUN_0845e4ec");
    void notifyAttribute(unsigned id) __asm__("FUN_0845e59c");
    void sendError(unsigned id) __asm__("FUN_0845e2fc");

    const long long &attribute0() const { return m_attribute0; }
    const long long &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }

private:
    CSGMmeBrowseMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0845e2bc");

    long long m_attribute0;
    long long m_attribute1;
    int m_attribute2;
    int m_attributeState[3];
};

void CSGMmeBrowseStub::response1(const int &value0, const long long &value1)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeBrowseMessage *msg = new CSGMmeBrowseMessage(receiver, CHBStubMessage::Response, 0x80000001);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        sendResponse(client, msg);
    }
}

void CSGMmeBrowseStub::response0(const int &value0, const int &value1, const long long &value2)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeBrowseMessage *msg = new CSGMmeBrowseMessage(receiver, CHBStubMessage::Response, 0x80000000);
        msg->payload().setResponse0_0(value0);
        msg->payload().setResponse0_1(value1);
        msg->payload().setResponse0_2(value2);
        sendResponse(client, msg);
    }
}

void CSGMmeBrowseStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeBrowseMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeBrowseMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeBrowseMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    }
}

void CSGMmeBrowseStub::sendError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0xc0000000:
        kind = CHBStubMessage::AttributeError;
        m_attributeState[0] = 1;
        break;
    case 0xc0000001:
        kind = CHBStubMessage::AttributeError;
        m_attributeState[1] = 1;
        break;
    case 0xc0000002:
        kind = CHBStubMessage::AttributeError;
        m_attributeState[2] = 1;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    }
    int client = findClient(id);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGMmeBrowseMessage(receiver, kind, id));
    }
}
