/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CarComfortStubValueA {
    CarComfortStubValueA &operator=(const CarComfortStubValueA &other) __asm__("FUN_0914b04c");
    int m_0[8];
};

struct CarComfortStubValueB {
    CarComfortStubValueB &operator=(const CarComfortStubValueB &other) __asm__("FUN_0914b110");
    int m_0[8];
};

struct CarComfortStubValueC {
    CarComfortStubValueC &operator=(const CarComfortStubValueC &other) __asm__("FUN_0914b260");
    int m_0[10];
};

struct CarComfortStubValueD {
    CarComfortStubValueD &operator=(const CarComfortStubValueD &other) __asm__("FUN_0914b31c");
    int m_0[6];
};

struct CarComfortStubValueE {
    CarComfortStubValueE &operator=(const CarComfortStubValueE &other) __asm__("FUN_0914b3c0");
    int m_0[6];
};

struct CarComfortStubValueF {
    CarComfortStubValueF &operator=(const CarComfortStubValueF &other) __asm__("FUN_0914b464");
    int m_0[6];
};

struct CarComfortStubValueG {
    CarComfortStubValueG &operator=(const CarComfortStubValueG &other) __asm__("FUN_0914b59a");
    int m_0[5];
};

struct CarComfortStubValueH {
    CarComfortStubValueH &operator=(const CarComfortStubValueH &other) __asm__("FUN_0914b506");
    int m_0[5];
};

struct CarComfortStubValueI {
    CarComfortStubValueI &operator=(const CarComfortStubValueI &other) __asm__("FUN_0914b640");
    int m_0[14];
};

struct CarComfortStubValueJ {
    CarComfortStubValueJ &operator=(const CarComfortStubValueJ &other) __asm__("FUN_0914b750");
    int m_0[4];
};

struct CarComfortStubValueK {
    CarComfortStubValueK &operator=(const CarComfortStubValueK &other) __asm__("FUN_0914b7e4");
    int m_0[2];
};

struct CarComfortStubValueL {
    CarComfortStubValueL &operator=(const CarComfortStubValueL &other) __asm__("FUN_0914b864");
    int m_0[6];
};

struct CarComfortStubAttributes {
    CarComfortStubValueA m_0;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    CarComfortStubValueB m_80;
    CarComfortStubValueC m_112;
    CarComfortStubValueD m_152;
    CarComfortStubValueE m_176;
    CarComfortStubValueF m_200;
    CarComfortStubValueG m_224;
    CarComfortStubValueH m_244;
    int m_264;
    CarComfortStubValueI m_268;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    CarComfortStubValueJ m_340;
    int m_356;
    int m_360;
    CarComfortStubValueK m_364;
    CarComfortStubValueL m_372;
    int m_396;
    int m_400;
    int m_404;
    int m_408;
    int m_412;
    int m_416;
};

struct CarComfortStubMsg {
    char m_0[56];
    CarComfortStubAttributes m_56;
    CarComfortStubAttributes &attributes() { return m_56; }
};

class CSPHCarComfortStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0914c9ac");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarComfortStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0914c85c");
    void send(int client, CarComfortStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarComfortStubValueA &v0() const { return m_108.m_0; }
    const int &v32() const { return m_108.m_32; }
    const int &v36() const { return m_108.m_36; }
    const int &v40() const { return m_108.m_40; }
    const int &v44() const { return m_108.m_44; }
    const int &v48() const { return m_108.m_48; }
    const int &v52() const { return m_108.m_52; }
    const int &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const int &v68() const { return m_108.m_68; }
    const int &v72() const { return m_108.m_72; }
    const int &v76() const { return m_108.m_76; }
    const CarComfortStubValueB &v80() const { return m_108.m_80; }
    const CarComfortStubValueC &v112() const { return m_108.m_112; }
    const CarComfortStubValueD &v152() const { return m_108.m_152; }
    const CarComfortStubValueE &v176() const { return m_108.m_176; }
    const CarComfortStubValueF &v200() const { return m_108.m_200; }
    const CarComfortStubValueG &v224() const { return m_108.m_224; }
    const CarComfortStubValueH &v244() const { return m_108.m_244; }
    const int &v264() const { return m_108.m_264; }
    const CarComfortStubValueI &v268() const { return m_108.m_268; }
    const int &v324() const { return m_108.m_324; }
    const int &v328() const { return m_108.m_328; }
    const int &v332() const { return m_108.m_332; }
    const int &v336() const { return m_108.m_336; }
    const CarComfortStubValueJ &v340() const { return m_108.m_340; }
    const int &v356() const { return m_108.m_356; }
    const int &v360() const { return m_108.m_360; }
    const CarComfortStubValueK &v364() const { return m_108.m_364; }
    const CarComfortStubValueL &v372() const { return m_108.m_372; }
    const int &v396() const { return m_108.m_396; }
    const int &v400() const { return m_108.m_400; }
    const int &v404() const { return m_108.m_404; }
    const int &v408() const { return m_108.m_408; }
    const int &v412() const { return m_108.m_412; }
    const int &v416() const { return m_108.m_416; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarComfortStubAttributes m_108;
    int m_528[37];
};

void CSPHCarComfortStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_528[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_528[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_32 = v32();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_528[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_36 = v36();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_528[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_40 = v40();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_528[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_528[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_528[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_528[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_528[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_528[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_528[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_528[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_528[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_528[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_528[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_112 = v112();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_528[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_528[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_528[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_200 = v200();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_528[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_224 = v224();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_528[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_244 = v244();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_528[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_264 = v264();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_528[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_268 = v268();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_528[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_324 = v324();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_528[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_328 = v328();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_528[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_332 = v332();
            send(client, msg);
        }
        break;
    case 0xc0000019:
        m_528[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_336 = v336();
            send(client, msg);
        }
        break;
    case 0xc000001a:
        m_528[26] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_340 = v340();
            send(client, msg);
        }
        break;
    case 0xc000001b:
        m_528[27] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_356 = v356();
            send(client, msg);
        }
        break;
    case 0xc000001c:
        m_528[28] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_360 = v360();
            send(client, msg);
        }
        break;
    case 0xc000001d:
        m_528[29] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_364 = v364();
            send(client, msg);
        }
        break;
    case 0xc000001e:
        m_528[30] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_372 = v372();
            send(client, msg);
        }
        break;
    case 0xc000001f:
        m_528[31] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_396 = v396();
            send(client, msg);
        }
        break;
    case 0xc0000022:
        m_528[32] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_400 = v400();
            send(client, msg);
        }
        break;
    case 0xc0000020:
        m_528[33] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_404 = v404();
            send(client, msg);
        }
        break;
    case 0xc0000021:
        m_528[34] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_408 = v408();
            send(client, msg);
        }
        break;
    case 0xc0000023:
        m_528[35] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_412 = v412();
            send(client, msg);
        }
        break;
    case 0xc0000024:
        m_528[36] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarComfortStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_416 = v416();
            send(client, msg);
        }
        break;
    }
}
