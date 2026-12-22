/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct DABTunerEngineeringStubValueA {
    DABTunerEngineeringStubValueA &operator=(const DABTunerEngineeringStubValueA &other) __asm__("FUN_0916d548");
    int m_0[6];
};

struct DABTunerEngineeringStubValueB {
    DABTunerEngineeringStubValueB &operator=(const DABTunerEngineeringStubValueB &other) __asm__("FUN_0916d2d8");
    int m_0[5];
};

struct DABTunerEngineeringStubValueC {
    DABTunerEngineeringStubValueC &operator=(const DABTunerEngineeringStubValueC &other) __asm__("FUN_0916d3a4");
    int m_0[6];
};

struct DABTunerEngineeringStubValueD {
    DABTunerEngineeringStubValueD &operator=(const DABTunerEngineeringStubValueD &other) __asm__("FUN_0916d474");
    int m_0[15];
};

struct CHBLogDevInfo {
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");
    int m_0[4];
};

struct DABTunerEngineeringStubPair8 {
    int m_0[2];
};

struct DABTunerEngineeringStubRecord7 {
    char m_0[7];
};

struct DABTunerEngineeringStubRecord10 {
    char m_0[10];
};

struct DABTunerEngineeringStubRecord12 {
    char m_0[12];
};

struct DABTunerEngineeringStubAttributes {
    int m_0;
    DABTunerEngineeringStubRecord10 m_4;
    char m_pad14[2];
    DABTunerEngineeringStubRecord10 m_16;
    char m_pad26[2];
    signed char m_28;
    signed char m_29;
    int m_32;
    DABTunerEngineeringStubRecord12 m_36;
    DABTunerEngineeringStubRecord7 m_48;
    DABTunerEngineeringStubValueA m_56;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    DABTunerEngineeringStubPair8 m_100;
    int m_108;
    DABTunerEngineeringStubValueB m_112;
    DABTunerEngineeringStubValueC m_132;
    DABTunerEngineeringStubValueD m_156;
    signed char m_216;
    short m_218;
    int m_220;
    short m_224;
    int m_228;
    short m_232;
    CHBLogDevInfo m_236;
};

struct DABTunerEngineeringStubMsg {
    char m_0[56];
    DABTunerEngineeringStubAttributes m_56;
    DABTunerEngineeringStubAttributes &attributes() { return m_56; }
};

class CSPHDABTunerEngineeringStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0916d588");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    DABTunerEngineeringStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0916cd74");
    void send(int client, DABTunerEngineeringStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const DABTunerEngineeringStubRecord10 &v4() const { return m_108.m_4; }
    const DABTunerEngineeringStubRecord10 &v16() const { return m_108.m_16; }
    const signed char &v28() const { return m_108.m_28; }
    const signed char &v29() const { return m_108.m_29; }
    const int &v32() const { return m_108.m_32; }
    const DABTunerEngineeringStubRecord12 &v36() const { return m_108.m_36; }
    const DABTunerEngineeringStubRecord7 &v48() const { return m_108.m_48; }
    const DABTunerEngineeringStubValueA &v56() const { return m_108.m_56; }
    const int &v80() const { return m_108.m_80; }
    const int &v84() const { return m_108.m_84; }
    const int &v88() const { return m_108.m_88; }
    const int &v92() const { return m_108.m_92; }
    const int &v96() const { return m_108.m_96; }
    const DABTunerEngineeringStubPair8 &v100() const { return m_108.m_100; }
    const int &v108() const { return m_108.m_108; }
    const DABTunerEngineeringStubValueB &v112() const { return m_108.m_112; }
    const DABTunerEngineeringStubValueC &v132() const { return m_108.m_132; }
    const DABTunerEngineeringStubValueD &v156() const { return m_108.m_156; }
    const signed char &v216() const { return m_108.m_216; }
    const short &v218() const { return m_108.m_218; }
    const int &v220() const { return m_108.m_220; }
    const short &v224() const { return m_108.m_224; }
    const int &v228() const { return m_108.m_228; }
    const short &v232() const { return m_108.m_232; }
    const CHBLogDevInfo &v236() const { return m_108.m_236; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    DABTunerEngineeringStubAttributes m_108;
    int m_360[26];
};

void CSPHDABTunerEngineeringStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc000000c:
        m_360[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_360[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_360[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_360[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_360[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_29 = v29();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_360[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_360[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_360[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_360[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_360[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_360[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_360[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_360[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_360[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_96 = v96();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_360[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_100 = v100();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_360[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_360[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_360[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_360[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_360[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_216 = v216();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_360[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_218 = v218();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_360[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_220 = v220();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_360[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_224 = v224();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_360[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_228 = v228();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_360[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_232 = v232();
            send(client, msg);
        }
        break;
    case 0xc0000019:
        m_360[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_236 = v236();
            send(client, msg);
        }
        break;
    }
}
