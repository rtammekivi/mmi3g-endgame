/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct BluetoothPrioManagementStubValueA {
    BluetoothPrioManagementStubValueA &operator=(const BluetoothPrioManagementStubValueA &other) __asm__("FUN_0913b460");
    int m_0[4];
};

struct BluetoothPrioManagementStubAttributes {
    int m_0;
    CHBString m_4;
    int m_8;
    BluetoothPrioManagementStubValueA m_12;
    int m_28;
};

struct BluetoothPrioManagementStubMsg {
    char m_0[56];
    BluetoothPrioManagementStubAttributes m_56;
    BluetoothPrioManagementStubAttributes &attributes() { return m_56; }
};

class CSPHBluetoothPrioManagementStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0913b57c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    BluetoothPrioManagementStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0913b264");
    void send(int client, BluetoothPrioManagementStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const CHBString &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const BluetoothPrioManagementStubValueA &v12() const { return m_108.m_12; }
    const int &v28() const { return m_108.m_28; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    BluetoothPrioManagementStubAttributes m_108;
    int m_140[5];
};

void CSPHBluetoothPrioManagementStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_140[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothPrioManagementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_140[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothPrioManagementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_140[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothPrioManagementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_140[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothPrioManagementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_140[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothPrioManagementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    }
}
