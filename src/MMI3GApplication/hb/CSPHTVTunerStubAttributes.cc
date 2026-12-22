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

struct TVTunerStubValueA {
    TVTunerStubValueA &operator=(const TVTunerStubValueA &other) __asm__("FUN_089b4644");
    int m_0[7];
};

struct TVTunerStubValueB {
    TVTunerStubValueB &operator=(const TVTunerStubValueB &other) __asm__("FUN_0907cba8");
    int m_0[20];
};

struct TVTunerStubValueC {
    TVTunerStubValueC &operator=(const TVTunerStubValueC &other) __asm__("FUN_0832d5f8");
    int m_0[4];
};

struct TVTunerStubValueD {
    TVTunerStubValueD &operator=(const TVTunerStubValueD &other) __asm__("FUN_091bf6c0");
    int m_0[10];
};

struct TVTunerStubValueE {
    TVTunerStubValueE &operator=(const TVTunerStubValueE &other) __asm__("FUN_0907d3f4");
    int m_0[20];
};

struct TVTunerStubValueF {
    TVTunerStubValueF &operator=(const TVTunerStubValueF &other) __asm__("FUN_091bf794");
    int m_0[11];
};

struct TVTunerStubAttributes {
    int m_0;
    TVTunerStubValueA m_4;
    TVTunerStubValueB m_32;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    TVTunerStubValueC m_148;
    TVTunerStubValueC m_164;
    int m_180;
    int m_184;
    int m_188;
    TVTunerStubValueD m_192;
    TVTunerStubValueE m_232;
    signed char m_312;
    int m_316;
    CHBString m_320;
    short m_324;
    TVTunerStubValueF m_328;
    int m_372;
    signed char m_376;
};

struct TVTunerStubMsg {
    char m_0[56];
    TVTunerStubAttributes m_56;
    TVTunerStubAttributes &attributes() { return m_56; }
};

class CSPHTVTunerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091bf7d4");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    TVTunerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091bed24");
    void send(int client, TVTunerStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const TVTunerStubValueA &v4() const { return m_108.m_4; }
    const TVTunerStubValueB &v32() const { return m_108.m_32; }
    const int &v112() const { return m_108.m_112; }
    const int &v116() const { return m_108.m_116; }
    const int &v120() const { return m_108.m_120; }
    const int &v124() const { return m_108.m_124; }
    const int &v128() const { return m_108.m_128; }
    const int &v132() const { return m_108.m_132; }
    const int &v136() const { return m_108.m_136; }
    const int &v140() const { return m_108.m_140; }
    const int &v144() const { return m_108.m_144; }
    const TVTunerStubValueC &v148() const { return m_108.m_148; }
    const TVTunerStubValueC &v164() const { return m_108.m_164; }
    const int &v180() const { return m_108.m_180; }
    const int &v184() const { return m_108.m_184; }
    const int &v188() const { return m_108.m_188; }
    const TVTunerStubValueD &v192() const { return m_108.m_192; }
    const TVTunerStubValueE &v232() const { return m_108.m_232; }
    const signed char &v312() const { return m_108.m_312; }
    const int &v316() const { return m_108.m_316; }
    const CHBString &v320() const { return m_108.m_320; }
    const short &v324() const { return m_108.m_324; }
    const TVTunerStubValueF &v328() const { return m_108.m_328; }
    const int &v372() const { return m_108.m_372; }
    const signed char &v376() const { return m_108.m_376; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    TVTunerStubAttributes m_108;
    int m_488[26];
};

void CSPHTVTunerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_488[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_488[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_488[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_488[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_488[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_488[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_488[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_488[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_128 = v128();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_488[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_488[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_136 = v136();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_488[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_140 = v140();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_488[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_144 = v144();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_488[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_148 = v148();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_488[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_488[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_488[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_488[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_188 = v188();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_488[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_192 = v192();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_488[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_232 = v232();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_488[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_312 = v312();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_488[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_316 = v316();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_488[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_320 = v320();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_488[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_324 = v324();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_488[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_328 = v328();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_488[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_372 = v372();
            send(client, msg);
        }
        break;
    case 0xc0000019:
        m_488[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            TVTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_376 = v376();
            send(client, msg);
        }
        break;
    }
}
