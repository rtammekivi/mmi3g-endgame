/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CarDriverAssistanceStubValueA {
    CarDriverAssistanceStubValueA &operator=(const CarDriverAssistanceStubValueA &other) __asm__("FUN_0915426c");
    int m_0[4];
};

struct CarDriverAssistanceStubValueB {
    CarDriverAssistanceStubValueB &operator=(const CarDriverAssistanceStubValueB &other) __asm__("FUN_091542f4");
    int m_0[6];
};

struct CarDriverAssistanceStubValueC {
    CarDriverAssistanceStubValueC &operator=(const CarDriverAssistanceStubValueC &other) __asm__("FUN_09154394");
    int m_0[4];
};

struct CarDriverAssistanceStubValueD {
    CarDriverAssistanceStubValueD &operator=(const CarDriverAssistanceStubValueD &other) __asm__("FUN_09154414");
    int m_0[2];
};

struct CarDriverAssistanceStubValueE {
    CarDriverAssistanceStubValueE &operator=(const CarDriverAssistanceStubValueE &other) __asm__("FUN_09154476");
    int m_0;
};

struct CarDriverAssistanceStubAttributes {
    CarDriverAssistanceStubValueB m_0;
    int m_24;
    int m_28;
    int m_32;
    CarDriverAssistanceStubValueA m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    CarDriverAssistanceStubValueC m_68;
    int m_84;
    int m_88;
    int m_92;
    CarDriverAssistanceStubValueD m_96;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    CarDriverAssistanceStubValueE m_120;
    int m_124;
};

struct CarDriverAssistanceStubMsg {
    char m_0[56];
    CarDriverAssistanceStubAttributes m_56;
    CarDriverAssistanceStubAttributes &attributes() { return m_56; }
};

class CSPHCarDriverAssistanceStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091512f0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarDriverAssistanceStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091512b0");
    void send(int client, CarDriverAssistanceStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarDriverAssistanceStubValueB &v0() const { return m_108.m_0; }
    const int &v24() const { return m_108.m_24; }
    const int &v28() const { return m_108.m_28; }
    const int &v32() const { return m_108.m_32; }
    const CarDriverAssistanceStubValueA &v36() const { return m_108.m_36; }
    const int &v52() const { return m_108.m_52; }
    const int &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const CarDriverAssistanceStubValueC &v68() const { return m_108.m_68; }
    const int &v84() const { return m_108.m_84; }
    const int &v88() const { return m_108.m_88; }
    const int &v92() const { return m_108.m_92; }
    const CarDriverAssistanceStubValueD &v96() const { return m_108.m_96; }
    const int &v104() const { return m_108.m_104; }
    const int &v108() const { return m_108.m_108; }
    const int &v112() const { return m_108.m_112; }
    const int &v116() const { return m_108.m_116; }
    const CarDriverAssistanceStubValueE &v120() const { return m_108.m_120; }
    const int &v124() const { return m_108.m_124; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarDriverAssistanceStubAttributes m_108;
    int m_236[20];
};

void CSPHCarDriverAssistanceStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000009:
        m_236[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_236[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_236[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_236[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_236[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_236[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_236[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_236[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_236[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_236[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_236[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_236[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_236[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_236[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_96 = v96();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_236[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_104 = v104();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_236[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_236[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_236[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_236[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_236[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarDriverAssistanceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    }
}
