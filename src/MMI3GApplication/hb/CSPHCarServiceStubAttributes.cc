/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBReportData {
    CHBReportData &operator=(const CHBReportData &other) __asm__("FUN_08086194");
    int m_0[4];
};

struct CarServiceStubValueA {
    CarServiceStubValueA &operator=(const CarServiceStubValueA &other) __asm__("FUN_0915fbc8");
    int m_0[14];
};

struct CarServiceStubValueB {
    CarServiceStubValueB &operator=(const CarServiceStubValueB &other) __asm__("FUN_0915fcf4");
    int m_0[4];
};

struct CarServiceStubValueC {
    CarServiceStubValueC &operator=(const CarServiceStubValueC &other) __asm__("FUN_0915fd8a");
    int m_0;
};

struct CarServiceStubValueD {
    CarServiceStubValueD &operator=(const CarServiceStubValueD &other) __asm__("FUN_0915fe00");
    int m_0[5];
};

struct CarServiceStubAttributes {
    int m_0;
    signed char m_4;
    CHBReportData m_8;
    CarServiceStubValueA m_24;
    int m_80;
    int m_84;
    CarServiceStubValueB m_88;
    CarServiceStubValueC m_104;
    int m_108;
    int m_112;
    short m_116;
    short m_118;
    int m_120;
    CarServiceStubValueD m_124;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
};

struct CarServiceStubMsg {
    char m_0[56];
    CarServiceStubAttributes m_56;
    CarServiceStubAttributes &attributes() { return m_56; }
};

class CSPHCarServiceStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09160c30");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarServiceStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091609b8");
    void send(int client, CarServiceStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const signed char &v4() const { return m_108.m_4; }
    const CHBReportData &v8() const { return m_108.m_8; }
    const CarServiceStubValueA &v24() const { return m_108.m_24; }
    const int &v80() const { return m_108.m_80; }
    const int &v84() const { return m_108.m_84; }
    const CarServiceStubValueB &v88() const { return m_108.m_88; }
    const CarServiceStubValueC &v104() const { return m_108.m_104; }
    const int &v108() const { return m_108.m_108; }
    const int &v112() const { return m_108.m_112; }
    const short &v116() const { return m_108.m_116; }
    const short &v118() const { return m_108.m_118; }
    const int &v120() const { return m_108.m_120; }
    const CarServiceStubValueD &v124() const { return m_108.m_124; }
    const int &v144() const { return m_108.m_144; }
    const int &v148() const { return m_108.m_148; }
    const int &v152() const { return m_108.m_152; }
    const int &v156() const { return m_108.m_156; }
    const int &v160() const { return m_108.m_160; }
    const int &v164() const { return m_108.m_164; }
    const int &v168() const { return m_108.m_168; }
    const int &v172() const { return m_108.m_172; }
    const int &v176() const { return m_108.m_176; }
    const int &v180() const { return m_108.m_180; }
    const int &v184() const { return m_108.m_184; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarServiceStubAttributes m_108;
    int m_296[25];
};

void CSPHCarServiceStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_296[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_296[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_296[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_296[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_296[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_296[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_296[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_296[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_104 = v104();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_296[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_296[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_296[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_296[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_118 = v118();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_296[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_296[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_296[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_144 = v144();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_296[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_148 = v148();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_296[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_296[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_296[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_160 = v160();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_296[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_296[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_168 = v168();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_296[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_172 = v172();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_296[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_296[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_296[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarServiceStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    }
}
