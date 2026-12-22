/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MapViewerStubValueA {
    MapViewerStubValueA &operator=(const MapViewerStubValueA &other) __asm__("FUN_09061834");
    int m_0[2];
};

struct MapViewerStubValueB {
    MapViewerStubValueB &operator=(const MapViewerStubValueB &other) __asm__("FUN_081153c4");
    int m_0[4];
};

struct MapViewerStubValueC {
    MapViewerStubValueC &operator=(const MapViewerStubValueC &other) __asm__("FUN_09062fd8");
    int m_0[7];
};

struct MapViewerStubValueD {
    MapViewerStubValueD &operator=(const MapViewerStubValueD &other) __asm__("FUN_081152c8");
    int m_0[4];
};

struct MapViewerStubValueE {
    MapViewerStubValueE &operator=(const MapViewerStubValueE &other) __asm__("FUN_090617c8");
    int m_0[2];
};

struct MapViewerStubValueF {
    MapViewerStubValueF &operator=(const MapViewerStubValueF &other) __asm__("FUN_090583bc");
    int m_0[5];
};

struct CHBReportData {
    CHBReportData &operator=(const CHBReportData &other) __asm__("FUN_08086194");
    int m_0[4];
};

struct MapViewerStubValueG {
    MapViewerStubValueG &operator=(const MapViewerStubValueG &other) __asm__("FUN_09061b94");
    int m_0[2];
};

struct MapViewerStubValueH {
    MapViewerStubValueH &operator=(const MapViewerStubValueH &other) __asm__("FUN_09061ae4");
    int m_0[34];
};

struct MapViewerStubValueI {
    MapViewerStubValueI &operator=(const MapViewerStubValueI &other) __asm__("FUN_09063490");
    int m_0[9];
};

struct MapViewerStubValueJ {
    MapViewerStubValueJ &operator=(const MapViewerStubValueJ &other) __asm__("FUN_09061c0c");
    int m_0[4];
};

struct MapViewerStubAttributes {
    int m_0;
    signed char m_4;
    int m_8;
    int m_12;
    CHBReportData m_16;
    MapViewerStubValueC m_32;
    MapViewerStubValueB m_60;
    MapViewerStubValueB m_76;
    float m_92;
    MapViewerStubValueD m_96;
    int m_112;
    short m_116;
    MapViewerStubValueA m_120;
    int m_128;
    MapViewerStubValueE m_132;
    int m_140;
    MapViewerStubValueF m_144;
    int m_164;
    int m_168;
    int m_172;
    float m_176;
    CHBReportData m_180;
    int m_196;
    int m_200;
    MapViewerStubValueG m_204;
    int m_212;
    MapViewerStubValueH m_216;
    int m_352;
    MapViewerStubValueI m_356;
    MapViewerStubValueJ m_392;
};

struct MapViewerStubMsg {
    char m_0[56];
    MapViewerStubAttributes m_56;
    MapViewerStubAttributes &attributes() { return m_56; }
};

class CSPHMapViewerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_090634d0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MapViewerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09062458");
    void send(int client, MapViewerStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const signed char &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const CHBReportData &v16() const { return m_108.m_16; }
    const MapViewerStubValueC &v32() const { return m_108.m_32; }
    const MapViewerStubValueB &v60() const { return m_108.m_60; }
    const MapViewerStubValueB &v76() const { return m_108.m_76; }
    const float &v92() const { return m_108.m_92; }
    const MapViewerStubValueD &v96() const { return m_108.m_96; }
    const int &v112() const { return m_108.m_112; }
    const short &v116() const { return m_108.m_116; }
    const MapViewerStubValueA &v120() const { return m_108.m_120; }
    const int &v128() const { return m_108.m_128; }
    const MapViewerStubValueE &v132() const { return m_108.m_132; }
    const int &v140() const { return m_108.m_140; }
    const MapViewerStubValueF &v144() const { return m_108.m_144; }
    const int &v164() const { return m_108.m_164; }
    const int &v168() const { return m_108.m_168; }
    const int &v172() const { return m_108.m_172; }
    const float &v176() const { return m_108.m_176; }
    const CHBReportData &v180() const { return m_108.m_180; }
    const int &v196() const { return m_108.m_196; }
    const int &v200() const { return m_108.m_200; }
    const MapViewerStubValueG &v204() const { return m_108.m_204; }
    const int &v212() const { return m_108.m_212; }
    const MapViewerStubValueH &v216() const { return m_108.m_216; }
    const int &v352() const { return m_108.m_352; }
    const MapViewerStubValueI &v356() const { return m_108.m_356; }
    const MapViewerStubValueJ &v392() const { return m_108.m_392; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    MapViewerStubAttributes m_108;
    int m_516[30];
};

void CSPHMapViewerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000002:
        m_516[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_516[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_516[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_516[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_516[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_516[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_516[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_516[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_516[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_516[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_96 = v96();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_516[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_516[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_516[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_516[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_128 = v128();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_516[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_516[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_140 = v140();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_516[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_144 = v144();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_516[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_516[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_168 = v168();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_516[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_172 = v172();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_516[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_516[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_516[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_196 = v196();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_516[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_200 = v200();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_516[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_204 = v204();
            send(client, msg);
        }
        break;
    case 0xc0000019:
        m_516[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_212 = v212();
            send(client, msg);
        }
        break;
    case 0xc000001a:
        m_516[26] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_216 = v216();
            send(client, msg);
        }
        break;
    case 0xc000001b:
        m_516[27] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_352 = v352();
            send(client, msg);
        }
        break;
    case 0xc000001c:
        m_516[28] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_356 = v356();
            send(client, msg);
        }
        break;
    case 0xc000001d:
        m_516[29] = 2;
        client = findClient(id);
        if (client >= 0) {
            MapViewerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_392 = v392();
            send(client, msg);
        }
        break;
    }
}
