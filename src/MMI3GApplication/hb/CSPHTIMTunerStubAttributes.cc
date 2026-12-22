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

struct TIMTunerStubValueA {
    TIMTunerStubValueA &operator=(const TIMTunerStubValueA &other) __asm__("FUN_091b854c");
    int m_0[7];
};

struct TIMTunerStubValueB {
    TIMTunerStubValueB &operator=(const TIMTunerStubValueB &other) __asm__("FUN_091b83e0");
    int m_0[5];
};

struct TIMTunerStubRecord6 {
    char m_0[6];
};

struct TIMTunerStubRecord2 {
    char m_0[2];
};

struct TIMTunerStubPair8 {
    int m_0[2];
};

struct TIMTunerStubAttributes {
    TIMTunerStubValueA m_0;
    TIMTunerStubValueB m_28;
    TIMTunerStubRecord6 m_48;
    char m_pad54[2];
    TIMTunerStubRecord2 m_56;
    int m_60;
    TIMTunerStubPair8 m_64;
};

struct TIMTunerStubMsg {
    char m_0[56];
    TIMTunerStubAttributes m_56;
    TIMTunerStubAttributes &attributes() { return m_56; }
};

class CSPHTIMTunerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091b858c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    TIMTunerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091b80a0");
    void send(int client, TIMTunerStubMsg *msg) __asm__("FUN_0806ed8c");
    const TIMTunerStubValueA &v0() const { return m_108.m_0; }
    const TIMTunerStubValueB &v28() const { return m_108.m_28; }
    const TIMTunerStubRecord6 &v48() const { return m_108.m_48; }
    const TIMTunerStubRecord2 &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const TIMTunerStubPair8 &v64() const { return m_108.m_64; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    TIMTunerStubAttributes m_108;
    int m_180[6];
};

void CSPHTIMTunerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_180[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_180[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_180[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_180[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_180[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_180[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    }
}
