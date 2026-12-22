/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CMostDeviceInfo {
    CMostDeviceInfo &operator=(const CMostDeviceInfo &other) __asm__("FUN_087366bc");
    int m_0[4];
};

struct CFieldC {
    CFieldC &operator=(const CFieldC &other) __asm__("FUN_0873680a");
    int m_0[2];
};

struct CFieldD {
    CFieldD &operator=(const CFieldD &other) __asm__("FUN_08736b74");
    int m_0[4];
};

struct CFieldE {
    CFieldE &operator=(const CFieldE &other) __asm__("FUN_0873688c");
    int m_0[3];
};

struct CFieldG {
    CFieldG &operator=(const CFieldG &other) __asm__("FUN_08732f30");
    int m_0[11];
};

struct CFieldH {
    CFieldH &operator=(const CFieldH &other) __asm__("FUN_0873307c");
    int m_0[5];
};

struct CFieldF {
    CFieldF &operator=(const CFieldF &other) __asm__("FUN_08736984");
    int m_0[10];
};

struct CFieldI {
    CFieldI &operator=(const CFieldI &other) __asm__("FUN_087371fc");
    int m_0[22];
};

struct CFieldB {
    CFieldB &operator=(const CFieldB &other) __asm__("FUN_0873678e");
    int m_0[2];
};

struct CFieldJ {
    CFieldJ &operator=(const CFieldJ &other) __asm__("FUN_08736b08");
    int m_0[3];
};

struct CHBBuffer {
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");
    int m_0[4];
};

struct TelephonyStubAttributes {
    CMostDeviceInfo m_0;
    int m_16;
    CFieldB m_20;
    CFieldC m_28;
    int m_36;
    CFieldD m_40;
    CFieldE m_56;
    int m_68;
    CFieldF m_72;
    CFieldG m_112;
    CFieldH m_156;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    CFieldI m_192;
    CFieldJ m_280;
    int m_292;
    int m_296;
    CHBBuffer m_300;
    int m_316;
};

struct TelephonyStubMsg {
    char m_0[56];
    TelephonyStubAttributes m_56;
    TelephonyStubAttributes &attributes() { return m_56; }
};

class CSPHTelephonyStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091b39c0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    TelephonyStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091b25a0");
    void send(int client, TelephonyStubMsg *msg) __asm__("FUN_0806ed8c");
    const CMostDeviceInfo &v0() const { return m_108.m_0; }
    const int &v16() const { return m_108.m_16; }
    const CFieldB &v20() const { return m_108.m_20; }
    const CFieldC &v28() const { return m_108.m_28; }
    const int &v36() const { return m_108.m_36; }
    const CFieldD &v40() const { return m_108.m_40; }
    const CFieldE &v56() const { return m_108.m_56; }
    const int &v68() const { return m_108.m_68; }
    const CFieldF &v72() const { return m_108.m_72; }
    const CFieldG &v112() const { return m_108.m_112; }
    const CFieldH &v156() const { return m_108.m_156; }
    const int &v176() const { return m_108.m_176; }
    const int &v180() const { return m_108.m_180; }
    const int &v184() const { return m_108.m_184; }
    const int &v188() const { return m_108.m_188; }
    const CFieldI &v192() const { return m_108.m_192; }
    const CFieldJ &v280() const { return m_108.m_280; }
    const int &v292() const { return m_108.m_292; }
    const int &v296() const { return m_108.m_296; }
    const CHBBuffer &v300() const { return m_108.m_300; }
    const int &v316() const { return m_108.m_316; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    TelephonyStubAttributes m_108;
    int m_428[21];
};

void CSPHTelephonyStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_428[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_428[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_428[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_428[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_428[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_428[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_428[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_428[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_428[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_428[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_428[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_428[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_428[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_428[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_428[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_188 = v188();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_428[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_192 = v192();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_428[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_280 = v280();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_428[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_292 = v292();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_428[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_296 = v296();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_428[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_300 = v300();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_428[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            TelephonyStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_316 = v316();
            send(client, msg);
        }
        break;
    }
}
