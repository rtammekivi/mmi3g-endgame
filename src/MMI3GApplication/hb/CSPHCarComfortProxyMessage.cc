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

class CarComfortValueA {
public:
    CarComfortValueA &operator=(const CarComfortValueA &other) __asm__("FUN_0914b04c");

private:
    int m_0[8];
};

class CarComfortValueB {
public:
    CarComfortValueB &operator=(const CarComfortValueB &other) __asm__("FUN_0914b110");

private:
    int m_0[8];
};

class CarComfortValueC {
public:
    CarComfortValueC &operator=(const CarComfortValueC &other) __asm__("FUN_0914b260");

private:
    int m_0[10];
};

class CarComfortValueD {
public:
    CarComfortValueD &operator=(const CarComfortValueD &other) __asm__("FUN_0914b31c");

private:
    int m_0[6];
};

class CarComfortValueE {
public:
    CarComfortValueE &operator=(const CarComfortValueE &other) __asm__("FUN_0914b3c0");

private:
    int m_0[6];
};

class CarComfortValueF {
public:
    CarComfortValueF &operator=(const CarComfortValueF &other) __asm__("FUN_0914b464");

private:
    int m_0[6];
};

class CarComfortValueG {
public:
    CarComfortValueG &operator=(const CarComfortValueG &other) __asm__("FUN_0914b59a");

private:
    int m_0[5];
};

class CarComfortValueH {
public:
    CarComfortValueH &operator=(const CarComfortValueH &other) __asm__("FUN_0914b506");

private:
    int m_0[5];
};

class CarComfortValueI {
public:
    CarComfortValueI &operator=(const CarComfortValueI &other) __asm__("FUN_0914b640");

private:
    int m_0[14];
};

class CarComfortValueJ {
public:
    CarComfortValueJ &operator=(const CarComfortValueJ &other) __asm__("FUN_0914b750");

private:
    int m_0[4];
};

class CarComfortValueK {
public:
    CarComfortValueK &operator=(const CarComfortValueK &other) __asm__("FUN_0914b7e4");

private:
    int m_0[2];
};

class CarComfortValueL {
public:
    CarComfortValueL &operator=(const CarComfortValueL &other) __asm__("FUN_0914b864");

private:
    int m_0[6];
};

struct CarComfortData {
    const CarComfortValueA &v0() const { return m_0; }
    const int &v32() const { return m_32; }
    const int &v36() const { return m_36; }
    const int &v40() const { return m_40; }
    const int &v44() const { return m_44; }
    const int &v48() const { return m_48; }
    const int &v52() const { return m_52; }
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const int &v76() const { return m_76; }
    const CarComfortValueB &v80() const { return m_80; }
    const CarComfortValueC &v112() const { return m_112; }
    const CarComfortValueD &v152() const { return m_152; }
    const CarComfortValueE &v176() const { return m_176; }
    const CarComfortValueF &v200() const { return m_200; }
    const CarComfortValueG &v224() const { return m_224; }
    const CarComfortValueH &v244() const { return m_244; }
    const int &v264() const { return m_264; }
    const CarComfortValueI &v268() const { return m_268; }
    const int &v324() const { return m_324; }
    const int &v328() const { return m_328; }
    const int &v332() const { return m_332; }
    const int &v336() const { return m_336; }
    const CarComfortValueJ &v340() const { return m_340; }
    const int &v356() const { return m_356; }
    const int &v360() const { return m_360; }
    const CarComfortValueK &v364() const { return m_364; }
    const CarComfortValueL &v372() const { return m_372; }
    const int &v396() const { return m_396; }
    const int &v400() const { return m_400; }
    const int &v404() const { return m_404; }
    const int &v408() const { return m_408; }
    const int &v412() const { return m_412; }
    const int &v416() const { return m_416; }

    CarComfortValueA m_0;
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
    CarComfortValueB m_80;
    CarComfortValueC m_112;
    CarComfortValueD m_152;
    CarComfortValueE m_176;
    CarComfortValueF m_200;
    CarComfortValueG m_224;
    CarComfortValueH m_244;
    int m_264;
    CarComfortValueI m_268;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    CarComfortValueJ m_340;
    int m_356;
    int m_360;
    CarComfortValueK m_364;
    CarComfortValueL m_372;
    int m_396;
    int m_400;
    int m_404;
    int m_408;
    int m_412;
    int m_416;
};

class CarComfortMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarComfortData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarComfortData m_data;
};

class CSPHCarComfortProxy {
public:
    void handleMessage(const CarComfortMessage &message) __asm__("FUN_0914f488");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarComfortValueA m_100;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    CarComfortValueB m_180;
    CarComfortValueC m_212;
    CarComfortValueD m_252;
    CarComfortValueE m_276;
    CarComfortValueF m_300;
    CarComfortValueG m_324;
    CarComfortValueH m_344;
    int m_364;
    CarComfortValueI m_368;
    int m_424;
    int m_428;
    int m_432;
    int m_436;
    CarComfortValueJ m_440;
    int m_456;
    int m_460;
    CarComfortValueK m_464;
    CarComfortValueL m_472;
    int m_496;
    int m_500;
    int m_504;
    int m_508;
    int m_512;
    int m_516;
};

void CSPHCarComfortProxy::handleMessage(const CarComfortMessage &message)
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
            case 0xc0000000:
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_132 = message.data().v32();
                break;
            case 0xc0000008:
                m_136 = message.data().v36();
                break;
            case 0xc0000007:
                m_140 = message.data().v40();
                break;
            case 0xc0000002:
                m_144 = message.data().v44();
                break;
            case 0xc0000003:
                m_148 = message.data().v48();
                break;
            case 0xc0000004:
                m_152 = message.data().v52();
                break;
            case 0xc0000005:
                m_156 = message.data().v56();
                break;
            case 0xc0000006:
                m_160 = message.data().v60();
                break;
            case 0xc0000009:
                m_164 = message.data().v64();
                break;
            case 0xc000000a:
                m_168 = message.data().v68();
                break;
            case 0xc000000b:
                m_172 = message.data().v72();
                break;
            case 0xc000000c:
                m_176 = message.data().v76();
                break;
            case 0xc000000d:
                m_180 = message.data().v80();
                break;
            case 0xc000000e:
                m_212 = message.data().v112();
                break;
            case 0xc000000f:
                m_252 = message.data().v152();
                break;
            case 0xc0000010:
                m_276 = message.data().v176();
                break;
            case 0xc0000011:
                m_300 = message.data().v200();
                break;
            case 0xc0000012:
                m_324 = message.data().v224();
                break;
            case 0xc0000013:
                m_344 = message.data().v244();
                break;
            case 0xc0000014:
                m_364 = message.data().v264();
                break;
            case 0xc0000015:
                m_368 = message.data().v268();
                break;
            case 0xc0000016:
                m_424 = message.data().v324();
                break;
            case 0xc0000017:
                m_428 = message.data().v328();
                break;
            case 0xc0000018:
                m_432 = message.data().v332();
                break;
            case 0xc0000019:
                m_436 = message.data().v336();
                break;
            case 0xc000001a:
                m_440 = message.data().v340();
                break;
            case 0xc000001b:
                m_456 = message.data().v356();
                break;
            case 0xc000001c:
                m_460 = message.data().v360();
                break;
            case 0xc000001d:
                m_464 = message.data().v364();
                break;
            case 0xc000001e:
                m_472 = message.data().v372();
                break;
            case 0xc000001f:
                m_496 = message.data().v396();
                break;
            case 0xc0000022:
                m_500 = message.data().v400();
                break;
            case 0xc0000020:
                m_504 = message.data().v404();
                break;
            case 0xc0000021:
                m_508 = message.data().v408();
                break;
            case 0xc0000023:
                m_512 = message.data().v412();
                break;
            case 0xc0000024:
                m_516 = message.data().v416();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        break;
    }
    dispatch(id, id, type, message.m_40);
}
