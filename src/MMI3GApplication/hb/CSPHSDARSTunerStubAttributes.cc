/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SDARSTunerStubValueA {
    SDARSTunerStubValueA &operator=(const SDARSTunerStubValueA &other) __asm__("FUN_0907a6d8");
    int m_0[5];
};

struct SDARSTunerStubValueB {
    SDARSTunerStubValueB &operator=(const SDARSTunerStubValueB &other) __asm__("FUN_0871bf3c");
    int m_0[8];
};

struct SDARSTunerStubValueC {
    SDARSTunerStubValueC &operator=(const SDARSTunerStubValueC &other) __asm__("FUN_0871c0b8");
    int m_0[6];
};

struct SDARSTunerStubValueD {
    SDARSTunerStubValueD &operator=(const SDARSTunerStubValueD &other) __asm__("FUN_0907aaa4");
    int m_0[8];
};

struct SDARSTunerStubRecord20 {
    int m_0[5];
};

struct SDARSTunerStubRecord12 {
    int m_0[3];
};

struct SDARSTunerStubRecord28 {
    int m_0[7];
};

struct SDARSTunerStubRecord32 {
    int m_0[8];
};

struct SDARSTunerStubAttributes {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    SDARSTunerStubRecord20 m_12;
    SDARSTunerStubRecord28 m_32;
    SDARSTunerStubRecord32 m_60;
    SDARSTunerStubRecord12 m_92;
    SDARSTunerStubValueA m_104;
    SDARSTunerStubValueB m_124;
    SDARSTunerStubValueC m_156;
    SDARSTunerStubValueD m_180;
    int m_212;
};

struct SDARSTunerStubMsg {
    char m_0[56];
    SDARSTunerStubAttributes m_56;
    SDARSTunerStubAttributes &attributes() { return m_56; }
};

class CSPHSDARSTunerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091a1ee0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SDARSTunerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091a1b98");
    void send(int client, SDARSTunerStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const CHBString &v4() const { return m_108.m_4; }
    const CHBString &v8() const { return m_108.m_8; }
    const SDARSTunerStubRecord20 &v12() const { return m_108.m_12; }
    const SDARSTunerStubRecord28 &v32() const { return m_108.m_32; }
    const SDARSTunerStubRecord32 &v60() const { return m_108.m_60; }
    const SDARSTunerStubRecord12 &v92() const { return m_108.m_92; }
    const SDARSTunerStubValueA &v104() const { return m_108.m_104; }
    const SDARSTunerStubValueB &v124() const { return m_108.m_124; }
    const SDARSTunerStubValueC &v156() const { return m_108.m_156; }
    const SDARSTunerStubValueD &v180() const { return m_108.m_180; }
    const int &v212() const { return m_108.m_212; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SDARSTunerStubAttributes m_108;
    int m_324[12];
};

void CSPHSDARSTunerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_324[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_324[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_324[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_324[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_324[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_324[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_324[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_324[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_104 = v104();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_324[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_324[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_324[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_324[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_212 = v212();
            send(client, msg);
        }
        break;
    }
}
