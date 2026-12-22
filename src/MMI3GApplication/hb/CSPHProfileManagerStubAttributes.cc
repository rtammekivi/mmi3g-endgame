/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct ProfileManagerStubValueA {
    ProfileManagerStubValueA &operator=(const ProfileManagerStubValueA &other) __asm__("FUN_0919f6d0");
    int m_0[10];
};

struct ProfileManagerStubAttributes {
    int m_0;
    int m_4;
    ProfileManagerStubValueA m_8;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
};

struct ProfileManagerStubMsg {
    char m_0[56];
    ProfileManagerStubAttributes m_56;
    ProfileManagerStubAttributes &attributes() { return m_56; }
};

class CSPHProfileManagerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0919f710");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    ProfileManagerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0919edb4");
    void send(int client, ProfileManagerStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const ProfileManagerStubValueA &v8() const { return m_108.m_8; }
    const int &v48() const { return m_108.m_48; }
    const int &v52() const { return m_108.m_52; }
    const int &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const int &v68() const { return m_108.m_68; }
    const int &v72() const { return m_108.m_72; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    ProfileManagerStubAttributes m_108;
    int m_184[10];
};

void CSPHProfileManagerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_184[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_184[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_184[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_184[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_184[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_184[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_184[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_184[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_184[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_184[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            ProfileManagerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    }
}
