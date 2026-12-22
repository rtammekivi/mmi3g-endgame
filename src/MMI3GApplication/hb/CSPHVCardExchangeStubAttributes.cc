/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct VCardExchangeStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
};

struct VCardExchangeStubMsg {
    char m_0[56];
    VCardExchangeStubAttributes m_56;
    VCardExchangeStubAttributes &attributes() { return m_56; }
};

class CSPHVCardExchangeStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091c3d48");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    VCardExchangeStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091c3a60");
    void send(int client, VCardExchangeStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const int &v24() const { return m_108.m_24; }
    const int &v28() const { return m_108.m_28; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    VCardExchangeStubAttributes m_108;
    int m_140[8];
};

void CSPHVCardExchangeStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_140[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_140[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_140[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_140[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_140[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_140[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_140[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_140[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            VCardExchangeStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    }
}
