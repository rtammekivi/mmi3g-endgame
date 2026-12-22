/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CSGDriveMessagenwEj=0x0807e738 _ZN15CSGDriveMessageC1ERK10CHBProcessij=0x0844d9f4 */
#include "CHBStub.h"

struct CDriveAttribute3 {
    CDriveAttribute3 &operator=(const CDriveAttribute3 &v) __asm__("FUN_08f6fce8");
    char m_0[44];
};

struct CDriveAttribute2 {
    CDriveAttribute2 &operator=(const CDriveAttribute2 &v) __asm__("FUN_08f6ff7c");
    char m_0[12];
};

struct CDriveAttribute4 {
    CDriveAttribute4 &operator=(const CDriveAttribute4 &v) __asm__("FUN_0844bb40");
    char m_0[16];
};

struct CDriveAttribute1 {
    CDriveAttribute1 &operator=(const CDriveAttribute1 &v) __asm__("FUN_08f6f92c");
    char m_0[12];
};

struct CDriveAttribute0 {
    CDriveAttribute0 &operator=(const CDriveAttribute0 &v) __asm__("FUN_08f700b8");
    char m_0[12];
};

struct CDriveAttribute5 {
    CDriveAttribute5 &operator=(const CDriveAttribute5 &v) __asm__("FUN_0844c22c");
    char m_0[16];
};

class CSGDrivePayload {
public:
    void setAttribute3(const CDriveAttribute3 &value) { m_attribute3 = value; }
    void setAttribute2(const CDriveAttribute2 &value) { m_attribute2 = value; }
    void setAttribute4(const CDriveAttribute4 &value) { m_attribute4 = value; }
    void setAttribute1(const CDriveAttribute1 &value) { m_attribute1 = value; }
    void setAttribute0(const CDriveAttribute0 &value) { m_attribute0 = value; }
    void setAttribute5(const CDriveAttribute5 &value) { m_attribute5 = value; }
    void setAttribute6(const int &value) { m_attribute6 = value; }

private:
    CDriveAttribute3 m_attribute3;
    CDriveAttribute2 m_attribute2;
    CDriveAttribute4 m_attribute4;
    CDriveAttribute1 m_attribute1;
    CDriveAttribute0 m_attribute0;
    CDriveAttribute5 m_attribute5;
    int m_attribute6;
};

class CSGDriveMessage : public CHBStubMessage {
public:
    CSGDriveMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGDrivePayload &payload() { return m_payload; }

private:
    CSGDrivePayload m_payload;
    char m_unused[12];
};

class CSGDriveStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_0844bc4c");
    void notifyAttribute(unsigned id) __asm__("FUN_0844c26c");

    const CDriveAttribute3 &attribute3() const { return m_attribute3; }
    const CDriveAttribute2 &attribute2() const { return m_attribute2; }
    const CDriveAttribute4 &attribute4() const { return m_attribute4; }
    const CDriveAttribute1 &attribute1() const { return m_attribute1; }
    const CDriveAttribute0 &attribute0() const { return m_attribute0; }
    const CDriveAttribute5 &attribute5() const { return m_attribute5; }
    const int &attribute6() const { return m_attribute6; }

private:
    CSGDriveMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0844b724");

    CDriveAttribute3 m_attribute3;
    CDriveAttribute2 m_attribute2;
    CDriveAttribute4 m_attribute4;
    CDriveAttribute1 m_attribute1;
    CDriveAttribute0 m_attribute0;
    CDriveAttribute5 m_attribute5;
    int m_attribute6;
    int m_attributeState[7];
};

void CSGDriveStub::sendError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0xc0000003:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_attributeState[4] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000005:
        m_attributeState[5] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000006:
        m_attributeState[6] = 1;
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
    }
    int client = findClient(id);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGDriveMessage(receiver, kind, id));
    }
}

void CSGDriveStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000003:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGDriveMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    }
}
