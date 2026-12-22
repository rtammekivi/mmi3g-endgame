/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MediaStubValueA {
    MediaStubValueA &operator=(const MediaStubValueA &other) __asm__("FUN_0918253e");
    int m_0[3];
};

struct MediaStubValueB {
    MediaStubValueB &operator=(const MediaStubValueB &other) __asm__("FUN_091825cc");
    int m_0[3];
};

struct MediaStubValueC {
    MediaStubValueC &operator=(const MediaStubValueC &other) __asm__("FUN_08928458");
    int m_0[11];
};

struct MediaStubValueD {
    MediaStubValueD &operator=(const MediaStubValueD &other) __asm__("FUN_08780c34");
    int m_0[10];
};

struct MediaStubValueE {
    MediaStubValueE &operator=(const MediaStubValueE &other) __asm__("FUN_08928358");
    int m_0[9];
};

struct MediaStubValueF {
    MediaStubValueF &operator=(const MediaStubValueF &other) __asm__("FUN_09182fd8");
    int m_0[8];
};

struct MediaStubValueG {
    MediaStubValueG &operator=(const MediaStubValueG &other) __asm__("FUN_087acd44");
    int m_0[7];
};

struct CFieldA {
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_080d6bd4");
    int m_0[4];
};

struct MediaStubRecord72 {
    int m_0[18];
};

struct MediaStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    MediaStubValueB m_16;
    MediaStubValueD m_28;
    MediaStubValueD m_68;
    MediaStubValueC m_108;
    MediaStubValueE m_152;
    MediaStubRecord72 m_188;
    MediaStubValueA m_260;
    MediaStubValueG m_272;
    int m_300;
    int m_304;
    int m_308;
    int m_312;
    MediaStubValueF m_316;
    int m_348;
    CFieldA m_352;
    int m_368;
    CHBString m_372;
    int m_376;
    int m_380;
    int m_384;
    int m_388;
    int m_392;
};

struct MediaStubMsg {
    char m_0[56];
    MediaStubAttributes m_56;
    MediaStubAttributes &attributes() { return m_56; }
};

class CSPHMediaStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09183c24");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MediaStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09182b64");
    void send(int client, MediaStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const MediaStubValueB &v16() const { return m_108.m_16; }
    const MediaStubValueD &v28() const { return m_108.m_28; }
    const MediaStubValueD &v68() const { return m_108.m_68; }
    const MediaStubValueC &v108() const { return m_108.m_108; }
    const MediaStubValueE &v152() const { return m_108.m_152; }
    const MediaStubRecord72 &v188() const { return m_108.m_188; }
    const MediaStubValueA &v260() const { return m_108.m_260; }
    const MediaStubValueG &v272() const { return m_108.m_272; }
    const int &v300() const { return m_108.m_300; }
    const int &v304() const { return m_108.m_304; }
    const int &v308() const { return m_108.m_308; }
    const int &v312() const { return m_108.m_312; }
    const MediaStubValueF &v316() const { return m_108.m_316; }
    const int &v348() const { return m_108.m_348; }
    const CFieldA &v352() const { return m_108.m_352; }
    const int &v368() const { return m_108.m_368; }
    const CHBString &v372() const { return m_108.m_372; }
    const int &v376() const { return m_108.m_376; }
    const int &v380() const { return m_108.m_380; }
    const int &v384() const { return m_108.m_384; }
    const int &v388() const { return m_108.m_388; }
    const int &v392() const { return m_108.m_392; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    MediaStubAttributes m_108;
    int m_504[26];
};

void CSPHMediaStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000007:
        m_504[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_504[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_504[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_504[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_504[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_504[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_504[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_504[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_504[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_504[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_188 = v188();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_504[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_260 = v260();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_504[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_272 = v272();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_504[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_300 = v300();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_504[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_304 = v304();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_504[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_308 = v308();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_504[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_312 = v312();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_504[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_316 = v316();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_504[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_348 = v348();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_504[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_352 = v352();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_504[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_368 = v368();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_504[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_372 = v372();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_504[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_376 = v376();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_504[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_380 = v380();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_504[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_384 = v384();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_504[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_388 = v388();
            send(client, msg);
        }
        break;
    case 0xc0000019:
        m_504[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_392 = v392();
            send(client, msg);
        }
        break;
    }
}
