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

struct CarKombiStubValueA {
    CarKombiStubValueA &operator=(const CarKombiStubValueA &other) __asm__("FUN_0915485e");
    int m_0[5];
};

struct CarKombiStubValueB {
    CarKombiStubValueB &operator=(const CarKombiStubValueB &other) __asm__("FUN_091548f2");
    int m_0[5];
};

struct CarKombiStubValueC {
    CarKombiStubValueC &operator=(const CarKombiStubValueC &other) __asm__("FUN_091549e8");
    int m_0;
};

struct CarKombiStubValueD {
    CarKombiStubValueD &operator=(const CarKombiStubValueD &other) __asm__("FUN_09154a98");
    int m_0[2];
};

struct CarKombiStubValueE {
    CarKombiStubValueE &operator=(const CarKombiStubValueE &other) __asm__("FUN_09154b6c");
    int m_0[7];
};

struct CarKombiStubValueF {
    CarKombiStubValueF &operator=(const CarKombiStubValueF &other) __asm__("FUN_09154c46");
    int m_0[16];
};

struct CarKombiStubValueG {
    CarKombiStubValueG &operator=(const CarKombiStubValueG &other) __asm__("FUN_09154e16");
    int m_0[3];
};

struct CarKombiStubValueH {
    CarKombiStubValueH &operator=(const CarKombiStubValueH &other) __asm__("FUN_09154eb2");
    int m_0[4];
};

struct CarKombiStubValueI {
    CarKombiStubValueI &operator=(const CarKombiStubValueI &other) __asm__("FUN_09154f3a");
    int m_0[6];
};

struct CarKombiStubValueJ {
    CarKombiStubValueJ &operator=(const CarKombiStubValueJ &other) __asm__("FUN_09154fea");
    int m_0[12];
};

struct CarKombiStubValueK {
    CarKombiStubValueK &operator=(const CarKombiStubValueK &other) __asm__("FUN_0915510c");
    int m_0[16];
};

struct CarKombiStubAttributes {
    CarKombiStubValueA m_0;
    CarKombiStubValueB m_20;
    CarKombiStubValueC m_40;
    CarKombiStubValueD m_44;
    CarKombiStubValueE m_52;
    CarKombiStubValueF m_80;
    CarKombiStubValueG m_144;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    CarKombiStubValueH m_196;
    CarKombiStubValueI m_212;
    CarKombiStubValueJ m_236;
    CarKombiStubValueK m_284;
    CHBString m_348;
    int m_352;
};

struct CarKombiStubMsg {
    char m_0[56];
    CarKombiStubAttributes m_56;
    CarKombiStubAttributes &attributes() { return m_56; }
};

class CSPHCarKombiStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0915625c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarKombiStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0915621c");
    void send(int client, CarKombiStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarKombiStubValueA &v0() const { return m_108.m_0; }
    const CarKombiStubValueB &v20() const { return m_108.m_20; }
    const CarKombiStubValueC &v40() const { return m_108.m_40; }
    const CarKombiStubValueD &v44() const { return m_108.m_44; }
    const CarKombiStubValueE &v52() const { return m_108.m_52; }
    const CarKombiStubValueF &v80() const { return m_108.m_80; }
    const CarKombiStubValueG &v144() const { return m_108.m_144; }
    const int &v156() const { return m_108.m_156; }
    const int &v160() const { return m_108.m_160; }
    const int &v164() const { return m_108.m_164; }
    const int &v168() const { return m_108.m_168; }
    const int &v172() const { return m_108.m_172; }
    const int &v176() const { return m_108.m_176; }
    const int &v180() const { return m_108.m_180; }
    const int &v184() const { return m_108.m_184; }
    const int &v188() const { return m_108.m_188; }
    const int &v192() const { return m_108.m_192; }
    const CarKombiStubValueH &v196() const { return m_108.m_196; }
    const CarKombiStubValueI &v212() const { return m_108.m_212; }
    const CarKombiStubValueJ &v236() const { return m_108.m_236; }
    const CarKombiStubValueK &v284() const { return m_108.m_284; }
    const CHBString &v348() const { return m_108.m_348; }
    const int &v352() const { return m_108.m_352; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarKombiStubAttributes m_108;
    int m_464[23];
};

void CSPHCarKombiStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_464[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_464[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_464[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_464[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_464[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_464[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_464[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_144 = v144();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_464[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_464[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_160 = v160();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_464[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_464[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_168 = v168();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_464[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_172 = v172();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_464[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_464[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_464[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_464[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_188 = v188();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_464[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_192 = v192();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_464[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_196 = v196();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_464[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_212 = v212();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_464[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_236 = v236();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_464[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_284 = v284();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_464[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_348 = v348();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_464[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarKombiStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_352 = v352();
            send(client, msg);
        }
        break;
    }
}
