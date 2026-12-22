/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CSGMmePlaybackMessagenwEj=0x0807e738 _ZN21CSGMmePlaybackMessageC1ERK10CHBProcessij=0x084637b0 memcpy=0x08049910 */
#include "CHBStub.h"

struct CMmePlaybackAttribute3 {
    CMmePlaybackAttribute3 &operator=(const CMmePlaybackAttribute3 &v) __asm__("FUN_0845fb82");
    char m_0[8];
};

struct CMmePlaybackAttribute0 {
    CMmePlaybackAttribute0 &operator=(const CMmePlaybackAttribute0 &v) __asm__("FUN_0845fc0c");
    char m_0[32];
};

struct CMmePlaybackAttribute6 {
    CMmePlaybackAttribute6 &operator=(const CMmePlaybackAttribute6 &v) __asm__("FUN_0845fcd0");
    char m_0[24];
};

struct CVideoInfo {
    CVideoInfo &operator=(const CVideoInfo &v) __asm__("FUN_08f75f20");
    char m_0[20];
};

struct CMmePlaybackAttribute13 {
    CMmePlaybackAttribute13 &operator=(const CMmePlaybackAttribute13 &v) __asm__("FUN_08f75db8");
    char m_0[24];
};

struct CMmePlaybackAttribute11 {
    CMmePlaybackAttribute11 &operator=(const CMmePlaybackAttribute11 &v) __asm__("FUN_0845fd72");
    char m_0[16];
};

struct CMmePlaybackAttribute12 {
    char m_0[20];
};

class CSGMmePlaybackPayload {
public:
    void setAttribute7(const int &value) { m_attribute7 = value; }
    void setAttribute3(const CMmePlaybackAttribute3 &value) { m_attribute3 = value; }
    void setAttribute9(const int &value) { m_attribute9 = value; }
    void setAttribute0(const CMmePlaybackAttribute0 &value) { m_attribute0 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setAttribute4(const int &value) { m_attribute4 = value; }
    void setAttribute6(const CMmePlaybackAttribute6 &value) { m_attribute6 = value; }
    void setAttribute5(const long long &value) { m_attribute5 = value; }
    void setAttribute8(const long long &value) { m_attribute8 = value; }
    void setAttribute10(const CVideoInfo &value) { m_attribute10 = value; }
    void setAttribute13(const CMmePlaybackAttribute13 &value) { m_attribute13 = value; }
    void setAttribute11(const CMmePlaybackAttribute11 &value) { m_attribute11 = value; }
    void setAttribute12(const CMmePlaybackAttribute12 &value) { m_attribute12 = value; }
    void setResponse0_0(const int &value) { m_response0_0 = value; }
    void setResponse0_1(const int &value) { m_response0_1 = value; }
    void setResponse0_2(const long long &value) { m_response0_2 = value; }
    void setResponse1_0(const int &value) { m_response1_0 = value; }
    void setResponse1_1(const long long &value) { m_response1_1 = value; }
    void setResponse1_2(const long long &value) { m_response1_2 = value; }
    void setResponse2_0(const long long &value) { m_response2_0 = value; }
    void setResponse3_0(const long long &value) { m_response3_0 = value; }
    void setResponse4_0(const int &value) { m_response4_0 = value; }
    void setResponse4_1(const long long &value) { m_response4_1 = value; }

private:
    int m_attribute7;
    CMmePlaybackAttribute3 m_attribute3;
    int m_attribute9;
    CMmePlaybackAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute4;
    CMmePlaybackAttribute6 m_attribute6;
    long long m_attribute5;
    long long m_attribute8;
    CVideoInfo m_attribute10;
    CMmePlaybackAttribute13 m_attribute13;
    CMmePlaybackAttribute11 m_attribute11;
    CMmePlaybackAttribute12 m_attribute12;
    int m_response0_0;
    int m_response0_1;
    long long m_response0_2;
    int m_response1_0;
    long long m_response1_1;
    long long m_response1_2;
    long long m_response2_0;
    long long m_response3_0;
    int m_response4_0;
    long long m_response4_1;
};

class CSGMmePlaybackMessage : public CHBStubMessage {
public:
    CSGMmePlaybackMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGMmePlaybackPayload &payload() { return m_payload; }

private:
    CSGMmePlaybackPayload m_payload;
    char m_unused[72];
};

class CSGMmePlaybackStub : public CHBStub {
public:
    void response4(const int &value0, const long long &value1) __asm__("FUN_08460b68");
    void bookmarkCreated(const long long &id) __asm__("FUN_08460c10");
    void response2(const long long &value) __asm__("FUN_08460cac");
    void response1(const int &value0, const long long &value1, const long long &value2) __asm__("FUN_08460d48");
    void response0(const int &value0, const int &value1, const long long &value2) __asm__("FUN_08460e00");
    void notifyAttribute(unsigned id) __asm__("FUN_08460ebc");

    const int &attribute7() const { return m_attribute7; }
    const CMmePlaybackAttribute3 &attribute3() const { return m_attribute3; }
    const int &attribute9() const { return m_attribute9; }
    const CMmePlaybackAttribute0 &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute4() const { return m_attribute4; }
    const CMmePlaybackAttribute6 &attribute6() const { return m_attribute6; }
    const long long &attribute5() const { return m_attribute5; }
    const long long &attribute8() const { return m_attribute8; }
    const CVideoInfo &attribute10() const { return m_attribute10; }
    const CMmePlaybackAttribute13 &attribute13() const { return m_attribute13; }
    const CMmePlaybackAttribute11 &attribute11() const { return m_attribute11; }
    const CMmePlaybackAttribute12 &attribute12() const { return m_attribute12; }

private:
    CSGMmePlaybackMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08460730");

    int m_attribute7;
    CMmePlaybackAttribute3 m_attribute3;
    int m_attribute9;
    CMmePlaybackAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute4;
    CMmePlaybackAttribute6 m_attribute6;
    long long m_attribute5;
    long long m_attribute8;
    CVideoInfo m_attribute10;
    CMmePlaybackAttribute13 m_attribute13;
    CMmePlaybackAttribute11 m_attribute11;
    CMmePlaybackAttribute12 m_attribute12;
    int m_attributeState[14];
};

void CSGMmePlaybackStub::response4(const int &value0, const long long &value1)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmePlaybackMessage *msg = new CSGMmePlaybackMessage(receiver, CHBStubMessage::Response, 0x80000004);
        msg->payload().setResponse4_0(value0);
        msg->payload().setResponse4_1(value1);
        sendResponse(client, msg);
    }
}

void CSGMmePlaybackStub::bookmarkCreated(const long long &id)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmePlaybackMessage *msg = new CSGMmePlaybackMessage(receiver, CHBStubMessage::Response, 0x80000003);
        msg->payload().setResponse3_0(id);
        sendResponse(client, msg);
    }
}

void CSGMmePlaybackStub::response2(const long long &value)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmePlaybackMessage *msg = new CSGMmePlaybackMessage(receiver, CHBStubMessage::Response, 0x80000002);
        msg->payload().setResponse2_0(value);
        sendResponse(client, msg);
    }
}

void CSGMmePlaybackStub::response1(const int &value0, const long long &value1, const long long &value2)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmePlaybackMessage *msg = new CSGMmePlaybackMessage(receiver, CHBStubMessage::Response, 0x80000001);
        msg->payload().setResponse1_0(value0);
        msg->payload().setResponse1_1(value1);
        msg->payload().setResponse1_2(value2);
        sendResponse(client, msg);
    }
}

void CSGMmePlaybackStub::response0(const int &value0, const int &value1, const long long &value2)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGMmePlaybackMessage *msg = new CSGMmePlaybackMessage(receiver, CHBStubMessage::Response, 0x80000000);
        msg->payload().setResponse0_0(value0);
        msg->payload().setResponse0_1(value1);
        msg->payload().setResponse0_2(value2);
        sendResponse(client, msg);
    }
}

void CSGMmePlaybackStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000007:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute8(attribute8());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMmePlaybackMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    }
}
