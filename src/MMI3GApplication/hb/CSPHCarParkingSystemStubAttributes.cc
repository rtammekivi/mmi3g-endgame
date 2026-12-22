/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CarParkingSystemStubValueA {
    CarParkingSystemStubValueA &operator=(const CarParkingSystemStubValueA &other) __asm__("FUN_0915c846");
    int m_0[7];
};

struct CarParkingSystemStubValueB {
    CarParkingSystemStubValueB &operator=(const CarParkingSystemStubValueB &other) __asm__("FUN_0915c90c");
    int m_0[4];
};

struct CarParkingSystemStubValueC {
    CarParkingSystemStubValueC &operator=(const CarParkingSystemStubValueC &other) __asm__("FUN_0915c990");
    int m_0[4];
};

struct CarParkingSystemStubValueD {
    CarParkingSystemStubValueD &operator=(const CarParkingSystemStubValueD &other) __asm__("FUN_0915ca12");
    int m_0[3];
};

struct CarParkingSystemStubAttributes {
    CarParkingSystemStubValueA m_0;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    CarParkingSystemStubValueB m_52;
    CarParkingSystemStubValueC m_68;
    int m_84;
    int m_88;
    int m_92;
    CarParkingSystemStubValueD m_96;
    int m_108;
    int m_112;
    int m_116;
};

struct CarParkingSystemStubMsg {
    char m_0[56];
    CarParkingSystemStubAttributes m_56;
    CarParkingSystemStubAttributes &attributes() { return m_56; }
};

class CSPHCarParkingSystemStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0915d290");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarParkingSystemStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0915cff0");
    void send(int client, CarParkingSystemStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarParkingSystemStubValueA &v0() const { return m_108.m_0; }
    const int &v28() const { return m_108.m_28; }
    const int &v32() const { return m_108.m_32; }
    const int &v36() const { return m_108.m_36; }
    const int &v40() const { return m_108.m_40; }
    const int &v44() const { return m_108.m_44; }
    const int &v48() const { return m_108.m_48; }
    const CarParkingSystemStubValueB &v52() const { return m_108.m_52; }
    const CarParkingSystemStubValueC &v68() const { return m_108.m_68; }
    const int &v84() const { return m_108.m_84; }
    const int &v88() const { return m_108.m_88; }
    const int &v92() const { return m_108.m_92; }
    const CarParkingSystemStubValueD &v96() const { return m_108.m_96; }
    const int &v108() const { return m_108.m_108; }
    const int &v112() const { return m_108.m_112; }
    const int &v116() const { return m_108.m_116; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarParkingSystemStubAttributes m_108;
    int m_228[16];
};

void CSPHCarParkingSystemStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_228[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_228[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_228[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_228[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_228[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_228[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_228[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_228[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_228[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_228[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_228[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_228[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_228[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_96 = v96();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_228[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_228[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_228[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarParkingSystemStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    }
}
