/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN30CSGTelephonyDevicePhoneMessagenwEj=0x0807e738 _ZN30CSGTelephonyDevicePhoneMessageC1ERK10CHBProcessij=0x084d9bfc */
#include "CHBStub.h"

class CCallList {
public:
    CCallList &operator=(const CCallList &other) __asm__("FUN_084d3ea0");

private:
    int m_0[4];
};

class CNetworkOperator {
public:
    CNetworkOperator &operator=(const CNetworkOperator &other) __asm__("FUN_08f7bf68");

private:
    int m_0[5];
};

class CNameVersion {
public:
    CNameVersion &operator=(const CNameVersion &other) __asm__("FUN_08f7c098");

private:
    int m_0[2];
};

class CSupplementaryService {
public:
    CSupplementaryService &operator=(const CSupplementaryService &other) __asm__("FUN_08f7cb00");

private:
    int m_0[40];
};

class CUssdMessage {
public:
    CUssdMessage &operator=(const CUssdMessage &other) __asm__("FUN_08f7c156");

private:
    int m_0[9];
};

class CSGTelephonyDevicePhonePayload {
public:
    void setAttribute0(const int &value) { m_attribute0 = value; }
    void setCalls(const CCallList &value) { m_calls = value; }
    void setNetworkOperator(const CNetworkOperator &value) { m_networkOperator = value; }
    void setAttribute2(const int &value) { m_attribute2 = value; }
    void setDriverInfo(const CNameVersion &value) { m_driverInfo = value; }
    void setAttribute5(const int &value) { m_attribute5 = value; }
    void setSupplementaryService(const CSupplementaryService &value) { m_supplementaryService = value; }
    void setAttribute7(const int &value) { m_attribute7 = value; }
    void setUssdMessage(const CUssdMessage &value) { m_ussdMessage = value; }
    void setAttribute9(const int &value) { m_attribute9 = value; }
    void setAttribute10(const int &value) { m_attribute10 = value; }
    void setAttribute11(const int &value) { m_attribute11 = value; }
    void setAttribute12(const int &value) { m_attribute12 = value; }
    void setAttribute13(const int &value) { m_attribute13 = value; }
    void setAttribute14(const int &value) { m_attribute14 = value; }

private:
    int m_attribute0;
    CCallList m_calls;
    CNetworkOperator m_networkOperator;
    int m_attribute2;
    CNameVersion m_driverInfo;
    int m_attribute5;
    CSupplementaryService m_supplementaryService;
    int m_attribute7;
    CUssdMessage m_ussdMessage;
    int m_attribute9;
    int m_attribute10;
    int m_attribute11;
    int m_attribute12;
    int m_attribute13;
    int m_attribute14;
};

class CSGTelephonyDevicePhoneMessage : public CHBStubMessage {
public:
    CSGTelephonyDevicePhoneMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGTelephonyDevicePhonePayload &payload() { return m_payload; }

private:
    CSGTelephonyDevicePhonePayload m_payload;
    char m_responses[172];
};

class CSGTelephonyDevicePhoneStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_084d3fb4");
    void notifyAttribute(unsigned id) __asm__("FUN_084d6994");

    const int &attribute0() const { return m_attribute0; }
    const CCallList &calls() const { return m_calls; }
    const CNetworkOperator &networkOperator() const { return m_networkOperator; }
    const int &attribute2() const { return m_attribute2; }
    const CNameVersion &driverInfo() const { return m_driverInfo; }
    const int &attribute5() const { return m_attribute5; }
    const CSupplementaryService &supplementaryService() const { return m_supplementaryService; }
    const int &attribute7() const { return m_attribute7; }
    const CUssdMessage &ussdMessage() const { return m_ussdMessage; }
    const int &attribute9() const { return m_attribute9; }
    const int &attribute10() const { return m_attribute10; }
    const int &attribute11() const { return m_attribute11; }
    const int &attribute12() const { return m_attribute12; }
    const int &attribute13() const { return m_attribute13; }
    const int &attribute14() const { return m_attribute14; }

private:
    CSGTelephonyDevicePhoneMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_084d3b20");

    int m_attribute0;
    CCallList m_calls;
    CNetworkOperator m_networkOperator;
    int m_attribute2;
    CNameVersion m_driverInfo;
    int m_attribute5;
    CSupplementaryService m_supplementaryService;
    int m_attribute7;
    CUssdMessage m_ussdMessage;
    int m_attribute9;
    int m_attribute10;
    int m_attribute11;
    int m_attribute12;
    int m_attribute13;
    int m_attribute14;
    int m_attributeState[15];
};

void CSGTelephonyDevicePhoneStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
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
    case 0xc0000006:
        m_attributeState[6] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000007:
        m_attributeState[7] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000008:
        m_attributeState[8] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000009:
        m_attributeState[9] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000a:
        m_attributeState[10] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000b:
        m_attributeState[11] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000c:
        m_attributeState[12] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000d:
        m_attributeState[13] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000e:
        m_attributeState[14] = 1;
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
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000007:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000008:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000009:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000a:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000b:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000c:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000d:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000e:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000f:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000010:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000013:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000014:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000015:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000016:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000017:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000018:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000019:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000001a:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000001b:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000001c:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000011:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000012:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000001d:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000001e:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000001f:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000020:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000021:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000022:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000023:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000024:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000025:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000026:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000027:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000028:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000029:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000002a:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000002b:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000002c:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000002d:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000002e:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000002f:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000030:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000031:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000032:
        kind = CHBStubMessage::RequestError;
        break;
    case 0:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 1:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 2:
        request = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 3:
        request = 0x80000003;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 4:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 5:
        request = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 6:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 7:
        request = 0x80000007;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 8:
        request = 0x80000008;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 9:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 10:
        request = 0x8000000a;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 11:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 12:
        request = 0x8000000d;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 13:
        request = 0x8000000f;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 15:
        request = 0x80000013;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 16:
        request = 0x80000015;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 17:
        request = 0x80000017;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 14:
        request = 0x80000011;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 18:
        request = 0x8000001d;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 19:
        request = 0x8000001e;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 20:
        request = 0x80000020;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 21:
        request = 0x80000021;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 25:
        request = 0x80000022;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 26:
        request = 0x80000023;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 27:
        request = 0x80000024;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 28:
        request = 0x80000025;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 29:
        request = 0x80000026;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 30:
        request = 0x80000027;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 31:
        request = 0x80000028;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 32:
        request = 0x80000029;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 33:
        request = 0x8000002a;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 34:
        request = 0x8000002b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 35:
        request = 0x8000002c;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 36:
        request = 0x8000002d;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 37:
        request = 0x8000002e;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 38:
        request = 0x8000002f;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 39:
        request = 0x80000030;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 40:
        request = 0x80000031;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 41:
        request = 0x80000032;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGTelephonyDevicePhoneMessage(receiver, kind, id));
    }
}

void CSGTelephonyDevicePhoneStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setCalls(calls());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setNetworkOperator(networkOperator());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setDriverInfo(driverInfo());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setSupplementaryService(supplementaryService());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setUssdMessage(ussdMessage());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000e:
        m_attributeState[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGTelephonyDevicePhoneMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute14(attribute14());
            sendAttribute(client, msg);
        }
        break;
    }
}
