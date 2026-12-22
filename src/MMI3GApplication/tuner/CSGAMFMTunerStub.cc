/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CHBStub.h"

struct CAMFMTunerAttribute0 {
    CAMFMTunerAttribute0 &operator=(const CAMFMTunerAttribute0 &v) __asm__("FUN_08445f48");
    char m_0[52];
};

struct CAMFMTunerAttribute3 {
    CAMFMTunerAttribute3 &operator=(const CAMFMTunerAttribute3 &v) __asm__("FUN_08446a04");
    char m_0[60];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CAMFMTunerAttribute19 {
    CAMFMTunerAttribute19 &operator=(const CAMFMTunerAttribute19 &v) __asm__("FUN_08446a44");
    char m_0[64];
};

struct CAMFMTunerAttribute8 {
    CAMFMTunerAttribute8 &operator=(const CAMFMTunerAttribute8 &v) __asm__("FUN_08446024");
    char m_0[20];
};

struct CAMFMTunerAttribute10 {
    CAMFMTunerAttribute10 &operator=(const CAMFMTunerAttribute10 &v) __asm__("FUN_08445dd0");
    char m_0[80];
};

struct CAMFMTunerAttribute13 {
    CAMFMTunerAttribute13 &operator=(const CAMFMTunerAttribute13 &v) __asm__("FUN_08f6cbc8");
    char m_0[8];
};

struct CAMFMTunerAttribute15 {
    char m_0[5];
};

struct CAMFMTunerAttribute11 {
    CAMFMTunerAttribute11 &operator=(const CAMFMTunerAttribute11 &v) __asm__("FUN_08f6cf30");
    char m_0[48];
};

class CSGAMFMTunerPayload {
public:
    void setAttribute0(const CAMFMTunerAttribute0 &value) { m_attribute0 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setAttribute3(const CAMFMTunerAttribute3 &value) { m_attribute3 = value; }
    void setAttribute4(const int &value) { m_attribute4 = value; }
    void setAttribute14(const unsigned char &value) { m_attribute14 = value; }
    void setAttribute5(const unsigned char &value) { m_attribute5 = value; }
    void setAttribute6(const CHBString &value) { m_attribute6 = value; }
    void setAttribute7(const CAMFMTunerAttribute3 &value) { m_attribute7 = value; }
    void setAttribute19(const CAMFMTunerAttribute19 &value) { m_attribute19 = value; }
    void setAttribute8(const CAMFMTunerAttribute8 &value) { m_attribute8 = value; }
    void setAttribute9(const int &value) { m_attribute9 = value; }
    void setAttribute20(const unsigned short &value) { m_attribute20 = value; }
    void setAttribute10(const CAMFMTunerAttribute10 &value) { m_attribute10 = value; }
    void setAttribute12(const int &value) { m_attribute12 = value; }
    void setAttribute13(const CAMFMTunerAttribute13 &value) { m_attribute13 = value; }
    void setAttribute15(const CAMFMTunerAttribute15 &value) { m_attribute15 = value; }
    void setAttribute16(const unsigned short &value) { m_attribute16 = value; }
    void setAttribute17(const int &value) { m_attribute17 = value; }
    void setAttribute11(const CAMFMTunerAttribute11 &value) { m_attribute11 = value; }
    void setAttribute18(const int &value) { m_attribute18 = value; }

private:
    CAMFMTunerAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    CAMFMTunerAttribute3 m_attribute3;
    int m_attribute4;
    unsigned char m_attribute14;
    unsigned char m_attribute5;
    char m_pad126[2];
    CHBString m_attribute6;
    CAMFMTunerAttribute3 m_attribute7;
    CAMFMTunerAttribute19 m_attribute19;
    CAMFMTunerAttribute8 m_attribute8;
    int m_attribute9;
    unsigned short m_attribute20;
    char m_pad282[2];
    CAMFMTunerAttribute10 m_attribute10;
    int m_attribute12;
    CAMFMTunerAttribute13 m_attribute13;
    CAMFMTunerAttribute15 m_attribute15;
    char m_pad381[3];
    unsigned short m_attribute16;
    char m_pad386[2];
    int m_attribute17;
    CAMFMTunerAttribute11 m_attribute11;
    int m_attribute18;
};

class CSGAMFMTunerMessage : public CHBStubMessage {
public:
    CSGAMFMTunerPayload &payload() { return m_payload; }

private:
    CSGAMFMTunerPayload m_payload;
};

class CSGAMFMTunerStub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_08446a6c");

    const CAMFMTunerAttribute0 &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const CAMFMTunerAttribute3 &attribute3() const { return m_attribute3; }
    const int &attribute4() const { return m_attribute4; }
    const unsigned char &attribute14() const { return m_attribute14; }
    const unsigned char &attribute5() const { return m_attribute5; }
    const CHBString &attribute6() const { return m_attribute6; }
    const CAMFMTunerAttribute3 &attribute7() const { return m_attribute7; }
    const CAMFMTunerAttribute19 &attribute19() const { return m_attribute19; }
    const CAMFMTunerAttribute8 &attribute8() const { return m_attribute8; }
    const int &attribute9() const { return m_attribute9; }
    const unsigned short &attribute20() const { return m_attribute20; }
    const CAMFMTunerAttribute10 &attribute10() const { return m_attribute10; }
    const int &attribute12() const { return m_attribute12; }
    const CAMFMTunerAttribute13 &attribute13() const { return m_attribute13; }
    const CAMFMTunerAttribute15 &attribute15() const { return m_attribute15; }
    const unsigned short &attribute16() const { return m_attribute16; }
    const int &attribute17() const { return m_attribute17; }
    const CAMFMTunerAttribute11 &attribute11() const { return m_attribute11; }
    const int &attribute18() const { return m_attribute18; }

private:
    CSGAMFMTunerMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08446578");

    CAMFMTunerAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    CAMFMTunerAttribute3 m_attribute3;
    int m_attribute4;
    unsigned char m_attribute14;
    unsigned char m_attribute5;
    char m_pad234[2];
    CHBString m_attribute6;
    CAMFMTunerAttribute3 m_attribute7;
    CAMFMTunerAttribute19 m_attribute19;
    CAMFMTunerAttribute8 m_attribute8;
    int m_attribute9;
    unsigned short m_attribute20;
    char m_pad390[2];
    CAMFMTunerAttribute10 m_attribute10;
    int m_attribute12;
    CAMFMTunerAttribute13 m_attribute13;
    CAMFMTunerAttribute15 m_attribute15;
    char m_pad489[3];
    unsigned short m_attribute16;
    char m_pad494[2];
    int m_attribute17;
    CAMFMTunerAttribute11 m_attribute11;
    int m_attribute18;
    int m_attributeState[21];
};

void CSGAMFMTunerStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000e:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute14(attribute14());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000013:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute19(attribute19());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute8(attribute8());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000014:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute20(attribute20());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000f:
        m_attributeState[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute15(attribute15());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000010:
        m_attributeState[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute16(attribute16());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000011:
        m_attributeState[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute17(attribute17());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000012:
        m_attributeState[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute18(attribute18());
            sendAttribute(client, msg);
        }
        break;
    }
}
