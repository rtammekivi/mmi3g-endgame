/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CallListsStubValueA {
    CallListsStubValueA &operator=(const CallListsStubValueA &other) __asm__("FUN_08985b70");
    int m_0[9];
};

struct CallListsStubAttributes {
    int m_0;
    CallListsStubValueA m_4;
    CallListsStubValueA m_40;
    CallListsStubValueA m_76;
    CallListsStubValueA m_112;
    CallListsStubValueA m_148;
    CallListsStubValueA m_184;
    int m_220;
    int m_224;
};

struct CallListsStubMsg {
    char m_0[56];
    CallListsStubAttributes m_56;
    CallListsStubAttributes &attributes() { return m_56; }
};

class CSPHCallListsStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091420a4");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CallListsStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09141dd8");
    void send(int client, CallListsStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const CallListsStubValueA &v4() const { return m_108.m_4; }
    const CallListsStubValueA &v40() const { return m_108.m_40; }
    const CallListsStubValueA &v76() const { return m_108.m_76; }
    const CallListsStubValueA &v112() const { return m_108.m_112; }
    const CallListsStubValueA &v148() const { return m_108.m_148; }
    const CallListsStubValueA &v184() const { return m_108.m_184; }
    const int &v220() const { return m_108.m_220; }
    const int &v224() const { return m_108.m_224; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CallListsStubAttributes m_108;
    int m_336[9];
};

void CSPHCallListsStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_336[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_336[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_336[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_336[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_336[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_336[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_148 = v148();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_336[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_336[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_220 = v220();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_336[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CallListsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_224 = v224();
            send(client, msg);
        }
        break;
    }
}
