/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MedialistStubValueA {
    MedialistStubValueA &operator=(const MedialistStubValueA &other) __asm__("FUN_0918cd5c");
    int m_0[17];
};

struct MedialistStubValueB {
    MedialistStubValueB &operator=(const MedialistStubValueB &other) __asm__("FUN_0918ce30");
    int m_0[10];
};

struct MedialistStubValueC {
    MedialistStubValueC &operator=(const MedialistStubValueC &other) __asm__("FUN_0918cf04");
    int m_0[8];
};

struct MedialistStubAttributes {
    MedialistStubValueA m_0;
    MedialistStubValueB m_68;
    int m_108;
    int m_112;
    MedialistStubValueC m_116;
};

struct MedialistStubMsg {
    char m_0[56];
    MedialistStubAttributes m_56;
    MedialistStubAttributes &attributes() { return m_56; }
};

class CSPHMedialistStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0918cf44");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MedialistStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0918c964");
    void send(int client, MedialistStubMsg *msg) __asm__("FUN_0806ed8c");
    const MedialistStubValueA &v0() const { return m_108.m_0; }
    const MedialistStubValueB &v68() const { return m_108.m_68; }
    const int &v108() const { return m_108.m_108; }
    const int &v112() const { return m_108.m_112; }
    const MedialistStubValueC &v116() const { return m_108.m_116; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    MedialistStubAttributes m_108;
    int m_256[5];
};

void CSPHMedialistStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_256[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            MedialistStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_256[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            MedialistStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_256[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            MedialistStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_256[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            MedialistStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_256[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            MedialistStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    }
}
