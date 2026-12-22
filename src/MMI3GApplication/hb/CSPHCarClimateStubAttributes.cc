/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CarClimateStubValueA {
    CarClimateStubValueA &operator=(const CarClimateStubValueA &other) __asm__("FUN_09144454");
    int m_0[4];
};

struct CarClimateStubValueB {
    CarClimateStubValueB &operator=(const CarClimateStubValueB &other) __asm__("FUN_09144512");
    int m_0[3];
};

struct CarClimateStubValueC {
    CarClimateStubValueC &operator=(const CarClimateStubValueC &other) __asm__("FUN_09144260");
    int m_0[26];
};

struct CarClimateStubValueD {
    CarClimateStubValueD &operator=(const CarClimateStubValueD &other) __asm__("FUN_091446fa");
    int m_0[4];
};

struct CarClimateStubValueE {
    CarClimateStubValueE &operator=(const CarClimateStubValueE &other) __asm__("FUN_0914458e");
    int m_0[7];
};

struct CarClimateStubValueF {
    CarClimateStubValueF &operator=(const CarClimateStubValueF &other) __asm__("FUN_091443ce");
    int m_0[3];
};

struct CarClimateStubValueG {
    CarClimateStubValueG &operator=(const CarClimateStubValueG &other) __asm__("FUN_09144796");
    int m_0[4];
};

struct CarClimateStubValueH {
    CarClimateStubValueH &operator=(const CarClimateStubValueH &other) __asm__("FUN_09144654");
    int m_0[5];
};

struct CarClimateStubValueI {
    CarClimateStubValueI &operator=(const CarClimateStubValueI &other) __asm__("FUN_0914481a");
    int m_0[4];
};

struct CarClimateStubAttributes {
    CarClimateStubValueF m_0;
    CarClimateStubValueC m_12;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    CarClimateStubValueA m_132;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    CarClimateStubValueB m_164;
    CarClimateStubValueB m_176;
    CarClimateStubValueB m_188;
    CarClimateStubValueB m_200;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    CarClimateStubValueG m_236;
    CarClimateStubValueE m_252;
    int m_280;
    int m_284;
    int m_288;
    int m_292;
    int m_296;
    int m_300;
    int m_304;
    CarClimateStubValueD m_308;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    CarClimateStubValueH m_356;
    CarClimateStubValueH m_376;
    CarClimateStubValueH m_396;
    CarClimateStubValueI m_416;
    int m_432;
    CarClimateStubValueA m_436;
};

struct CarClimateStubMsg {
    char m_0[56];
    CarClimateStubAttributes m_56;
    CarClimateStubAttributes &attributes() { return m_56; }
};

class CSPHCarClimateStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09145a24");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarClimateStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_091457b8");
    void send(int client, CarClimateStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarClimateStubValueF &v0() const { return m_108.m_0; }
    const CarClimateStubValueC &v12() const { return m_108.m_12; }
    const int &v116() const { return m_108.m_116; }
    const int &v120() const { return m_108.m_120; }
    const int &v124() const { return m_108.m_124; }
    const int &v128() const { return m_108.m_128; }
    const CarClimateStubValueA &v132() const { return m_108.m_132; }
    const int &v148() const { return m_108.m_148; }
    const int &v152() const { return m_108.m_152; }
    const int &v156() const { return m_108.m_156; }
    const int &v160() const { return m_108.m_160; }
    const CarClimateStubValueB &v164() const { return m_108.m_164; }
    const CarClimateStubValueB &v176() const { return m_108.m_176; }
    const CarClimateStubValueB &v188() const { return m_108.m_188; }
    const CarClimateStubValueB &v200() const { return m_108.m_200; }
    const int &v212() const { return m_108.m_212; }
    const int &v216() const { return m_108.m_216; }
    const int &v220() const { return m_108.m_220; }
    const int &v224() const { return m_108.m_224; }
    const int &v228() const { return m_108.m_228; }
    const int &v232() const { return m_108.m_232; }
    const CarClimateStubValueG &v236() const { return m_108.m_236; }
    const CarClimateStubValueE &v252() const { return m_108.m_252; }
    const int &v280() const { return m_108.m_280; }
    const int &v284() const { return m_108.m_284; }
    const int &v288() const { return m_108.m_288; }
    const int &v292() const { return m_108.m_292; }
    const int &v296() const { return m_108.m_296; }
    const int &v300() const { return m_108.m_300; }
    const int &v304() const { return m_108.m_304; }
    const CarClimateStubValueD &v308() const { return m_108.m_308; }
    const int &v324() const { return m_108.m_324; }
    const int &v328() const { return m_108.m_328; }
    const int &v332() const { return m_108.m_332; }
    const int &v336() const { return m_108.m_336; }
    const int &v340() const { return m_108.m_340; }
    const int &v344() const { return m_108.m_344; }
    const int &v348() const { return m_108.m_348; }
    const int &v352() const { return m_108.m_352; }
    const CarClimateStubValueH &v356() const { return m_108.m_356; }
    const CarClimateStubValueH &v376() const { return m_108.m_376; }
    const CarClimateStubValueH &v396() const { return m_108.m_396; }
    const CarClimateStubValueI &v416() const { return m_108.m_416; }
    const int &v432() const { return m_108.m_432; }
    const CarClimateStubValueA &v436() const { return m_108.m_436; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarClimateStubAttributes m_108;
    int m_560[45];
};

void CSPHCarClimateStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000021:
        m_560[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_560[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_12 = v12();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_560[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_560[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_560[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_560[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_128 = v128();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_560[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_560[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_148 = v148();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_560[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_560[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_560[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_160 = v160();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_560[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_560[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_560[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_188 = v188();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_560[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_200 = v200();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_560[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_212 = v212();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_560[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_216 = v216();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_560[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_220 = v220();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_560[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_224 = v224();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_560[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_228 = v228();
            send(client, msg);
        }
        break;
    case 0xc0000023:
        m_560[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_232 = v232();
            send(client, msg);
        }
        break;
    case 0xc0000022:
        m_560[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_236 = v236();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_560[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_252 = v252();
            send(client, msg);
        }
        break;
    case 0xc0000024:
        m_560[23] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_280 = v280();
            send(client, msg);
        }
        break;
    case 0xc0000025:
        m_560[24] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_284 = v284();
            send(client, msg);
        }
        break;
    case 0xc0000026:
        m_560[25] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_288 = v288();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_560[26] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_292 = v292();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_560[27] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_296 = v296();
            send(client, msg);
        }
        break;
    case 0xc0000017:
        m_560[28] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_300 = v300();
            send(client, msg);
        }
        break;
    case 0xc0000018:
        m_560[29] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_304 = v304();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_560[30] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_308 = v308();
            send(client, msg);
        }
        break;
    case 0xc0000019:
        m_560[31] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_324 = v324();
            send(client, msg);
        }
        break;
    case 0xc000001a:
        m_560[32] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_328 = v328();
            send(client, msg);
        }
        break;
    case 0xc000001b:
        m_560[33] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_332 = v332();
            send(client, msg);
        }
        break;
    case 0xc000001c:
        m_560[34] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_336 = v336();
            send(client, msg);
        }
        break;
    case 0xc000001d:
        m_560[35] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_340 = v340();
            send(client, msg);
        }
        break;
    case 0xc000001e:
        m_560[36] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_344 = v344();
            send(client, msg);
        }
        break;
    case 0xc000001f:
        m_560[37] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_348 = v348();
            send(client, msg);
        }
        break;
    case 0xc0000020:
        m_560[38] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_352 = v352();
            send(client, msg);
        }
        break;
    case 0xc0000027:
        m_560[39] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_356 = v356();
            send(client, msg);
        }
        break;
    case 0xc0000028:
        m_560[40] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_376 = v376();
            send(client, msg);
        }
        break;
    case 0xc0000029:
        m_560[41] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_396 = v396();
            send(client, msg);
        }
        break;
    case 0xc000002a:
        m_560[42] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_416 = v416();
            send(client, msg);
        }
        break;
    case 0xc000002b:
        m_560[43] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_432 = v432();
            send(client, msg);
        }
        break;
    case 0xc000002c:
        m_560[44] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarClimateStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_436 = v436();
            send(client, msg);
        }
        break;
    }
}
