/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SoundStubValueA {
    SoundStubValueA &operator=(const SoundStubValueA &other) __asm__("FUN_091a9f8c");
    int m_0[2];
};

struct SoundStubValueB {
    SoundStubValueB &operator=(const SoundStubValueB &other) __asm__("FUN_091a9fe4");
    int m_0[2];
};

struct SoundStubValueC {
    SoundStubValueC &operator=(const SoundStubValueC &other) __asm__("FUN_091aa028");
    int m_0[2];
};

struct SoundStubValueD {
    SoundStubValueD &operator=(const SoundStubValueD &other) __asm__("FUN_091aa06c");
    int m_0[2];
};

struct SoundStubValueE {
    SoundStubValueE &operator=(const SoundStubValueE &other) __asm__("FUN_091aa0b0");
    int m_0[2];
};

struct SoundStubValueF {
    SoundStubValueF &operator=(const SoundStubValueF &other) __asm__("FUN_091aa138");
    int m_0[2];
};

struct SoundStubValueG {
    SoundStubValueG &operator=(const SoundStubValueG &other) __asm__("FUN_091aa17c");
    int m_0[2];
};

struct SoundStubValueH {
    SoundStubValueH &operator=(const SoundStubValueH &other) __asm__("FUN_091aa1c0");
    int m_0[2];
};

struct SoundStubValueI {
    SoundStubValueI &operator=(const SoundStubValueI &other) __asm__("FUN_091aa202");
    int m_0[2];
};

struct SoundStubValueJ {
    SoundStubValueJ &operator=(const SoundStubValueJ &other) __asm__("FUN_091a9f40");
    int m_0[3];
};

struct SoundStubValueK {
    SoundStubValueK &operator=(const SoundStubValueK &other) __asm__("FUN_091aa0f4");
    int m_0[2];
};

struct SoundStubValueL {
    SoundStubValueL &operator=(const SoundStubValueL &other) __asm__("FUN_091aa242");
    int m_0[2];
};

struct SoundStubValueM {
    SoundStubValueM &operator=(const SoundStubValueM &other) __asm__("FUN_091aa286");
    int m_0;
};

struct SoundStubValueN {
    SoundStubValueN &operator=(const SoundStubValueN &other) __asm__("FUN_091aa2f2");
    int m_0[12];
};

struct SoundStubValueO {
    SoundStubValueO &operator=(const SoundStubValueO &other) __asm__("FUN_091aa362");
    int m_0[7];
};

struct SoundStubAttributes {
    SoundStubValueJ m_0;
    SoundStubValueA m_12;
    SoundStubValueB m_20;
    SoundStubValueC m_28;
    SoundStubValueD m_36;
    SoundStubValueE m_44;
    SoundStubValueK m_52;
    SoundStubValueF m_60;
    SoundStubValueG m_68;
    SoundStubValueH m_76;
    SoundStubValueI m_84;
    SoundStubValueL m_92;
    SoundStubValueM m_100;
    SoundStubValueM m_104;
    SoundStubValueM m_108;
    SoundStubValueM m_112;
    SoundStubValueM m_116;
    SoundStubValueM m_120;
    SoundStubValueM m_124;
    SoundStubValueM m_128;
    int m_132;
    SoundStubValueN m_136;
    SoundStubValueO m_184;
    int m_212;
};

struct SoundStubMsg {
    char m_0[56];
    SoundStubAttributes m_56;
    SoundStubAttributes &attributes() { return m_56; }
};

class CSPHSoundStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091ab950");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SoundStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091ab500");
    void send(int client, SoundStubMsg *msg) __asm__("FUN_0806ed8c");
    const SoundStubValueJ &v0() const { return m_108.m_0; }
    const SoundStubValueA &v12() const { return m_108.m_12; }
    const SoundStubValueB &v20() const { return m_108.m_20; }
    const SoundStubValueC &v28() const { return m_108.m_28; }
    const SoundStubValueD &v36() const { return m_108.m_36; }
    const SoundStubValueE &v44() const { return m_108.m_44; }
    const SoundStubValueK &v52() const { return m_108.m_52; }
    const SoundStubValueF &v60() const { return m_108.m_60; }
    const SoundStubValueG &v68() const { return m_108.m_68; }
    const SoundStubValueH &v76() const { return m_108.m_76; }
    const SoundStubValueI &v84() const { return m_108.m_84; }
    const SoundStubValueL &v92() const { return m_108.m_92; }
    const SoundStubValueM &v100() const { return m_108.m_100; }
    const SoundStubValueM &v104() const { return m_108.m_104; }
    const SoundStubValueM &v108() const { return m_108.m_108; }
    const SoundStubValueM &v112() const { return m_108.m_112; }
    const SoundStubValueM &v116() const { return m_108.m_116; }
    const SoundStubValueM &v120() const { return m_108.m_120; }
    const SoundStubValueM &v124() const { return m_108.m_124; }
    const SoundStubValueM &v128() const { return m_108.m_128; }
    const int &v132() const { return m_108.m_132; }
    const SoundStubValueN &v136() const { return m_108.m_136; }
    const SoundStubValueO &v184() const { return m_108.m_184; }
    const int &v212() const { return m_108.m_212; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SoundStubAttributes m_108;
    int m_324[24];
};

void CSPHSoundStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000009:
        m_324[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_324[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_324[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_324[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_324[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_324[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_324[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_324[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_324[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_324[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_324[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_324[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_324[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_100 = v100();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_324[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_104 = v104();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_324[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_324[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_324[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_324[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_324[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_324[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_128 = v128();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_324[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_324[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_136 = v136();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_324[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_324[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            SoundStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_212 = v212();
            send(client, msg);
        }
        break;
    }
}
