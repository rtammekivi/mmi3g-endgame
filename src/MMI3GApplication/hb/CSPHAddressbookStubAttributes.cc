/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct AddressbookStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};

struct AddressbookStubMsg {
    char m_0[56];
    AddressbookStubAttributes m_56;
    AddressbookStubAttributes &attributes() { return m_56; }
};

class CSPHAddressbookStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09124b24");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    AddressbookStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09123e88");
    void send(int client, AddressbookStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    AddressbookStubAttributes m_108;
    int m_128[5];
};

void CSPHAddressbookStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_128[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            AddressbookStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_128[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            AddressbookStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_128[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            AddressbookStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_128[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            AddressbookStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_128[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            AddressbookStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    }
}
