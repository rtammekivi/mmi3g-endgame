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

struct SMSStubValueA {
    SMSStubValueA &operator=(const SMSStubValueA &other) __asm__("FUN_091a5ea8");
    int m_0[3];
};

struct SMSStubValueB {
    SMSStubValueB &operator=(const SMSStubValueB &other) __asm__("FUN_08964040");
    int m_0[5];
};

struct SMSStubValueC {
    SMSStubValueC &operator=(const SMSStubValueC &other) __asm__("FUN_08964190");
    int m_0[12];
};

struct SMSStubAttributes {
    int m_0;
    SMSStubValueA m_4;
    SMSStubValueB m_16;
    SMSStubValueC m_36;
    int m_84;
    CHBString m_88;
    int m_92;
};

struct SMSStubMsg {
    char m_0[56];
    SMSStubAttributes m_56;
    SMSStubAttributes &attributes() { return m_56; }
};

class CSPHSMSStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091a77ac");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SMSStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091a6dcc");
    void send(int client, SMSStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const SMSStubValueA &v4() const { return m_108.m_4; }
    const SMSStubValueB &v16() const { return m_108.m_16; }
    const SMSStubValueC &v36() const { return m_108.m_36; }
    const int &v84() const { return m_108.m_84; }
    const CHBString &v88() const { return m_108.m_88; }
    const int &v92() const { return m_108.m_92; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SMSStubAttributes m_108;
    int m_204[7];
};

void CSPHSMSStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_204[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_204[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_204[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_204[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_204[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_204[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_204[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            SMSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    }
}
