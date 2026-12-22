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

struct BluetoothStubValueA {
    BluetoothStubValueA &operator=(const BluetoothStubValueA &other) __asm__("FUN_09075624");
    int m_0[7];
};

struct BluetoothStubValueB {
    BluetoothStubValueB &operator=(const BluetoothStubValueB &other) __asm__("FUN_09135000");
    int m_0[8];
};

struct BluetoothStubValueC {
    BluetoothStubValueC &operator=(const BluetoothStubValueC &other) __asm__("FUN_087f8600");
    int m_0[9];
};

struct BluetoothStubValueD {
    BluetoothStubValueD &operator=(const BluetoothStubValueD &other) __asm__("FUN_09132ed8");
    int m_0[4];
};

struct BluetoothStubValueE {
    BluetoothStubValueE &operator=(const BluetoothStubValueE &other) __asm__("FUN_09132f90");
    int m_0[3];
};

struct BluetoothStubValueF {
    BluetoothStubValueF &operator=(const BluetoothStubValueF &other) __asm__("FUN_09133010");
    int m_0[3];
};

struct BluetoothStubValueG {
    BluetoothStubValueG &operator=(const BluetoothStubValueG &other) __asm__("FUN_09133090");
    int m_0[3];
};

struct BluetoothStubAttributes {
    int m_0;
    int m_4;
    BluetoothStubValueA m_8;
    BluetoothStubValueB m_36;
    BluetoothStubValueC m_68;
    BluetoothStubValueD m_104;
    BluetoothStubValueE m_120;
    CHBString m_132;
    int m_136;
    BluetoothStubValueF m_140;
    int m_152;
    int m_156;
    BluetoothStubValueG m_160;
};

struct BluetoothStubMsg {
    char m_0[56];
    BluetoothStubAttributes m_56;
    BluetoothStubAttributes &attributes() { return m_56; }
};

class CSPHBluetoothStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09135040");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    BluetoothStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09134344");
    void send(int client, BluetoothStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const BluetoothStubValueA &v8() const { return m_108.m_8; }
    const BluetoothStubValueB &v36() const { return m_108.m_36; }
    const BluetoothStubValueC &v68() const { return m_108.m_68; }
    const BluetoothStubValueD &v104() const { return m_108.m_104; }
    const BluetoothStubValueE &v120() const { return m_108.m_120; }
    const CHBString &v132() const { return m_108.m_132; }
    const int &v136() const { return m_108.m_136; }
    const BluetoothStubValueF &v140() const { return m_108.m_140; }
    const int &v152() const { return m_108.m_152; }
    const int &v156() const { return m_108.m_156; }
    const BluetoothStubValueG &v160() const { return m_108.m_160; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    BluetoothStubAttributes m_108;
    int m_280[13];
};

void CSPHBluetoothStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000001:
        m_280[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_280[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_280[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_280[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_280[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_280[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_104 = v104();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_280[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_280[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_280[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_136 = v136();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_280[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_140 = v140();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_280[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_280[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_280[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            BluetoothStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_160 = v160();
            send(client, msg);
        }
        break;
    }
}
