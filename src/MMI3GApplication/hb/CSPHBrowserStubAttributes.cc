/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct BrowserStubValueA {
    BrowserStubValueA &operator=(const BrowserStubValueA &other) __asm__("FUN_0913d74c");
    int m_0[8];
};

struct BrowserStubAttributes {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    BrowserStubValueA m_20;
};

struct BrowserStubMsg {
    char m_0[56];
    BrowserStubAttributes m_56;
    BrowserStubAttributes &attributes() { return m_56; }
};

class CSPHBrowserStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0913d78c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    BrowserStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0913d158");
    void send(int client, BrowserStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const CHBString &v4() const { return m_108.m_4; }
    const CHBString &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const BrowserStubValueA &v20() const { return m_108.m_20; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    BrowserStubAttributes m_108;
    int m_160[6];
};

void CSPHBrowserStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_160[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowserStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_160[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowserStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_160[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowserStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_160[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowserStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_160[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowserStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_160[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            BrowserStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    }
}
