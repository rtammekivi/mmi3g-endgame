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

struct DABTunerStubValueA {
    DABTunerStubValueA &operator=(const DABTunerStubValueA &other) __asm__("FUN_09076084");
    int m_0[4];
};

struct DABTunerStubValueB {
    DABTunerStubValueB &operator=(const DABTunerStubValueB &other) __asm__("FUN_09076ca8");
    int m_0[9];
};

struct DABTunerStubValueC {
    DABTunerStubValueC &operator=(const DABTunerStubValueC &other) __asm__("FUN_09076178");
    int m_0[7];
};

struct DABTunerStubValueD {
    DABTunerStubValueD &operator=(const DABTunerStubValueD &other) __asm__("FUN_09076748");
    int m_0[2];
};

struct DABTunerStubValueE {
    DABTunerStubValueE &operator=(const DABTunerStubValueE &other) __asm__("FUN_09168a30");
    int m_0[7];
};

struct DABTunerStubValueF {
    DABTunerStubValueF &operator=(const DABTunerStubValueF &other) __asm__("FUN_09168b04");
    int m_0[12];
};

struct DABTunerStubValueG {
    DABTunerStubValueG &operator=(const DABTunerStubValueG &other) __asm__("FUN_09168bd8");
    int m_0[10];
};

struct DABTunerStubValueH {
    DABTunerStubValueH &operator=(const DABTunerStubValueH &other) __asm__("FUN_09168fe0");
    int m_0[15];
};

struct DABTunerStubValueI {
    DABTunerStubValueI &operator=(const DABTunerStubValueI &other) __asm__("FUN_09168cac");
    int m_0[5];
};

struct DABTunerStubValueJ {
    DABTunerStubValueJ &operator=(const DABTunerStubValueJ &other) __asm__("FUN_090765f8");
    int m_0[4];
};

struct DABTunerStubValueK {
    DABTunerStubValueK &operator=(const DABTunerStubValueK &other) __asm__("FUN_09076800");
    int m_0[10];
};

struct DABTunerStubAttributes {
    DABTunerStubValueA m_0;
    DABTunerStubValueB m_16;
    DABTunerStubValueC m_52;
    DABTunerStubValueD m_80;
    DABTunerStubValueE m_88;
    DABTunerStubValueF m_116;
    DABTunerStubValueG m_164;
    DABTunerStubValueH m_204;
    DABTunerStubValueI m_264;
    DABTunerStubValueJ m_284;
    int m_300;
    signed char m_304;
    int m_308;
    int m_312;
    int m_316;
    short m_320;
    int m_324;
    int m_328;
    short m_332;
    DABTunerStubValueK m_336;
    int m_376;
    CHBString m_380;
};

struct DABTunerStubMsg {
    char m_0[56];
    DABTunerStubAttributes m_56;
    DABTunerStubAttributes &attributes() { return m_56; }
};

class CSPHDABTunerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09169020");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    DABTunerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09168350");
    void send(int client, DABTunerStubMsg *msg) __asm__("FUN_0806ed8c");
    const DABTunerStubValueA &v0() const { return m_108.m_0; }
    const DABTunerStubValueB &v16() const { return m_108.m_16; }
    const DABTunerStubValueC &v52() const { return m_108.m_52; }
    const DABTunerStubValueD &v80() const { return m_108.m_80; }
    const DABTunerStubValueE &v88() const { return m_108.m_88; }
    const DABTunerStubValueF &v116() const { return m_108.m_116; }
    const DABTunerStubValueG &v164() const { return m_108.m_164; }
    const DABTunerStubValueH &v204() const { return m_108.m_204; }
    const DABTunerStubValueI &v264() const { return m_108.m_264; }
    const DABTunerStubValueJ &v284() const { return m_108.m_284; }
    const int &v300() const { return m_108.m_300; }
    const signed char &v304() const { return m_108.m_304; }
    const int &v308() const { return m_108.m_308; }
    const int &v312() const { return m_108.m_312; }
    const int &v316() const { return m_108.m_316; }
    const short &v320() const { return m_108.m_320; }
    const int &v324() const { return m_108.m_324; }
    const int &v328() const { return m_108.m_328; }
    const short &v332() const { return m_108.m_332; }
    const DABTunerStubValueK &v336() const { return m_108.m_336; }
    const int &v376() const { return m_108.m_376; }
    const CHBString &v380() const { return m_108.m_380; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    DABTunerStubAttributes m_108;
    int m_492[22];
};

void CSPHDABTunerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_492[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_492[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_492[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_492[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_492[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_492[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_492[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_492[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_204 = v204();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_492[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_264 = v264();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_492[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_284 = v284();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_492[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_300 = v300();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_492[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_304 = v304();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_492[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_308 = v308();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_492[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_312 = v312();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_492[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_316 = v316();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_492[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_320 = v320();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_492[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_324 = v324();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_492[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_328 = v328();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_492[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_332 = v332();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_492[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_336 = v336();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_492[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_376 = v376();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_492[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            DABTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_380 = v380();
            send(client, msg);
        }
        break;
    }
}
