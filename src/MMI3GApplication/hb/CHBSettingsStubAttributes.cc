/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SettingsStubRange {
    SettingsStubRange &operator=(const SettingsStubRange &other) __asm__("FUN_0870790a");
    int m_0[3];
};

struct SettingsStubFlags {
    SettingsStubFlags &operator=(const SettingsStubFlags &other) __asm__("FUN_08707966");
    int m_0[3];
};

struct SettingsStubAttributes {
    SettingsStubRange m_0;
    SettingsStubFlags m_12;
};

struct SettingsStubMsg {
    char m_0[56];
    SettingsStubAttributes m_56;
    SettingsStubAttributes &attributes() { return m_56; }
};

class CHBSettingsStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_08707c90");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SettingsStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_08707c50");
    void send(int client, SettingsStubMsg *msg) __asm__("FUN_0806ed8c");
    const SettingsStubRange &range() const { return m_108.m_0; }
    const SettingsStubFlags &flags() const { return m_108.m_12; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SettingsStubAttributes m_108;
    int m_132[2];
};

void CHBSettingsStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_132[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SettingsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = range();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_132[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SettingsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = flags();
            send(client, msg);
        }
        break;
    }
    }
}
