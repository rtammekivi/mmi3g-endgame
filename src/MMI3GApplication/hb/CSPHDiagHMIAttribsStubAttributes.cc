/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct DiagHMIAttribsStubValueA {
    DiagHMIAttribsStubValueA &operator=(const DiagHMIAttribsStubValueA &other) __asm__("FUN_0917694e");
    int m_0[7];
};

struct DiagHMIAttribsStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    DiagHMIAttribsStubValueA m_32;
    signed char m_60;
    int m_64;
    int m_68;
    int m_72;
};

struct DiagHMIAttribsStubMsg {
    char m_0[56];
    DiagHMIAttribsStubAttributes m_56;
    DiagHMIAttribsStubAttributes &attributes() { return m_56; }
};

class CSPHDiagHMIAttribsStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09174a68");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    DiagHMIAttribsStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09174a28");
    void send(int client, DiagHMIAttribsStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const int &v24() const { return m_108.m_24; }
    const int &v28() const { return m_108.m_28; }
    const DiagHMIAttribsStubValueA &v32() const { return m_108.m_32; }
    const signed char &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const int &v68() const { return m_108.m_68; }
    const int &v72() const { return m_108.m_72; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    DiagHMIAttribsStubAttributes m_108;
    int m_184[13];
};

void CSPHDiagHMIAttribsStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_184[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_184[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_184[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_184[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_184[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_184[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_184[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_184[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_184[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_184[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_184[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_184[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_184[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            DiagHMIAttribsStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    }
}
