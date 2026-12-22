/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct TIMTunerEngineeringStubValueA {
    TIMTunerEngineeringStubValueA &operator=(const TIMTunerEngineeringStubValueA &other) __asm__("FUN_091ba6c4");
    int m_0[5];
};

struct TIMTunerEngineeringStubAttributes {
    TIMTunerEngineeringStubValueA m_0;
    int m_20;
};

struct TIMTunerEngineeringStubMsg {
    char m_0[56];
    TIMTunerEngineeringStubAttributes m_56;
    TIMTunerEngineeringStubAttributes &attributes() { return m_56; }
};

class CSPHTIMTunerEngineeringStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091ba704");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    TIMTunerEngineeringStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091ba4b0");
    void send(int client, TIMTunerEngineeringStubMsg *msg) __asm__("FUN_0806ed8c");
    const TIMTunerEngineeringStubValueA &v0() const { return m_108.m_0; }
    const int &v20() const { return m_108.m_20; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    TIMTunerEngineeringStubAttributes m_108;
    int m_132[2];
};

void CSPHTIMTunerEngineeringStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_132[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_132[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            TIMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    }
}
