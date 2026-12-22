/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MOSTInfoStubValueA {
    MOSTInfoStubValueA &operator=(const MOSTInfoStubValueA &other) __asm__("FUN_09194580");
    int m_0;
};

struct MOSTInfoStubAttributes {
    signed char m_0;
    int m_4;
    MOSTInfoStubValueA m_8;
};

struct MOSTInfoStubMsg {
    char m_0[56];
    MOSTInfoStubAttributes m_56;
    MOSTInfoStubAttributes &attributes() { return m_56; }
};

class CSPHMOSTInfoStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09194aa0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MOSTInfoStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09194818");
    void send(int client, MOSTInfoStubMsg *msg) __asm__("FUN_0806ed8c");
    const signed char &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const MOSTInfoStubValueA &v8() const { return m_108.m_8; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    MOSTInfoStubAttributes m_108;
    int m_120[3];
};

void CSPHMOSTInfoStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_120[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            MOSTInfoStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_120[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            MOSTInfoStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_120[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            MOSTInfoStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    }
}
