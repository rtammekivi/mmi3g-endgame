/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CSGMmeDVDMessagenwEj=0x0807e738 _ZN16CSGMmeDVDMessageC1ERK10CHBProcessij=0x08459ecc memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBStub.h"

struct CMmeDVDAttribute13 {
    CMmeDVDAttribute13 &operator=(const CMmeDVDAttribute13 &v) __asm__("FUN_084572c4");
    char m_0[24];
};

struct CMmeDVDAttribute2 {
    char m_0[24];
};

struct CMmeDVDAttribute4 {
    CMmeDVDAttribute4 &operator=(const CMmeDVDAttribute4 &v) __asm__("FUN_08457a74");
    char m_0[36];
};

struct CMmeDVDAttribute0 {
    int m_0[3];
};

struct CMmeDVDAttribute5 {
    CMmeDVDAttribute5 &operator=(const CMmeDVDAttribute5 &v) __asm__("FUN_08457b7c");
    char m_0[24];
};

struct CMmeDVDAttribute8 {
    char m_0[6];
};

class CSGMmeDVDPayload {
public:
    void setAttribute3(const int &value) { m_attribute3 = value; }
    void setAttribute13(const CMmeDVDAttribute13 &value) { m_attribute13 = value; }
    void setAttribute2(const CMmeDVDAttribute2 &value) { m_attribute2 = value; }
    void setAttribute4(const CMmeDVDAttribute4 &value) { m_attribute4 = value; }
    void setAttribute0(const CMmeDVDAttribute0 &value) { m_attribute0 = value; }
    void setAttribute5(const CMmeDVDAttribute5 &value) { m_attribute5 = value; }
    void setAttribute9(const unsigned short &value) { m_attribute9 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute6(const int &value) { m_attribute6 = value; }
    void setAttribute11(const unsigned short &value) { m_attribute11 = value; }
    void setAttribute8(const CMmeDVDAttribute8 &value) { m_attribute8 = value; }
    void setAttribute7(const int &value) { m_attribute7 = value; }
    void setAttribute10(const int &value) { m_attribute10 = value; }
    void setAttribute12(const int &value) { m_attribute12 = value; }
    void setResponse0_0(const int &value) { m_response0_0 = value; }
    void setResponse0_1(const int &value) { m_response0_1 = value; }
    void setResponse0_2(const long long &value) { m_response0_2 = value; }
    void setResponse1_0(const int &value) { m_response1_0 = value; }
    void setResponse1_1(const long long &value) { m_response1_1 = value; }

private:
    int m_attribute3;
    CMmeDVDAttribute13 m_attribute13;
    CMmeDVDAttribute2 m_attribute2;
    CMmeDVDAttribute4 m_attribute4;
    CMmeDVDAttribute0 m_attribute0;
    CMmeDVDAttribute5 m_attribute5;
    unsigned short m_attribute9;
    char m_pad126[2];
    int m_attribute1;
    int m_attribute6;
    unsigned short m_attribute11;
    char m_pad138[2];
    CMmeDVDAttribute8 m_attribute8;
    char m_pad146[2];
    int m_attribute7;
    int m_attribute10;
    int m_attribute12;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
};

class CSGMmeDVDMessage : public CHBStubMessage {
public:
    CSGMmeDVDMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGMmeDVDPayload &payload() { return m_payload; }

private:
    CSGMmeDVDPayload m_payload;
    char m_unused[4];
};

class CSGMmeDVDStub : public CHBStub {
public:
    void response1(const int &value0, const long long &value1) __asm__("FUN_08457eb0");
    void response0(const int &value0, const int &value1, const long long &value2) __asm__("FUN_08457f58");
    void notifyAttribute(unsigned id) __asm__("FUN_0845800c");

    const int &attribute3() const { return m_attribute3; }
    const CMmeDVDAttribute13 &attribute13() const { return m_attribute13; }
    const CMmeDVDAttribute2 &attribute2() const { return m_attribute2; }
    const CMmeDVDAttribute4 &attribute4() const { return m_attribute4; }
    const CMmeDVDAttribute0 &attribute0() const { return m_attribute0; }
    const CMmeDVDAttribute5 &attribute5() const { return m_attribute5; }
    const unsigned short &attribute9() const { return m_attribute9; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute6() const { return m_attribute6; }
    const unsigned short &attribute11() const { return m_attribute11; }
    const CMmeDVDAttribute8 &attribute8() const { return m_attribute8; }
    const int &attribute7() const { return m_attribute7; }
    const int &attribute10() const { return m_attribute10; }
    const int &attribute12() const { return m_attribute12; }

private:
    CSGMmeDVDMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0845764c");

    int m_attribute3;
    CMmeDVDAttribute13 m_attribute13;
    CMmeDVDAttribute2 m_attribute2;
    CMmeDVDAttribute4 m_attribute4;
    CMmeDVDAttribute0 m_attribute0;
    CMmeDVDAttribute5 m_attribute5;
    unsigned short m_attribute9;
    char m_pad234[2];
    int m_attribute1;
    int m_attribute6;
    unsigned short m_attribute11;
    char m_pad246[2];
    CMmeDVDAttribute8 m_attribute8;
    char m_pad254[2];
    int m_attribute7;
    int m_attribute10;
    int m_attribute12;
    int m_attributeState[14];
};

void CSGMmeDVDStub::response1(const int &value0, const long long &value1)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeDVDMessage *msg = new CSGMmeDVDMessage(receiver, CHBStubMessage::Response, 0x80000001);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        sendResponse(client, msg);
    }
}

void CSGMmeDVDStub::response0(const int &value0, const int &value1, const long long &value2)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmeDVDMessage *msg = new CSGMmeDVDMessage(receiver, CHBStubMessage::Response, 0x80000000);
        msg->payload().setResponse0_0(value0);
        msg->payload().setResponse0_1(value1);
        msg->payload().setResponse0_2(value2);
        sendResponse(client, msg);
    }
}

void CSGMmeDVDStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000003:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute8(attribute8());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmeDVDMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    }
}
