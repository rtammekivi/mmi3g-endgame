/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct PlayerStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    char m_24;
    char m_25;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    char m_52;
    char m_53;
};

struct PlayerStubMsg {
    char m_0[56];
    PlayerStubAttributes m_56;
    PlayerStubAttributes &attributes() { return m_56; }
};

class CHBPlayerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0876a7d8");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    PlayerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0876a798");
    void send(int client, PlayerStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const char &v24() const { return m_108.m_24; }
    const char &v25() const { return m_108.m_25; }
    const int &v28() const { return m_108.m_28; }
    const int &v32() const { return m_108.m_32; }
    const int &v36() const { return m_108.m_36; }
    const int &v40() const { return m_108.m_40; }
    const int &v44() const { return m_108.m_44; }
    const int &v48() const { return m_108.m_48; }
    const char &v52() const { return m_108.m_52; }
    const char &v53() const { return m_108.m_53; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    PlayerStubAttributes m_108;
    int m_164[16];
};

void CHBPlayerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_164[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_164[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_164[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_164[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_164[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_164[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_164[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    }
    case 0xc0000007: {
        m_164[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_25 = v25();
            send(client, msg);
        }
        break;
    }
    case 0xc0000008: {
        m_164[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    }
    case 0xc0000009: {
        m_164[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    }
    case 0xc000000a: {
        m_164[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    }
    case 0xc000000b: {
        m_164[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    }
    case 0xc000000c: {
        m_164[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    }
    case 0xc000000d: {
        m_164[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    }
    case 0xc000000e: {
        m_164[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    }
    case 0xc000000f: {
        m_164[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            PlayerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_53 = v53();
            send(client, msg);
        }
        break;
    }
    }
}
