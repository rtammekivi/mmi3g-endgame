/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBStub.h"

struct CTVHI01Attribute5 {
    CTVHI01Attribute5 &operator=(const CTVHI01Attribute5 &v) __asm__("FUN_08474bb8");
    char m_0[76];
};

struct CTVHI01Attribute4 {
    CTVHI01Attribute4 &operator=(const CTVHI01Attribute4 &v) __asm__("FUN_084765ec");
    char m_0[28];
};

struct CTVHI01Attribute13 {
    CTVHI01Attribute13 &operator=(const CTVHI01Attribute13 &v) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct CTVHI01Attribute17 {
    CTVHI01Attribute17 &operator=(const CTVHI01Attribute17 &v) __asm__("FUN_084767d4");
    char m_0[48];
};

struct CTVHI01Attribute18 {
    CTVHI01Attribute18 &operator=(const CTVHI01Attribute18 &v) __asm__("FUN_08474cdc");
    char m_0[72];
};

struct CTVHI01Attribute19 {
    int m_0[3];
};

struct CTVHI01Attribute21 {
    char m_0[6];
};

struct CTVHI01Attribute22 {
    CTVHI01Attribute22 &operator=(const CTVHI01Attribute22 &v) __asm__("FUN_08474d1c");
    char m_0[16];
};

struct CTVHI01Attribute23 {
    CTVHI01Attribute23 &operator=(const CTVHI01Attribute23 &v) __asm__("FUN_08476968");
    char m_0[44];
};

class CSGTVHI01Payload {
public:
    void setAttribute5(const CTVHI01Attribute5 &value) { m_attribute5 = value; }
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setAttribute3(const int &value) { m_attribute3 = value; }
    void setAttribute4(const CTVHI01Attribute4 &value) { m_attribute4 = value; }
    void setAttribute6(const unsigned char &value) { m_attribute6 = value; }
    void setAttribute13(const CTVHI01Attribute13 &value) { m_attribute13 = value; }
    void setAttribute7(const unsigned char &value) { m_attribute7 = value; }
    void setAttribute8(const CTVHI01Attribute13 &value) { m_attribute8 = value; }
    void setAttribute9(const unsigned char &value) { m_attribute9 = value; }
    void setAttribute10(const int &value) { m_attribute10 = value; }
    void setAttribute11(const long long &value) { m_attribute11 = value; }
    void setAttribute12(const int &value) { m_attribute12 = value; }
    void setAttribute14(const int &value) { m_attribute14 = value; }
    void setAttribute15(const int &value) { m_attribute15 = value; }
    void setAttribute16(const unsigned char &value) { m_attribute16 = value; }
    void setAttribute17(const CTVHI01Attribute17 &value) { m_attribute17 = value; }
    void setAttribute18(const CTVHI01Attribute18 &value) { m_attribute18 = value; }
    void setAttribute19(const CTVHI01Attribute19 &value) { m_attribute19 = value; }
    void setAttribute20(const int &value) { m_attribute20 = value; }
    void setAttribute21(const CTVHI01Attribute21 &value) { m_attribute21 = value; }
    void setAttribute22(const CTVHI01Attribute22 &value) { m_attribute22 = value; }
    void setAttribute23(const CTVHI01Attribute23 &value) { m_attribute23 = value; }

private:
    CTVHI01Attribute5 m_attribute5;
    int m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    CTVHI01Attribute4 m_attribute4;
    unsigned char m_attribute6;
    char m_pad121[3];
    CTVHI01Attribute13 m_attribute13;
    unsigned char m_attribute7;
    char m_pad149[3];
    CTVHI01Attribute13 m_attribute8;
    unsigned char m_attribute9;
    char m_pad177[3];
    int m_attribute10;
    long long m_attribute11;
    int m_attribute12;
    int m_attribute14;
    int m_attribute15;
    unsigned char m_attribute16;
    char m_pad205[3];
    CTVHI01Attribute17 m_attribute17;
    CTVHI01Attribute18 m_attribute18;
    CTVHI01Attribute19 m_attribute19;
    int m_attribute20;
    CTVHI01Attribute21 m_attribute21;
    char m_pad350[2];
    CTVHI01Attribute22 m_attribute22;
    CTVHI01Attribute23 m_attribute23;
};

class CSGTVHI01Message : public CHBStubMessage {
public:
    CSGTVHI01Payload &payload() { return m_payload; }

private:
    CSGTVHI01Payload m_payload;
};

class CSGTVHI01Stub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_084769a8");

    const CTVHI01Attribute5 &attribute5() const { return m_attribute5; }
    const int &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const CTVHI01Attribute4 &attribute4() const { return m_attribute4; }
    const unsigned char &attribute6() const { return m_attribute6; }
    const CTVHI01Attribute13 &attribute13() const { return m_attribute13; }
    const unsigned char &attribute7() const { return m_attribute7; }
    const CTVHI01Attribute13 &attribute8() const { return m_attribute8; }
    const unsigned char &attribute9() const { return m_attribute9; }
    const int &attribute10() const { return m_attribute10; }
    const long long &attribute11() const { return m_attribute11; }
    const int &attribute12() const { return m_attribute12; }
    const int &attribute14() const { return m_attribute14; }
    const int &attribute15() const { return m_attribute15; }
    const unsigned char &attribute16() const { return m_attribute16; }
    const CTVHI01Attribute17 &attribute17() const { return m_attribute17; }
    const CTVHI01Attribute18 &attribute18() const { return m_attribute18; }
    const CTVHI01Attribute19 &attribute19() const { return m_attribute19; }
    const int &attribute20() const { return m_attribute20; }
    const CTVHI01Attribute21 &attribute21() const { return m_attribute21; }
    const CTVHI01Attribute22 &attribute22() const { return m_attribute22; }
    const CTVHI01Attribute23 &attribute23() const { return m_attribute23; }

private:
    CSGTVHI01Message *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08474ff8");

    CTVHI01Attribute5 m_attribute5;
    int m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    CTVHI01Attribute4 m_attribute4;
    unsigned char m_attribute6;
    char m_pad229[3];
    CTVHI01Attribute13 m_attribute13;
    unsigned char m_attribute7;
    char m_pad257[3];
    CTVHI01Attribute13 m_attribute8;
    unsigned char m_attribute9;
    char m_pad285[3];
    int m_attribute10;
    long long m_attribute11;
    int m_attribute12;
    int m_attribute14;
    int m_attribute15;
    unsigned char m_attribute16;
    char m_pad313[3];
    CTVHI01Attribute17 m_attribute17;
    CTVHI01Attribute18 m_attribute18;
    CTVHI01Attribute19 m_attribute19;
    int m_attribute20;
    CTVHI01Attribute21 m_attribute21;
    char m_pad458[2];
    CTVHI01Attribute22 m_attribute22;
    CTVHI01Attribute23 m_attribute23;
    int m_attributeState[24];
};

void CSGTVHI01Stub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000005:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute8(attribute8());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000e:
        m_attributeState[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute14(attribute14());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000f:
        m_attributeState[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute15(attribute15());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000010:
        m_attributeState[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute16(attribute16());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000011:
        m_attributeState[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute17(attribute17());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000012:
        m_attributeState[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute18(attribute18());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000013:
        m_attributeState[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute19(attribute19());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000014:
        m_attributeState[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute20(attribute20());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000015:
        m_attributeState[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute21(attribute21());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000016:
        m_attributeState[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute22(attribute22());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000017:
        m_attributeState[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTVHI01Message *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute23(attribute23());
            sendAttribute(client, msg);
        }
        break;
    }
}
