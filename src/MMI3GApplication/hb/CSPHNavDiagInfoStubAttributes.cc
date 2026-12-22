/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct NavDiagInfoStubAttributes {
    int m_0;
};

struct NavDiagInfoStubMsg {
    char m_0[56];
    NavDiagInfoStubAttributes m_56;
    NavDiagInfoStubAttributes &attributes() { return m_56; }
};

class CSPHNavDiagInfoStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09068f0c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    NavDiagInfoStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09068d90");
    void send(int client, NavDiagInfoStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    NavDiagInfoStubAttributes m_108;
    int m_112[1];
};

void CSPHNavDiagInfoStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_112[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            NavDiagInfoStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    }
}
