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

struct AccountStubFieldB {
    AccountStubFieldB &operator=(const AccountStubFieldB &other) __asm__("FUN_0872e990");
    int m_0[4];
};

struct AccountStubFieldC {
    AccountStubFieldC &operator=(const AccountStubFieldC &other) __asm__("FUN_0872eb58");
    int m_0[14];
};

struct AccountStubFieldD {
    AccountStubFieldD &operator=(const AccountStubFieldD &other) __asm__("FUN_0872ec68");
    int m_0[17];
};

struct AccountStubAttributes {
    AccountStubFieldD m_0;
    AccountStubFieldC m_68;
    int m_124;
    AccountStubFieldB m_128;
    int m_144;
    CHBPairList m_148;
    int m_164;
};

struct AccountStubMsg {
    char m_0[56];
    AccountStubAttributes m_56;
    AccountStubAttributes &attributes() { return m_56; }
};

class CHBAccountStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0872eca8");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    AccountStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0872e69c");
    void send(int client, AccountStubMsg *msg) __asm__("FUN_0806ed8c");
    const AccountStubFieldD &v0() const { return m_108.m_0; }
    const AccountStubFieldC &v68() const { return m_108.m_68; }
    const int &v124() const { return m_108.m_124; }
    const AccountStubFieldB &v128() const { return m_108.m_128; }
    const int &v144() const { return m_108.m_144; }
    const CHBPairList &v148() const { return m_108.m_148; }
    const int &v164() const { return m_108.m_164; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    AccountStubAttributes m_108;
    int m_276[7];
};

void CHBAccountStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_276[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_276[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_276[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_276[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_128 = v128();
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_276[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_144 = v144();
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_276[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_148 = v148();
            send(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_276[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            AccountStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    }
    }
}
