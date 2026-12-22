/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct PhonebookDownloadCtrlStubAttributes {
    int m_0;
    int m_4;
};

struct PhonebookDownloadCtrlStubMsg {
    char m_0[56];
    PhonebookDownloadCtrlStubAttributes m_56;
    PhonebookDownloadCtrlStubAttributes &attributes() { return m_56; }
};

class CSPPhonebookDownloadCtrlStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091cb180");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    PhonebookDownloadCtrlStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091cae44");
    void send(int client, PhonebookDownloadCtrlStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    PhonebookDownloadCtrlStubAttributes m_108;
    int m_116[2];
};

void CSPPhonebookDownloadCtrlStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_116[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            PhonebookDownloadCtrlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_116[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            PhonebookDownloadCtrlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    }
}
