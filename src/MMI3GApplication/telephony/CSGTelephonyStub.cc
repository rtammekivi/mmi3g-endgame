/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSGTelephonyMessagenwEj=0x0807e738 _ZN19CSGTelephonyMessageC1ERK10CHBProcessij=0x084711c0 memcpy=0x08049910 */
#include "CHBStub.h"

struct CTelephonyAttribute19 {
    CTelephonyAttribute19 &operator=(const CTelephonyAttribute19 &v) __asm__("FUN_08086194");
    char m_0[16];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CTelephonyAttribute10 {
    CTelephonyAttribute10 &operator=(const CTelephonyAttribute10 &v) __asm__("FUN_08f7e658");
    char m_0[44];
};

struct CTelephonyAttribute15 {
    CTelephonyAttribute15 &operator=(const CTelephonyAttribute15 &v) __asm__("FUN_080d6bd4");
    char m_0[16];
};

struct CTelephonyAttribute20 {
    CTelephonyAttribute20 &operator=(const CTelephonyAttribute20 &v) __asm__("FUN_0846b940");
    char m_0[8];
};

struct CTelephonyAttribute21 {
    CTelephonyAttribute21 &operator=(const CTelephonyAttribute21 &v) __asm__("FUN_0846d860");
    char m_0[16];
};

struct CTelephonyAttribute23 {
    CTelephonyAttribute23 &operator=(const CTelephonyAttribute23 &v) __asm__("FUN_0846b9d6");
    char m_0[12];
};

struct CTelephonyAttribute27 {
    CTelephonyAttribute27 &operator=(const CTelephonyAttribute27 &v) __asm__("FUN_0846bb0c");
    char m_0[24];
};

struct CTelephonyAttribute28 {
    char m_0[16];
};

class CSGTelephonyPayload {
public:
    void setAttribute19(const CTelephonyAttribute19 &value) { m_attribute19 = value; }
    void setAttribute17(const unsigned char &value) { m_attribute17 = value; }
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setAttribute18(const int &value) { m_attribute18 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setAttribute3(const int &value) { m_attribute3 = value; }
    void setAttribute5(const int &value) { m_attribute5 = value; }
    void setAttribute6(const unsigned short &value) { m_attribute6 = value; }
    void setAttribute7(const CHBString &value) { m_attribute7 = value; }
    void setAttribute8(const int &value) { m_attribute8 = value; }
    void setAttribute9(const int &value) { m_attribute9 = value; }
    void setAttribute4(const int &value) { m_attribute4 = value; }
    void setAttribute10(const CTelephonyAttribute10 &value) { m_attribute10 = value; }
    void setAttribute22(const CTelephonyAttribute10 &value) { m_attribute22 = value; }
    void setAttribute11(const CTelephonyAttribute10 &value) { m_attribute11 = value; }
    void setAttribute12(const CTelephonyAttribute10 &value) { m_attribute12 = value; }
    void setAttribute13(const CTelephonyAttribute10 &value) { m_attribute13 = value; }
    void setAttribute14(const CTelephonyAttribute10 &value) { m_attribute14 = value; }
    void setAttribute15(const CTelephonyAttribute15 &value) { m_attribute15 = value; }
    void setAttribute16(const CTelephonyAttribute15 &value) { m_attribute16 = value; }
    void setAttribute20(const CTelephonyAttribute20 &value) { m_attribute20 = value; }
    void setAttribute21(const CTelephonyAttribute21 &value) { m_attribute21 = value; }
    void setAttribute23(const CTelephonyAttribute23 &value) { m_attribute23 = value; }
    void setAttribute29(const int &value) { m_attribute29 = value; }
    void setAttribute24(const long long &value) { m_attribute24 = value; }
    void setAttribute25(const int &value) { m_attribute25 = value; }
    void setAttribute26(const CHBString &value) { m_attribute26 = value; }
    void setAttribute27(const CTelephonyAttribute27 &value) { m_attribute27 = value; }
    void setAttribute28(const CTelephonyAttribute28 &value) { m_attribute28 = value; }
    void setAttribute30(const unsigned char &value) { m_attribute30 = value; }
    void setAttribute31(const CHBString &value) { m_attribute31 = value; }
    void setAttribute32(const CHBString &value) { m_attribute32 = value; }
    void setAttribute33(const CHBString &value) { m_attribute33 = value; }

private:
    CTelephonyAttribute19 m_attribute19;
    unsigned char m_attribute17;
    char m_pad17[3];
    int m_attribute0;
    int m_attribute18;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    int m_attribute5;
    unsigned short m_attribute6;
    char m_pad46[2];
    CHBString m_attribute7;
    int m_attribute8;
    int m_attribute9;
    int m_attribute4;
    CTelephonyAttribute10 m_attribute10;
    CTelephonyAttribute10 m_attribute22;
    CTelephonyAttribute10 m_attribute11;
    CTelephonyAttribute10 m_attribute12;
    CTelephonyAttribute10 m_attribute13;
    CTelephonyAttribute10 m_attribute14;
    CTelephonyAttribute15 m_attribute15;
    CTelephonyAttribute15 m_attribute16;
    CTelephonyAttribute20 m_attribute20;
    CTelephonyAttribute21 m_attribute21;
    CTelephonyAttribute23 m_attribute23;
    int m_attribute29;
    long long m_attribute24;
    int m_attribute25;
    CHBString m_attribute26;
    CTelephonyAttribute27 m_attribute27;
    CTelephonyAttribute28 m_attribute28;
    unsigned char m_attribute30;
    char m_pad457[3];
    CHBString m_attribute31;
    CHBString m_attribute32;
    CHBString m_attribute33;
};

class CSGTelephonyMessage : public CHBStubMessage {
public:
    CSGTelephonyMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGTelephonyPayload &payload() { return m_payload; }

private:
    CSGTelephonyPayload m_payload;
    char m_unused[76];
};

class CSGTelephonyStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_0846c660");
    void notifyAttribute(unsigned id) __asm__("FUN_0846d8a0");

    const CTelephonyAttribute19 &attribute19() const { return m_attribute19; }
    const unsigned char &attribute17() const { return m_attribute17; }
    const int &attribute0() const { return m_attribute0; }
    const int &attribute18() const { return m_attribute18; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const int &attribute5() const { return m_attribute5; }
    const unsigned short &attribute6() const { return m_attribute6; }
    const CHBString &attribute7() const { return m_attribute7; }
    const int &attribute8() const { return m_attribute8; }
    const int &attribute9() const { return m_attribute9; }
    const int &attribute4() const { return m_attribute4; }
    const CTelephonyAttribute10 &attribute10() const { return m_attribute10; }
    const CTelephonyAttribute10 &attribute22() const { return m_attribute22; }
    const CTelephonyAttribute10 &attribute11() const { return m_attribute11; }
    const CTelephonyAttribute10 &attribute12() const { return m_attribute12; }
    const CTelephonyAttribute10 &attribute13() const { return m_attribute13; }
    const CTelephonyAttribute10 &attribute14() const { return m_attribute14; }
    const CTelephonyAttribute15 &attribute15() const { return m_attribute15; }
    const CTelephonyAttribute15 &attribute16() const { return m_attribute16; }
    const CTelephonyAttribute20 &attribute20() const { return m_attribute20; }
    const CTelephonyAttribute21 &attribute21() const { return m_attribute21; }
    const CTelephonyAttribute23 &attribute23() const { return m_attribute23; }
    const int &attribute29() const { return m_attribute29; }
    const long long &attribute24() const { return m_attribute24; }
    const int &attribute25() const { return m_attribute25; }
    const CHBString &attribute26() const { return m_attribute26; }
    const CTelephonyAttribute27 &attribute27() const { return m_attribute27; }
    const CTelephonyAttribute28 &attribute28() const { return m_attribute28; }
    const unsigned char &attribute30() const { return m_attribute30; }
    const CHBString &attribute31() const { return m_attribute31; }
    const CHBString &attribute32() const { return m_attribute32; }
    const CHBString &attribute33() const { return m_attribute33; }

private:
    CSGTelephonyMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0846c11c");

    CTelephonyAttribute19 m_attribute19;
    unsigned char m_attribute17;
    char m_pad125[3];
    int m_attribute0;
    int m_attribute18;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    int m_attribute5;
    unsigned short m_attribute6;
    char m_pad154[2];
    CHBString m_attribute7;
    int m_attribute8;
    int m_attribute9;
    int m_attribute4;
    CTelephonyAttribute10 m_attribute10;
    CTelephonyAttribute10 m_attribute22;
    CTelephonyAttribute10 m_attribute11;
    CTelephonyAttribute10 m_attribute12;
    CTelephonyAttribute10 m_attribute13;
    CTelephonyAttribute10 m_attribute14;
    CTelephonyAttribute15 m_attribute15;
    CTelephonyAttribute15 m_attribute16;
    CTelephonyAttribute20 m_attribute20;
    CTelephonyAttribute21 m_attribute21;
    CTelephonyAttribute23 m_attribute23;
    int m_attribute29;
    long long m_attribute24;
    int m_attribute25;
    CHBString m_attribute26;
    CTelephonyAttribute27 m_attribute27;
    CTelephonyAttribute28 m_attribute28;
    unsigned char m_attribute30;
    char m_pad565[3];
    CHBString m_attribute31;
    CHBString m_attribute32;
    CHBString m_attribute33;
    int m_attributeState[34];
};

void CSGTelephonyStub::sendError(unsigned id)
{
    unsigned clientId = id;
    int kind = 0;
    switch (id) {
    case 0xc0000013:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000011:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000012:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[4] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[5] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[6] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000005:
        m_attributeState[7] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000006:
        m_attributeState[8] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000007:
        m_attributeState[9] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000008:
        m_attributeState[10] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000009:
        m_attributeState[11] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_attributeState[12] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000a:
        m_attributeState[13] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000016:
        m_attributeState[14] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000b:
        m_attributeState[15] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000c:
        m_attributeState[16] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000d:
        m_attributeState[17] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000e:
        m_attributeState[18] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000f:
        m_attributeState[19] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000010:
        m_attributeState[20] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000014:
        m_attributeState[21] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000015:
        m_attributeState[22] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000017:
        m_attributeState[23] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001d:
        m_attributeState[24] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000018:
        m_attributeState[25] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000019:
        m_attributeState[26] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001a:
        m_attributeState[27] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001b:
        m_attributeState[28] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001c:
        m_attributeState[29] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001e:
        m_attributeState[30] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001f:
        m_attributeState[31] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000020:
        m_attributeState[32] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000021:
        m_attributeState[33] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000d:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000008:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000f:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000007:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000009:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000a:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000b:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000c:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000e:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000010:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000011:
        kind = CHBStubMessage::RequestError;
        break;
    case 0:
        clientId = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 17:
        clientId = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 25:
        clientId = 0x8000000d;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 2:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 3:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 20:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 5:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 6:
        clientId = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 9:
        clientId = 0x80000008;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 28:
        clientId = 0x8000000f;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 10:
        clientId = 0x80000007;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 11:
        clientId = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 12:
        clientId = 0x8000000a;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 13:
        clientId = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 14:
        clientId = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 15:
        clientId = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 16:
        clientId = 0x80000003;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 23:
        clientId = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 24:
        clientId = 0x8000000c;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 27:
        clientId = 0x8000000e;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 29:
        clientId = 0x80000010;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 30:
        clientId = 0x80000011;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(clientId);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGTelephonyMessage(receiver, kind, id));
    }
}

void CSGTelephonyStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000013:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute19(attribute19());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000011:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute17(attribute17());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000012:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute18(attribute18());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute8(attribute8());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000016:
        m_attributeState[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute22(attribute22());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000e:
        m_attributeState[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute14(attribute14());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000f:
        m_attributeState[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute15(attribute15());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000010:
        m_attributeState[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute16(attribute16());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000014:
        m_attributeState[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute20(attribute20());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000015:
        m_attributeState[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute21(attribute21());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000017:
        m_attributeState[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute23(attribute23());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000001d:
        m_attributeState[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute29(attribute29());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000018:
        m_attributeState[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute24(attribute24());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000019:
        m_attributeState[26] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute25(attribute25());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000001a:
        m_attributeState[27] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute26(attribute26());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000001b:
        m_attributeState[28] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute27(attribute27());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000001c:
        m_attributeState[29] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute28(attribute28());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000001e:
        m_attributeState[30] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute30(attribute30());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000001f:
        m_attributeState[31] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute31(attribute31());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000020:
        m_attributeState[32] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute32(attribute32());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000021:
        m_attributeState[33] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute33(attribute33());
            sendAttribute(client, msg);
        }
        break;
    }
}
