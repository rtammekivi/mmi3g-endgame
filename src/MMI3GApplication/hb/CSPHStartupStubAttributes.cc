/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct StartupStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
};

struct StartupStubMsg {
    char m_0[56];
    StartupStubAttributes m_56;
    StartupStubAttributes &attributes() { return m_56; }
};

class CSPHStartupStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091b1610");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    StartupStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091b1530");
    void send(int client, StartupStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const int &v24() const { return m_108.m_24; }
    const int &v28() const { return m_108.m_28; }
    const int &v32() const { return m_108.m_32; }
    const int &v36() const { return m_108.m_36; }
    const int &v40() const { return m_108.m_40; }
    const int &v44() const { return m_108.m_44; }
    const int &v48() const { return m_108.m_48; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    StartupStubAttributes m_108;
    int m_160[13];
};

void CSPHStartupStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc000000b:
        m_160[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_160[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_160[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_160[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_160[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_160[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_160[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_160[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_160[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_160[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_160[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_160[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_160[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            StartupStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    }
}
