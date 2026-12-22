/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBString {
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    int m_0;
};

struct CStringList {
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");
    int m_0[4];
};

struct BrowseStubFieldC {
    BrowseStubFieldC &operator=(const BrowseStubFieldC &other) __asm__("FUN_08728218");
    int m_0[9];
};

struct BrowseStubFieldD {
    BrowseStubFieldD &operator=(const BrowseStubFieldD &other) __asm__("FUN_0872ac54");
    int m_0[5];
};

struct BrowseStubAttributes {
    BrowseStubFieldD m_0;
    CStringList m_20;
    CStringList m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    BrowseStubFieldC m_76;
    CHBString m_112;
    BrowseStubFieldC m_116;
    char m_152;
};

struct BrowseStubMsg {
    char m_0[56];
    BrowseStubAttributes m_56;
    BrowseStubAttributes &attributes() { return m_56; }
};

class CHBBrowseStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0872ac94");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    BrowseStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_087297f4");
    void send(int client, BrowseStubMsg *msg) __asm__("FUN_0806ed8c");
    const BrowseStubFieldD &v0() const { return m_108.m_0; }
    const CStringList &v20() const { return m_108.m_20; }
    const CStringList &v36() const { return m_108.m_36; }
    const int &v52() const { return m_108.m_52; }
    const int &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const int &v68() const { return m_108.m_68; }
    const int &v72() const { return m_108.m_72; }
    const BrowseStubFieldC &v76() const { return m_108.m_76; }
    const CHBString &v112() const { return m_108.m_112; }
    const BrowseStubFieldC &v116() const { return m_108.m_116; }
    const char &v152() const { return m_108.m_152; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    BrowseStubAttributes m_108;
    int m_264[13];
};

void CHBBrowseStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_264[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_264[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_264[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_264[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_264[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_264[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_264[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    }
    case 0xc0000007: {
        m_264[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    }
    case 0xc0000008: {
        m_264[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    }
    case 0xc000000b: {
        m_264[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    }
    case 0xc0000009: {
        m_264[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    }
    case 0xc000000a: {
        m_264[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    }
    case 0xc000000c: {
        m_264[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowseStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    }
    }
}
