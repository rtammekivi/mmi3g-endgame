/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class CarClimateValueA {
public:
    CarClimateValueA &operator=(const CarClimateValueA &other) __asm__("FUN_091443ce");

private:
    int m_0[3];
};

class CarClimateValueB {
public:
    CarClimateValueB &operator=(const CarClimateValueB &other) __asm__("FUN_09144260");

private:
    int m_0[26];
};

class CarClimateValueC {
public:
    CarClimateValueC &operator=(const CarClimateValueC &other) __asm__("FUN_09144454");

private:
    int m_0[4];
};

class CarClimateValueD {
public:
    CarClimateValueD &operator=(const CarClimateValueD &other) __asm__("FUN_09144512");

private:
    int m_0[3];
};

class CarClimateValueE {
public:
    CarClimateValueE &operator=(const CarClimateValueE &other) __asm__("FUN_09144796");

private:
    int m_0[4];
};

class CarClimateValueF {
public:
    CarClimateValueF &operator=(const CarClimateValueF &other) __asm__("FUN_0914458e");

private:
    int m_0[7];
};

class CarClimateValueG {
public:
    CarClimateValueG &operator=(const CarClimateValueG &other) __asm__("FUN_091446fa");

private:
    int m_0[4];
};

class CarClimateValueH {
public:
    CarClimateValueH &operator=(const CarClimateValueH &other) __asm__("FUN_09144654");

private:
    int m_0[5];
};

class CarClimateValueI {
public:
    CarClimateValueI &operator=(const CarClimateValueI &other) __asm__("FUN_0914481a");

private:
    int m_0[4];
};

struct CarClimateData {
    const CarClimateValueA &v0() const { return m_0; }
    const CarClimateValueB &v12() const { return m_12; }
    const int &v116() const { return m_116; }
    const int &v120() const { return m_120; }
    const int &v124() const { return m_124; }
    const int &v128() const { return m_128; }
    const CarClimateValueC &v132() const { return m_132; }
    const int &v148() const { return m_148; }
    const int &v152() const { return m_152; }
    const int &v156() const { return m_156; }
    const int &v160() const { return m_160; }
    const CarClimateValueD &v164() const { return m_164; }
    const CarClimateValueD &v176() const { return m_176; }
    const CarClimateValueD &v188() const { return m_188; }
    const CarClimateValueD &v200() const { return m_200; }
    const int &v212() const { return m_212; }
    const int &v216() const { return m_216; }
    const int &v220() const { return m_220; }
    const int &v224() const { return m_224; }
    const int &v228() const { return m_228; }
    const int &v232() const { return m_232; }
    const CarClimateValueE &v236() const { return m_236; }
    const CarClimateValueF &v252() const { return m_252; }
    const int &v280() const { return m_280; }
    const int &v284() const { return m_284; }
    const int &v288() const { return m_288; }
    const int &v292() const { return m_292; }
    const int &v296() const { return m_296; }
    const int &v300() const { return m_300; }
    const int &v304() const { return m_304; }
    const CarClimateValueG &v308() const { return m_308; }
    const int &v324() const { return m_324; }
    const int &v328() const { return m_328; }
    const int &v332() const { return m_332; }
    const int &v336() const { return m_336; }
    const int &v340() const { return m_340; }
    const int &v344() const { return m_344; }
    const int &v348() const { return m_348; }
    const int &v352() const { return m_352; }
    const CarClimateValueH &v356() const { return m_356; }
    const CarClimateValueH &v376() const { return m_376; }
    const CarClimateValueH &v396() const { return m_396; }
    const CarClimateValueI &v416() const { return m_416; }
    const int &v432() const { return m_432; }
    const CarClimateValueC &v436() const { return m_436; }
    const int &v452() const { return m_452; }
    const CarClimateValueH &v456() const { return m_456; }
    const int &v476() const { return m_476; }
    const int &v480() const { return m_480; }
    const int &v484() const { return m_484; }
    const int &v488() const { return m_488; }

    CarClimateValueA m_0;
    CarClimateValueB m_12;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    CarClimateValueC m_132;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    CarClimateValueD m_164;
    CarClimateValueD m_176;
    CarClimateValueD m_188;
    CarClimateValueD m_200;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    CarClimateValueE m_236;
    CarClimateValueF m_252;
    int m_280;
    int m_284;
    int m_288;
    int m_292;
    int m_296;
    int m_300;
    int m_304;
    CarClimateValueG m_308;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    CarClimateValueH m_356;
    CarClimateValueH m_376;
    CarClimateValueH m_396;
    CarClimateValueI m_416;
    int m_432;
    CarClimateValueC m_436;
    int m_452;
    CarClimateValueH m_456;
    int m_476;
    int m_480;
    int m_484;
    int m_488;
};

class CarClimateMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarClimateData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarClimateData m_data;
};

class CSPHCarClimateProxy {
public:
    void handleMessage(const CarClimateMessage &message) __asm__("FUN_09149030");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarClimateValueA m_100;
    CarClimateValueB m_112;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    CarClimateValueC m_232;
    int m_248;
    int m_252;
    int m_256;
    int m_260;
    CarClimateValueD m_264;
    CarClimateValueD m_276;
    CarClimateValueD m_288;
    CarClimateValueD m_300;
    int m_312;
    int m_316;
    int m_320;
    int m_324;
    int m_328;
    int m_332;
    CarClimateValueE m_336;
    CarClimateValueF m_352;
    int m_380;
    int m_384;
    int m_388;
    int m_392;
    int m_396;
    int m_400;
    int m_404;
    CarClimateValueG m_408;
    int m_424;
    int m_428;
    int m_432;
    int m_436;
    int m_440;
    int m_444;
    int m_448;
    int m_452;
    CarClimateValueH m_456;
    CarClimateValueH m_476;
    CarClimateValueH m_496;
    CarClimateValueI m_516;
    int m_532;
    CarClimateValueC m_536;
    char m_552[204];
    int m_756;
    CarClimateValueH m_760;
    int m_780;
    int m_784;
    int m_788;
    int m_792;
};

void CSPHCarClimateProxy::handleMessage(const CarClimateMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000021:
                m_100 = message.data().v0();
                break;
            case 0xc0000004:
                m_112 = message.data().v12();
                break;
            case 0xc0000000:
                m_216 = message.data().v116();
                break;
            case 0xc0000005:
                m_220 = message.data().v120();
                break;
            case 0xc0000006:
                m_224 = message.data().v124();
                break;
            case 0xc0000007:
                m_228 = message.data().v128();
                break;
            case 0xc0000001:
                m_232 = message.data().v132();
                break;
            case 0xc0000002:
                m_248 = message.data().v148();
                break;
            case 0xc0000008:
                m_252 = message.data().v152();
                break;
            case 0xc0000009:
                m_256 = message.data().v156();
                break;
            case 0xc000000a:
                m_260 = message.data().v160();
                break;
            case 0xc0000003:
                m_264 = message.data().v164();
                break;
            case 0xc000000b:
                m_276 = message.data().v176();
                break;
            case 0xc000000c:
                m_288 = message.data().v188();
                break;
            case 0xc000000d:
                m_300 = message.data().v200();
                break;
            case 0xc000000f:
                m_312 = message.data().v212();
                break;
            case 0xc0000010:
                m_316 = message.data().v216();
                break;
            case 0xc0000011:
                m_320 = message.data().v220();
                break;
            case 0xc0000012:
                m_324 = message.data().v224();
                break;
            case 0xc0000013:
                m_328 = message.data().v228();
                break;
            case 0xc0000023:
                m_332 = message.data().v232();
                break;
            case 0xc0000022:
                m_336 = message.data().v236();
                break;
            case 0xc0000016:
                m_352 = message.data().v252();
                break;
            case 0xc0000024:
                m_380 = message.data().v280();
                break;
            case 0xc0000025:
                m_384 = message.data().v284();
                break;
            case 0xc0000026:
                m_388 = message.data().v288();
                break;
            case 0xc0000014:
                m_392 = message.data().v292();
                break;
            case 0xc0000015:
                m_396 = message.data().v296();
                break;
            case 0xc0000017:
                m_400 = message.data().v300();
                break;
            case 0xc0000018:
                m_404 = message.data().v304();
                break;
            case 0xc000000e:
                m_408 = message.data().v308();
                break;
            case 0xc0000019:
                m_424 = message.data().v324();
                break;
            case 0xc000001a:
                m_428 = message.data().v328();
                break;
            case 0xc000001b:
                m_432 = message.data().v332();
                break;
            case 0xc000001c:
                m_436 = message.data().v336();
                break;
            case 0xc000001d:
                m_440 = message.data().v340();
                break;
            case 0xc000001e:
                m_444 = message.data().v344();
                break;
            case 0xc000001f:
                m_448 = message.data().v348();
                break;
            case 0xc0000020:
                m_452 = message.data().v352();
                break;
            case 0xc0000027:
                m_456 = message.data().v356();
                break;
            case 0xc0000028:
                m_476 = message.data().v376();
                break;
            case 0xc0000029:
                m_496 = message.data().v396();
                break;
            case 0xc000002a:
                m_516 = message.data().v416();
                break;
            case 0xc000002b:
                m_532 = message.data().v432();
                break;
            case 0xc000002c:
                m_536 = message.data().v436();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_756 = message.data().v452();
                m_760 = message.data().v456();
                break;
            case 0x80000001:
                m_780 = message.data().v476();
                m_784 = message.data().v480();
                m_788 = message.data().v484();
                m_792 = message.data().v488();
                break;
            case 0x80000002:
                m_780 = message.data().v476();
                m_784 = message.data().v480();
                m_788 = message.data().v484();
                m_792 = message.data().v488();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
