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

struct BthsHmiCtrlStubValueA {
    BthsHmiCtrlStubValueA &operator=(const BthsHmiCtrlStubValueA &other) __asm__("FUN_0913f9b8");
    int m_0[7];
};

struct BthsHmiCtrlStubAttributes {
    int m_0;
    BthsHmiCtrlStubValueA m_4;
    int m_32;
    CHBString m_36;
};

struct BthsHmiCtrlStubMsg {
    char m_0[56];
    BthsHmiCtrlStubAttributes m_56;
    BthsHmiCtrlStubAttributes &attributes() { return m_56; }
};

class CSPHBthsHmiCtrlStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0914002c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    BthsHmiCtrlStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0913fe50");
    void send(int client, BthsHmiCtrlStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const BthsHmiCtrlStubValueA &v4() const { return m_108.m_4; }
    const int &v32() const { return m_108.m_32; }
    const CHBString &v36() const { return m_108.m_36; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    BthsHmiCtrlStubAttributes m_108;
    int m_148[4];
};

void CSPHBthsHmiCtrlStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_148[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            BthsHmiCtrlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_148[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            BthsHmiCtrlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_148[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            BthsHmiCtrlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_148[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            BthsHmiCtrlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    }
}
