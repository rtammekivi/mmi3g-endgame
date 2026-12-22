/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBBuffer {
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");
    int m_0[4];
};

struct SSSStubAttributes {
    int m_0;
    CHBBuffer m_4;
};

struct SSSStubMsg {
    char m_0[56];
    SSSStubAttributes m_56;
    SSSStubAttributes &attributes() { return m_56; }
};

class CSPHSSSStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091afd50");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SSSStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091afa18");
    void send(int client, SSSStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const CHBBuffer &v4() const { return m_108.m_4; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SSSStubAttributes m_108;
    int m_128[2];
};

void CSPHSSSStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_128[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SSSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_128[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SSSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    }
}
