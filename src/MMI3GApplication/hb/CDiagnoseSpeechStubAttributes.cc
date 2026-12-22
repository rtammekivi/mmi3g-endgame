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

struct DiagnoseSpeechStubAttributes {
    CHBString m_0;
    CHBString m_4;
    int m_8;
    CHBBuffer m_12;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBBuffer m_40;
    CHBString m_56;
    CHBBuffer m_60;
    short m_76;
    short m_78;
    short m_80;
};

struct DiagnoseSpeechStubMsg {
    char m_0[56];
    DiagnoseSpeechStubAttributes m_56;
    DiagnoseSpeechStubAttributes &attributes() { return m_56; }
};

class CDiagnoseSpeechStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09084130");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    DiagnoseSpeechStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09083a78");
    void send(int client, DiagnoseSpeechStubMsg *msg) __asm__("FUN_0806ed8c");
    const CHBString &v0() const { return m_108.m_0; }
    const CHBString &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const CHBBuffer &v12() const { return m_108.m_12; }
    const CHBString &v28() const { return m_108.m_28; }
    const CHBString &v32() const { return m_108.m_32; }
    const CHBString &v36() const { return m_108.m_36; }
    const CHBBuffer &v40() const { return m_108.m_40; }
    const CHBString &v56() const { return m_108.m_56; }
    const CHBBuffer &v60() const { return m_108.m_60; }
    const short &v76() const { return m_108.m_76; }
    const short &v78() const { return m_108.m_78; }
    const short &v80() const { return m_108.m_80; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    DiagnoseSpeechStubAttributes m_108;
    int m_192[13];
};

void CDiagnoseSpeechStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_192[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_192[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_192[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_192[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_192[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_192[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_192[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_192[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_192[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_192[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_192[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_192[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_78 = v78();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_192[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagnoseSpeechStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    }
}
