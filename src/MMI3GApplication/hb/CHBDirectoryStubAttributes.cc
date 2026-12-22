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

struct CHBString {
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    int m_0;
};

struct CIntList {
    CIntList &operator=(const CIntList &other) __asm__("FUN_08086194");
    int m_0[4];
};

struct CHBPairList {
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");
    int m_0[4];
};

struct DirectoryStubFieldD {
    DirectoryStubFieldD &operator=(const DirectoryStubFieldD &other) __asm__("FUN_08170154");
    int m_0[6];
};

struct CStringList {
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");
    int m_0[4];
};

struct DirectoryStubFieldF {
    DirectoryStubFieldF &operator=(const DirectoryStubFieldF &other) __asm__("FUN_085655c4");
    int m_0[26];
};

struct DirectoryStubFieldG {
    DirectoryStubFieldG &operator=(const DirectoryStubFieldG &other) __asm__("FUN_0856acd0");
    int m_0[35];
};

struct DirectoryStubFieldH {
    DirectoryStubFieldH &operator=(const DirectoryStubFieldH &other) __asm__("FUN_0856bac4");
    int m_0[7];
};

struct DirectoryStubFieldI {
    DirectoryStubFieldI &operator=(const DirectoryStubFieldI &other) __asm__("FUN_08579178");
    int m_0[5];
};

struct DirectoryStubFieldJ {
    DirectoryStubFieldJ &operator=(const DirectoryStubFieldJ &other) __asm__("FUN_085cc43c");
    int m_0[4];
};

struct DirectoryStubFieldK {
    DirectoryStubFieldK &operator=(const DirectoryStubFieldK &other) __asm__("FUN_08709158");
    int m_0;
};

struct DirectoryStubFieldL {
    DirectoryStubFieldL &operator=(const DirectoryStubFieldL &other) __asm__("FUN_0870c2e0");
    int m_0[21];
};

struct DirectoryStubFieldM {
    DirectoryStubFieldM &operator=(const DirectoryStubFieldM &other) __asm__("FUN_0870c320");
    int m_0[41];
};

struct DirectoryStubFieldN {
    DirectoryStubFieldN &operator=(const DirectoryStubFieldN &other) __asm__("FUN_0870d73c");
    int m_0[16];
};

struct DirectoryStubFieldO {
    DirectoryStubFieldO &operator=(const DirectoryStubFieldO &other) __asm__("FUN_0870d810");
    int m_0[8];
};

struct DirectoryStubFieldP {
    DirectoryStubFieldP &operator=(const DirectoryStubFieldP &other) __asm__("FUN_0870d8e4");
    int m_0[5];
};

struct DirectoryStubFieldQ {
    DirectoryStubFieldQ &operator=(const DirectoryStubFieldQ &other) __asm__("FUN_0870d9b8");
    int m_0[14];
};

struct DirectoryStubFieldR {
    DirectoryStubFieldR &operator=(const DirectoryStubFieldR &other) __asm__("FUN_0870daa8");
    int m_0[34];
};

struct DirectoryStubFieldS {
    DirectoryStubFieldS &operator=(const DirectoryStubFieldS &other) __asm__("FUN_0870db80");
    int m_0[9];
};

struct DirectoryStubRaw20 {
    int m_0[5];
};

struct DirectoryStubRaw16 {
    int m_0[4];
};

struct DirectoryStubAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    DirectoryStubFieldD m_28;
    DirectoryStubFieldD m_52;
    int m_76;
    int m_80;
    int m_84;
    DirectoryStubFieldG m_88;
    long long m_228;
    CHBString m_236;
    char m_240;
    int m_244;
    DirectoryStubFieldN m_248;
    int m_312;
    int m_316;
    CHBString m_320;
    long long m_324;
    DirectoryStubFieldO m_332;
    DirectoryStubFieldO m_364;
    DirectoryStubFieldR m_396;
    DirectoryStubFieldI m_532;
    int m_552;
    DirectoryStubRaw20 m_556;
    DirectoryStubFieldF m_576;
    int m_680;
    int m_684;
    CStringList m_688;
    int m_704;
    DirectoryStubFieldK m_708;
    CIntList m_712;
    int m_728;
    DirectoryStubFieldO m_732;
    DirectoryStubFieldG m_764;
    int m_904;
    DirectoryStubFieldG m_908;
    int m_1048;
    DirectoryStubFieldL m_1052;
    DirectoryStubFieldM m_1136;
    CHBString m_1300;
    DirectoryStubFieldJ m_1304;
    int m_1320;
    DirectoryStubFieldP m_1324;
    DirectoryStubFieldS m_1344;
    int m_1380;
    int m_1384;
    int m_1388;
    CHBPairList m_1392;
    CHBPairList m_1408;
    CHBString m_1424;
    int m_1428;
    DirectoryStubFieldQ m_1432;
    DirectoryStubRaw16 m_1488;
    CHBString m_1504;
    DirectoryStubFieldH m_1508;
};

struct DirectoryStubMsg {
    char m_0[56];
    DirectoryStubAttributes m_56;
    DirectoryStubAttributes &attributes() { return m_56; }
};

class CHBDirectoryStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0870ea00");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    DirectoryStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0870a05c");
    void send(int client, DirectoryStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const int &v8() const { return m_108.m_8; }
    const int &v12() const { return m_108.m_12; }
    const int &v16() const { return m_108.m_16; }
    const int &v20() const { return m_108.m_20; }
    const int &v24() const { return m_108.m_24; }
    const DirectoryStubFieldD &v28() const { return m_108.m_28; }
    const DirectoryStubFieldD &v52() const { return m_108.m_52; }
    const int &v76() const { return m_108.m_76; }
    const int &v80() const { return m_108.m_80; }
    const int &v84() const { return m_108.m_84; }
    const DirectoryStubFieldG &v88() const { return m_108.m_88; }
    const long long &v228() const { return m_108.m_228; }
    const CHBString &v236() const { return m_108.m_236; }
    const char &v240() const { return m_108.m_240; }
    const int &v244() const { return m_108.m_244; }
    const DirectoryStubFieldN &v248() const { return m_108.m_248; }
    const int &v312() const { return m_108.m_312; }
    const int &v316() const { return m_108.m_316; }
    const CHBString &v320() const { return m_108.m_320; }
    const long long &v324() const { return m_108.m_324; }
    const DirectoryStubFieldO &v332() const { return m_108.m_332; }
    const DirectoryStubFieldO &v364() const { return m_108.m_364; }
    const DirectoryStubFieldR &v396() const { return m_108.m_396; }
    const DirectoryStubFieldI &v532() const { return m_108.m_532; }
    const int &v552() const { return m_108.m_552; }
    const DirectoryStubRaw20 &v556() const { return m_108.m_556; }
    const DirectoryStubFieldF &v576() const { return m_108.m_576; }
    const int &v680() const { return m_108.m_680; }
    const int &v684() const { return m_108.m_684; }
    const CStringList &v688() const { return m_108.m_688; }
    const int &v704() const { return m_108.m_704; }
    const DirectoryStubFieldK &v708() const { return m_108.m_708; }
    const CIntList &v712() const { return m_108.m_712; }
    const int &v728() const { return m_108.m_728; }
    const DirectoryStubFieldO &v732() const { return m_108.m_732; }
    const DirectoryStubFieldG &v764() const { return m_108.m_764; }
    const int &v904() const { return m_108.m_904; }
    const DirectoryStubFieldG &v908() const { return m_108.m_908; }
    const int &v1048() const { return m_108.m_1048; }
    const DirectoryStubFieldL &v1052() const { return m_108.m_1052; }
    const DirectoryStubFieldM &v1136() const { return m_108.m_1136; }
    const CHBString &v1300() const { return m_108.m_1300; }
    const DirectoryStubFieldJ &v1304() const { return m_108.m_1304; }
    const int &v1320() const { return m_108.m_1320; }
    const DirectoryStubFieldP &v1324() const { return m_108.m_1324; }
    const DirectoryStubFieldS &v1344() const { return m_108.m_1344; }
    const int &v1380() const { return m_108.m_1380; }
    const int &v1384() const { return m_108.m_1384; }
    const int &v1388() const { return m_108.m_1388; }
    const CHBPairList &v1392() const { return m_108.m_1392; }
    const CHBPairList &v1408() const { return m_108.m_1408; }
    const CHBString &v1424() const { return m_108.m_1424; }
    const int &v1428() const { return m_108.m_1428; }
    const DirectoryStubFieldQ &v1432() const { return m_108.m_1432; }
    const DirectoryStubRaw16 &v1488() const { return m_108.m_1488; }
    const CHBString &v1504() const { return m_108.m_1504; }
    const DirectoryStubFieldH &v1508() const { return m_108.m_1508; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    DirectoryStubAttributes m_108;
    int m_1644[59];
};

void CHBDirectoryStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000011: {
        m_1644[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    }
    case 0xc0000010: {
        m_1644[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    }
    case 0xc000000f: {
        m_1644[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    }
    case 0xc000000e: {
        m_1644[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    }
    case 0xc0000014: {
        m_1644[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    }
    case 0xc0000013: {
        m_1644[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_20 = v20();
            send(client, msg);
        }
        break;
    }
    case 0xc0000012: {
        m_1644[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_24 = v24();
            send(client, msg);
        }
        break;
    }
    case 0xc0000016: {
        m_1644[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_28 = v28();
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_1644[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    }
    case 0xc000000c: {
        m_1644[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    }
    case 0xc0000000: {
        m_1644[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    }
    case 0xc0000007: {
        m_1644[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_1644[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    }
    case 0xc0000015: {
        m_1644[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_228 = v228();
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_1644[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_236 = v236();
            send(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_1644[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_240 = v240();
            send(client, msg);
        }
        break;
    }
    case 0xc000000b: {
        m_1644[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_244 = v244();
            send(client, msg);
        }
        break;
    }
    case 0xc0000008: {
        m_1644[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_248 = v248();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_1644[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_312 = v312();
            send(client, msg);
        }
        break;
    }
    case 0xc000000a: {
        m_1644[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_316 = v316();
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_1644[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_320 = v320();
            send(client, msg);
        }
        break;
    }
    case 0xc0000009: {
        m_1644[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_324 = v324();
            send(client, msg);
        }
        break;
    }
    case 0xc000001f: {
        m_1644[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_332 = v332();
            send(client, msg);
        }
        break;
    }
    case 0xc0000020: {
        m_1644[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_364 = v364();
            send(client, msg);
        }
        break;
    }
    case 0xc0000021: {
        m_1644[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_396 = v396();
            send(client, msg);
        }
        break;
    }
    case 0xc0000018: {
        m_1644[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_532 = v532();
            send(client, msg);
        }
        break;
    }
    case 0xc000001d: {
        m_1644[26] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_552 = v552();
            send(client, msg);
        }
        break;
    }
    case 0xc0000017: {
        m_1644[27] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_556 = v556();
            send(client, msg);
        }
        break;
    }
    case 0xc000000d: {
        m_1644[28] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_576 = v576();
            send(client, msg);
        }
        break;
    }
    case 0xc0000019: {
        m_1644[29] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_680 = v680();
            send(client, msg);
        }
        break;
    }
    case 0xc000001a: {
        m_1644[30] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_684 = v684();
            send(client, msg);
        }
        break;
    }
    case 0xc000001b: {
        m_1644[31] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_688 = v688();
            send(client, msg);
        }
        break;
    }
    case 0xc000001c: {
        m_1644[32] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_704 = v704();
            send(client, msg);
        }
        break;
    }
    case 0xc000001e: {
        m_1644[33] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_708 = v708();
            send(client, msg);
        }
        break;
    }
    case 0xc0000022: {
        m_1644[34] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_712 = v712();
            send(client, msg);
        }
        break;
    }
    case 0xc0000023: {
        m_1644[35] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_728 = v728();
            send(client, msg);
        }
        break;
    }
    case 0xc0000024: {
        m_1644[36] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_732 = v732();
            send(client, msg);
        }
        break;
    }
    case 0xc0000025: {
        m_1644[37] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_764 = v764();
            send(client, msg);
        }
        break;
    }
    case 0xc0000026: {
        m_1644[38] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_904 = v904();
            send(client, msg);
        }
        break;
    }
    case 0xc0000027: {
        m_1644[39] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_908 = v908();
            send(client, msg);
        }
        break;
    }
    case 0xc0000028: {
        m_1644[40] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1048 = v1048();
            send(client, msg);
        }
        break;
    }
    case 0xc0000029: {
        m_1644[41] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1052 = v1052();
            send(client, msg);
        }
        break;
    }
    case 0xc000002a: {
        m_1644[42] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1136 = v1136();
            send(client, msg);
        }
        break;
    }
    case 0xc000002b: {
        m_1644[43] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1300 = v1300();
            send(client, msg);
        }
        break;
    }
    case 0xc000002c: {
        m_1644[44] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1304 = v1304();
            send(client, msg);
        }
        break;
    }
    case 0xc000002d: {
        m_1644[45] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1320 = v1320();
            send(client, msg);
        }
        break;
    }
    case 0xc000002e: {
        m_1644[46] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1324 = v1324();
            send(client, msg);
        }
        break;
    }
    case 0xc000002f: {
        m_1644[47] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1344 = v1344();
            send(client, msg);
        }
        break;
    }
    case 0xc0000030: {
        m_1644[48] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1380 = v1380();
            send(client, msg);
        }
        break;
    }
    case 0xc0000031: {
        m_1644[49] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1384 = v1384();
            send(client, msg);
        }
        break;
    }
    case 0xc0000032: {
        m_1644[50] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1388 = v1388();
            send(client, msg);
        }
        break;
    }
    case 0xc0000033: {
        m_1644[51] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1392 = v1392();
            send(client, msg);
        }
        break;
    }
    case 0xc0000034: {
        m_1644[52] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1408 = v1408();
            send(client, msg);
        }
        break;
    }
    case 0xc0000035: {
        m_1644[53] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1424 = v1424();
            send(client, msg);
        }
        break;
    }
    case 0xc0000036: {
        m_1644[54] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1428 = v1428();
            send(client, msg);
        }
        break;
    }
    case 0xc0000037: {
        m_1644[55] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1432 = v1432();
            send(client, msg);
        }
        break;
    }
    case 0xc0000038: {
        m_1644[56] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1488 = v1488();
            send(client, msg);
        }
        break;
    }
    case 0xc0000039: {
        m_1644[57] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1504 = v1504();
            send(client, msg);
        }
        break;
    }
    case 0xc000003a: {
        m_1644[58] = 2;
        client = findClient(id);
        if (client >= 0) {
            DirectoryStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_1508 = v1508();
            send(client, msg);
        }
        break;
    }
    }
}
