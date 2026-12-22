/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CarLightStubValueA {
    CarLightStubValueA &operator=(const CarLightStubValueA &other) __asm__("FUN_09159d40");
    int m_0[6];
};

struct CarLightStubValueB {
    CarLightStubValueB &operator=(const CarLightStubValueB &other) __asm__("FUN_09159dfc");
    int m_0[8];
};

struct CarLightStubAttributes {
    CarLightStubValueB m_0;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    CarLightStubValueA m_64;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
};

struct CarLightStubMsg {
    char m_0[56];
    CarLightStubAttributes m_56;
    CarLightStubAttributes &attributes() { return m_56; }
};

class CSPHCarLightStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0915a310");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarLightStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0915a2d0");
    void send(int client, CarLightStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarLightStubValueB &v0() const { return m_108.m_0; }
    const int &v32() const { return m_108.m_32; }
    const int &v36() const { return m_108.m_36; }
    const int &v40() const { return m_108.m_40; }
    const int &v44() const { return m_108.m_44; }
    const int &v48() const { return m_108.m_48; }
    const int &v52() const { return m_108.m_52; }
    const int &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const CarLightStubValueA &v64() const { return m_108.m_64; }
    const int &v88() const { return m_108.m_88; }
    const int &v92() const { return m_108.m_92; }
    const int &v96() const { return m_108.m_96; }
    const int &v100() const { return m_108.m_100; }
    const int &v104() const { return m_108.m_104; }
    const int &v108() const { return m_108.m_108; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarLightStubAttributes m_108;
    int m_220[16];
};

void CSPHCarLightStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc000000d:
        m_220[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_220[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_220[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_220[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_220[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_220[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_220[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_220[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_220[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_220[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_220[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_220[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_220[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_96 = v96();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_220[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_100 = v100();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_220[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_104 = v104();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_220[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarLightStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    }
}
