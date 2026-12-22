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

struct MediaRecorderStubValueA {
    MediaRecorderStubValueA &operator=(const MediaRecorderStubValueA &other) __asm__("FUN_0918ec96");
    int m_0[3];
};

struct MediaRecorderStubValueB {
    MediaRecorderStubValueB &operator=(const MediaRecorderStubValueB &other) __asm__("FUN_08928458");
    int m_0[11];
};

struct MediaRecorderStubValueC {
    MediaRecorderStubValueC &operator=(const MediaRecorderStubValueC &other) __asm__("FUN_08928358");
    int m_0[9];
};

struct MediaRecorderStubValueD {
    MediaRecorderStubValueD &operator=(const MediaRecorderStubValueD &other) __asm__("FUN_08780c34");
    int m_0[10];
};

struct MediaRecorderStubValueE {
    MediaRecorderStubValueE &operator=(const MediaRecorderStubValueE &other) __asm__("FUN_0918ed14");
    int m_0[6];
};

struct MediaRecorderStubValueF {
    MediaRecorderStubValueF &operator=(const MediaRecorderStubValueF &other) __asm__("FUN_0918edb4");
    int m_0[4];
};

struct MediaRecorderStubValueG {
    MediaRecorderStubValueG &operator=(const MediaRecorderStubValueG &other) __asm__("FUN_0918ee58");
    int m_0[8];
};

struct MediaRecorderStubValueH {
    MediaRecorderStubValueH &operator=(const MediaRecorderStubValueH &other) __asm__("FUN_0918eee0");
    int m_0[8];
};

struct MediaRecorderStubValueI {
    MediaRecorderStubValueI &operator=(const MediaRecorderStubValueI &other) __asm__("FUN_0918ef7c");
    int m_0[4];
};

struct MediaRecorderStubAttributes {
    MediaRecorderStubValueC m_0;
    MediaRecorderStubValueB m_36;
    int m_80;
    MediaRecorderStubValueA m_84;
    MediaRecorderStubValueD m_96;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    MediaRecorderStubValueE m_152;
    CHBString m_176;
    CHBString m_180;
    MediaRecorderStubValueF m_184;
    MediaRecorderStubValueG m_200;
    MediaRecorderStubValueH m_232;
    MediaRecorderStubValueI m_264;
    int m_280;
    int m_284;
};

struct MediaRecorderStubMsg {
    char m_0[56];
    MediaRecorderStubAttributes m_56;
    MediaRecorderStubAttributes &attributes() { return m_56; }
};

class CSPHMediaRecorderStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0918fd04");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MediaRecorderStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0918f558");
    void send(int client, MediaRecorderStubMsg *msg) __asm__("FUN_0806ed8c");
    const MediaRecorderStubValueC &v0() const { return m_108.m_0; }
    const MediaRecorderStubValueB &v36() const { return m_108.m_36; }
    const int &v80() const { return m_108.m_80; }
    const MediaRecorderStubValueA &v84() const { return m_108.m_84; }
    const MediaRecorderStubValueD &v96() const { return m_108.m_96; }
    const int &v136() const { return m_108.m_136; }
    const int &v140() const { return m_108.m_140; }
    const int &v144() const { return m_108.m_144; }
    const int &v148() const { return m_108.m_148; }
    const MediaRecorderStubValueE &v152() const { return m_108.m_152; }
    const CHBString &v176() const { return m_108.m_176; }
    const CHBString &v180() const { return m_108.m_180; }
    const MediaRecorderStubValueF &v184() const { return m_108.m_184; }
    const MediaRecorderStubValueG &v200() const { return m_108.m_200; }
    const MediaRecorderStubValueH &v232() const { return m_108.m_232; }
    const MediaRecorderStubValueI &v264() const { return m_108.m_264; }
    const int &v280() const { return m_108.m_280; }
    const int &v284() const { return m_108.m_284; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    MediaRecorderStubAttributes m_108;
    int m_396[18];
};

void CSPHMediaRecorderStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000003:
        m_396[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_396[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_396[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_396[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_396[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_96 = v96();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_396[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_136 = v136();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_396[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_140 = v140();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_396[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_144 = v144();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_396[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_148 = v148();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_396[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_396[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_396[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_396[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_396[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_200 = v200();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_396[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_232 = v232();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_396[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_264 = v264();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_396[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_280 = v280();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_396[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_284 = v284();
            send(client, msg);
        }
        break;
    }
}
