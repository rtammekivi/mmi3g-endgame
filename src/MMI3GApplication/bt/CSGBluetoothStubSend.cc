/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSGBluetoothMessagenwEj=0x0807e738 _ZN19CSGBluetoothMessageC1ERKiij=0x08fb4418 */

#include "CSGBluetoothMessage.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

class CSGBluetoothMessage {
public:
    CSGBluetoothMessage(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGBluetoothAttributes &attributes() { return m_attributes; }

private:
    char m_0[56];
    CSGBluetoothAttributes m_attributes;
    char m_216[304];
};

class CSGBluetoothStub {
public:
    void sendError(unsigned id) __asm__("FUN_08fb0a70");
    void sendAttribute(unsigned id) __asm__("FUN_08fb19fc");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSGBluetoothMessage *createMessage(CHBStubClient &client) __asm__("FUN_08fb0690");
    void sendResult(int client, CSGBluetoothMessage *message) __asm__("FUN_0806f2a0");
    void send(int client, CSGBluetoothMessage *message) __asm__("FUN_0806ed8c");
    const int &btStatus() const { return m_attributes.m_btStatus; }
    const CBTDevice &deviceAddress() const { return m_attributes.m_deviceAddress; }
    const int &inquiryMode() const { return m_attributes.m_inquiryMode; }
    const CHBString &userFriendlyName() const { return m_attributes.m_userFriendlyName; }
    const CBTClassOfDevice &classOfDevice() const { return m_attributes.m_classOfDevice; }
    const int &accessibleMode() const { return m_attributes.m_accessibleMode; }
    const int &securityMode() const { return m_attributes.m_securityMode; }
    const CBTLinkPolicy &linkPolicy() const { return m_attributes.m_linkPolicy; }
    const CBTLinkPolicy &defaultLinkPolicy() const { return m_attributes.m_defaultLinkPolicy; }
    const int &value76() const { return m_attributes.m_76; }
    const CBTProfileIds &profileIds() const { return m_attributes.m_profileIds; }
    const CBTDeviceRecords &deviceRecords() const { return m_attributes.m_deviceRecords; }
    const CBTPasskeyStatus &passkeyStatus() const { return m_attributes.m_passkeyStatus; }

    char m_0[16];
    CHBStubClientList m_clients;
    char m_20[88];
    CSGBluetoothAttributes m_attributes;
    int m_states[13];
};

void CSGBluetoothStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000008:
        m_states[0] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_states[1] = 1;
        kind = 515;
        break;
    case 0xc0000000:
        m_states[2] = 1;
        kind = 515;
        break;
    case 0xc0000002:
        m_states[3] = 1;
        kind = 515;
        break;
    case 0xc0000009:
        m_states[4] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_states[5] = 1;
        kind = 515;
        break;
    case 0xc0000004:
        m_states[6] = 1;
        kind = 515;
        break;
    case 0xc0000006:
        m_states[7] = 1;
        kind = 515;
        break;
    case 0xc0000005:
        m_states[8] = 1;
        kind = 515;
        break;
    case 0xc0000007:
        m_states[9] = 1;
        kind = 515;
        break;
    case 0xc000000a:
        m_states[10] = 1;
        kind = 515;
        break;
    case 0xc000000b:
        m_states[11] = 1;
        kind = 515;
        break;
    case 0xc000000c:
        m_states[12] = 1;
        kind = 515;
        break;
    case 0x80000010:
        kind = 513;
        break;
    case 0x80000006:
        kind = 513;
        break;
    case 0x80000002:
        kind = 513;
        break;
    case 0x80000009:
        kind = 513;
        break;
    case 0x80000008:
        kind = 513;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x80000003:
        kind = 513;
        break;
    case 0x80000007:
        kind = 513;
        break;
    case 0x80000001:
        kind = 513;
        break;
    case 0x8000000a:
        kind = 513;
        break;
    case 0x80000004:
        kind = 513;
        break;
    case 0x80000005:
        kind = 513;
        break;
    case 0x8000000b:
        kind = 513;
        break;
    case 0x8000000c:
        kind = 513;
        break;
    case 0x8000000d:
        kind = 513;
        break;
    case 0x8000000e:
        kind = 513;
        break;
    case 0x8000000f:
        kind = 513;
        break;
    case 0x80000011:
        kind = 513;
        break;
    case 24:
        request = 0x80000010;
        kind = 516;
        break;
    case 14:
        request = 0x80000006;
        kind = 516;
        break;
    case 0:
        request = 0x80000002;
        kind = 516;
        break;
    case 12:
        request = 0x80000002;
        kind = 516;
        break;
    case 17:
        request = 0x80000009;
        kind = 516;
        break;
    case 16:
        request = 0x80000008;
        kind = 516;
        break;
    case 1:
        request = 0x80000000;
        kind = 516;
        break;
    case 15:
        request = 0x80000003;
        kind = 516;
        break;
    case 2:
        request = 0x80000007;
        kind = 516;
        break;
    case 3:
        request = 0x80000001;
        kind = 516;
        break;
    case 18:
        request = 0x8000000a;
        kind = 516;
        break;
    case 11:
        request = 0x80000004;
        kind = 516;
        break;
    case 19:
        request = 0x8000000c;
        kind = 516;
        break;
    case 20:
        request = 0x8000000d;
        kind = 516;
        break;
    case 21:
        request = 0x8000000e;
        kind = 516;
        break;
    case 22:
        request = 0x8000000f;
        kind = 516;
        break;
    case 25:
        request = 0x80000011;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        sendResult(client, new CSGBluetoothMessage(m_clients.at(client).m_8, kind, id));
    }
}

void CSGBluetoothStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000008: {
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_btStatus = btStatus();
            send(client, message);
        }
        break;
    }
    case 0xc0000001: {
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_deviceAddress = deviceAddress();
            send(client, message);
        }
        break;
    }
    case 0xc0000000: {
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_inquiryMode = inquiryMode();
            send(client, message);
        }
        break;
    }
    case 0xc0000002: {
        m_states[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_userFriendlyName = userFriendlyName();
            send(client, message);
        }
        break;
    }
    case 0xc0000009: {
        m_states[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_classOfDevice = classOfDevice();
            send(client, message);
        }
        break;
    }
    case 0xc0000003: {
        m_states[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_accessibleMode = accessibleMode();
            send(client, message);
        }
        break;
    }
    case 0xc0000004: {
        m_states[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_securityMode = securityMode();
            send(client, message);
        }
        break;
    }
    case 0xc0000006: {
        m_states[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_linkPolicy = linkPolicy();
            send(client, message);
        }
        break;
    }
    case 0xc0000005: {
        m_states[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_defaultLinkPolicy = defaultLinkPolicy();
            send(client, message);
        }
        break;
    }
    case 0xc0000007: {
        m_states[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_76 = value76();
            send(client, message);
        }
        break;
    }
    case 0xc000000a: {
        m_states[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_profileIds = profileIds();
            send(client, message);
        }
        break;
    }
    case 0xc000000b: {
        m_states[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_deviceRecords = deviceRecords();
            send(client, message);
        }
        break;
    }
    case 0xc000000c: {
        m_states[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_passkeyStatus = passkeyStatus();
            send(client, message);
        }
        break;
    }
    }
}
