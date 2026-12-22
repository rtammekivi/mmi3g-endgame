/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBPairList {
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");
    int m_0[4];
};

struct SessionStubFieldB {
    SessionStubFieldB &operator=(const SessionStubFieldB &other) __asm__("FUN_0861f1d8");
    int m_0[5];
};

struct SessionStubFieldC {
    SessionStubFieldC &operator=(const SessionStubFieldC &other) __asm__("FUN_087253cc");
    int m_0[2];
};

struct SessionStubAttributes {
    SessionStubFieldC m_0;
    SessionStubFieldB m_8;
    int m_28;
    CHBPairList m_32;
    int m_48;
    CHBPairList m_52;
};

struct SessionStubMsg {
    char m_0[56];
    SessionStubAttributes m_56;
    SessionStubAttributes &attributes() { return m_56; }
};

class CHBSessionStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_087261b0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SessionStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_08725cc4");
    void send(int client, SessionStubMsg *msg) __asm__("FUN_0806ed8c");
    const SessionStubFieldC &v0() const { return m_108.m_0; }
    const SessionStubFieldB &v8() const { return m_108.m_8; }
    const int &v28() const { return m_108.m_28; }
    const CHBPairList &v32() const { return m_108.m_32; }
    const int &v48() const { return m_108.m_48; }
    const CHBPairList &v52() const { return m_108.m_52; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SessionStubAttributes m_108;
    int m_176[6];
};

void CHBSessionStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_176[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SessionStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_176[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SessionStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_176[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            SessionStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_176[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            SessionStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_176[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            SessionStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_176[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            SessionStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    }
    }
}
