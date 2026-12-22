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

struct TunerAnnouncementStubAttributes {
    short m_0;
    short m_2;
    int m_4;
    CHBString m_8;
};

struct TunerAnnouncementStubMsg {
    char m_0[56];
    TunerAnnouncementStubAttributes m_56;
    TunerAnnouncementStubAttributes &attributes() { return m_56; }
};

class CSPHTunerAnnouncementStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091bd4b8");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    TunerAnnouncementStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091bd478");
    void send(int client, TunerAnnouncementStubMsg *msg) __asm__("FUN_0806ed8c");
    const short &v0() const { return m_108.m_0; }
    const short &v2() const { return m_108.m_2; }
    const int &v4() const { return m_108.m_4; }
    const CHBString &v8() const { return m_108.m_8; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    TunerAnnouncementStubAttributes m_108;
    int m_120[4];
};

void CSPHTunerAnnouncementStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_120[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            TunerAnnouncementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_120[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            TunerAnnouncementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_2 = v2();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_120[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            TunerAnnouncementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_120[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            TunerAnnouncementStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    }
}
