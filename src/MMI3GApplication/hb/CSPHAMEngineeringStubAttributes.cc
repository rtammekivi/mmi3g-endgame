/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct AMEngineeringStubAttributes {
    signed char m_0;
    int m_4;
    int m_8;
    short m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
};

struct AMEngineeringStubMsg {
    char m_0[56];
    AMEngineeringStubAttributes m_56;
    AMEngineeringStubAttributes &attributes() { return m_56; }
};

class CSPHAMEngineeringStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09128a0c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    AMEngineeringStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091289cc");
    void send(int client, AMEngineeringStubMsg *msg) __asm__("FUN_0806ed8c");
    const signed char &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const short &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const int &v24() const { return m_108.m_24; }
    const int &v28() const { return m_108.m_28; }
    const int &v32() const { return m_108.m_32; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    AMEngineeringStubAttributes m_108;
    int m_144[9];
};

void CSPHAMEngineeringStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_144[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_144[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_144[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_144[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_144[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_144[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_144[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_144[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_144[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    }
}
