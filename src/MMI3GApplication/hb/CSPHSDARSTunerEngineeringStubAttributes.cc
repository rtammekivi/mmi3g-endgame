/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SDARSTunerEngineeringStubValueA {
    SDARSTunerEngineeringStubValueA &operator=(const SDARSTunerEngineeringStubValueA &other) __asm__("FUN_091a2f08");
    int m_0[6];
};

struct SDARSTunerEngineeringStubRecord4 {
    char m_0[4];
};

struct SDARSTunerEngineeringStubRecord8 {
    char m_0[8];
};

struct SDARSTunerEngineeringStubAttributes {
    int m_0;
    SDARSTunerEngineeringStubRecord4 m_4;
    SDARSTunerEngineeringStubRecord8 m_8;
    SDARSTunerEngineeringStubValueA m_16;
};

struct SDARSTunerEngineeringStubMsg {
    char m_0[56];
    SDARSTunerEngineeringStubAttributes m_56;
    SDARSTunerEngineeringStubAttributes &attributes() { return m_56; }
};

class CSPHSDARSTunerEngineeringStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091a2f48");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    SDARSTunerEngineeringStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091a2c98");
    void send(int client, SDARSTunerEngineeringStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const SDARSTunerEngineeringStubRecord4 &v4() const { return m_108.m_4; }
    const SDARSTunerEngineeringStubRecord8 &v8() const { return m_108.m_8; }
    const SDARSTunerEngineeringStubValueA &v16() const { return m_108.m_16; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    SDARSTunerEngineeringStubAttributes m_108;
    int m_148[4];
};

void CSPHSDARSTunerEngineeringStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_148[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_148[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_148[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_148[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            SDARSTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    }
}
