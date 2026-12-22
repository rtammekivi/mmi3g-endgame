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

struct CHBBuffer {
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");
    int m_0[4];
};

struct TTSStubValueA {
    TTSStubValueA &operator=(const TTSStubValueA &other) __asm__("FUN_0873946a");
    int m_0[2];
};

struct TTSStubAttributes {
    TTSStubValueA m_0;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
    CHBBuffer m_28;
    CHBBuffer m_44;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
};

struct TTSStubMsg {
    char m_0[56];
    TTSStubAttributes m_56;
    TTSStubAttributes &attributes() { return m_56; }
};

class CSPHTTSStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091bc508");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    TTSStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091bbedc");
    void send(int client, TTSStubMsg *msg) __asm__("FUN_0806ed8c");
    const TTSStubValueA &v0() const { return m_108.m_0; }
    const CHBString &v8() const { return m_108.m_8; }
    const CHBString &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const int &v24() const { return m_108.m_24; }
    const CHBBuffer &v28() const { return m_108.m_28; }
    const CHBBuffer &v44() const { return m_108.m_44; }
    const int &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const int &v68() const { return m_108.m_68; }
    const int &v72() const { return m_108.m_72; }
    const int &v76() const { return m_108.m_76; }
    const int &v80() const { return m_108.m_80; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    TTSStubAttributes m_108;
    int m_192[14];
};

void CSPHTTSStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc000000d:
        m_192[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_192[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_192[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_192[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_192[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_192[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_192[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_192[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_192[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_192[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_192[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_192[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_192[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_192[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            TTSStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    }
}
