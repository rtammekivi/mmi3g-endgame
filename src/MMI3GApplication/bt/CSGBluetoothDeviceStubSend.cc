/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

class CBTConnectionEntries {
public:
    CBTConnectionEntries &operator=(const CBTConnectionEntries &entries) __asm__("FUN_08f73c12");

private:
    int m_0[4];
};

struct CSGBluetoothDeviceAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    CBTConnectionEntries m_entries;
};

class CSGBluetoothDeviceMessage {
public:
    CSGBluetoothDeviceAttributes &attributes() { return m_attributes; }

private:
    char m_0[56];
    CSGBluetoothDeviceAttributes m_attributes;
};

class CSGBluetoothDeviceStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_08fb57a0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSGBluetoothDeviceMessage *createMessage(CHBStubClient &client) __asm__("FUN_08fb5760");
    void send(int client, CSGBluetoothDeviceMessage *message) __asm__("FUN_0806ed8c");
    const int &value0() const { return m_attributes.m_0; }
    const int &value4() const { return m_attributes.m_4; }
    const int &value8() const { return m_attributes.m_8; }
    const int &value12() const { return m_attributes.m_12; }
    const CBTConnectionEntries &entries() const { return m_attributes.m_entries; }

    char m_0[16];
    CHBStubClientList m_clients;
    char m_20[88];
    CSGBluetoothDeviceAttributes m_attributes;
    int m_states[5];
};

void CSGBluetoothDeviceStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothDeviceMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_0 = value0();
            send(client, message);
        }
        break;
    }
    case 0xc0000001: {
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothDeviceMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_4 = value4();
            send(client, message);
        }
        break;
    }
    case 0xc0000003: {
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothDeviceMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_8 = value8();
            send(client, message);
        }
        break;
    }
    case 0xc0000002: {
        m_states[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothDeviceMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_12 = value12();
            send(client, message);
        }
        break;
    }
    case 0xc0000004: {
        m_states[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGBluetoothDeviceMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_entries = entries();
            send(client, message);
        }
        break;
    }
    }
}
