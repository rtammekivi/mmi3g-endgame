/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBString.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class CarKombiValueA {
public:
    CarKombiValueA &operator=(const CarKombiValueA &other) __asm__("FUN_0915485e");

private:
    int m_0[5];
};

class CarKombiValueB {
public:
    CarKombiValueB &operator=(const CarKombiValueB &other) __asm__("FUN_091548f2");

private:
    int m_0[5];
};

class CarKombiValueC {
public:
    CarKombiValueC &operator=(const CarKombiValueC &other) __asm__("FUN_091549e8");

private:
    int m_0;
};

class CarKombiValueD {
public:
    CarKombiValueD &operator=(const CarKombiValueD &other) __asm__("FUN_09154a98");

private:
    int m_0[2];
};

class CarKombiValueE {
public:
    CarKombiValueE &operator=(const CarKombiValueE &other) __asm__("FUN_09154b6c");

private:
    int m_0[7];
};

class CarKombiValueF {
public:
    CarKombiValueF &operator=(const CarKombiValueF &other) __asm__("FUN_09154c46");

private:
    int m_0[16];
};

class CarKombiValueG {
public:
    CarKombiValueG &operator=(const CarKombiValueG &other) __asm__("FUN_09154e16");

private:
    int m_0[3];
};

class CarKombiValueH {
public:
    CarKombiValueH &operator=(const CarKombiValueH &other) __asm__("FUN_09154eb2");

private:
    int m_0[4];
};

class CarKombiValueI {
public:
    CarKombiValueI &operator=(const CarKombiValueI &other) __asm__("FUN_09154f3a");

private:
    int m_0[6];
};

class CarKombiValueJ {
public:
    CarKombiValueJ &operator=(const CarKombiValueJ &other) __asm__("FUN_09154fea");

private:
    int m_0[12];
};

class CarKombiValueK {
public:
    CarKombiValueK &operator=(const CarKombiValueK &other) __asm__("FUN_0915510c");

private:
    int m_0[16];
};

struct CarKombiData {
    const CarKombiValueA &v0() const { return m_0; }
    const CarKombiValueB &v20() const { return m_20; }
    const CarKombiValueC &v40() const { return m_40; }
    const CarKombiValueD &v44() const { return m_44; }
    const CarKombiValueE &v52() const { return m_52; }
    const CarKombiValueF &v80() const { return m_80; }
    const CarKombiValueG &v144() const { return m_144; }
    const int &v156() const { return m_156; }
    const int &v160() const { return m_160; }
    const int &v164() const { return m_164; }
    const int &v168() const { return m_168; }
    const int &v172() const { return m_172; }
    const int &v176() const { return m_176; }
    const int &v180() const { return m_180; }
    const int &v184() const { return m_184; }
    const int &v188() const { return m_188; }
    const int &v192() const { return m_192; }
    const CarKombiValueH &v196() const { return m_196; }
    const CarKombiValueI &v212() const { return m_212; }
    const CarKombiValueJ &v236() const { return m_236; }
    const CarKombiValueK &v284() const { return m_284; }
    const CHBString &v348() const { return m_348; }
    const int &v352() const { return m_352; }

    CarKombiValueA m_0;
    CarKombiValueB m_20;
    CarKombiValueC m_40;
    CarKombiValueD m_44;
    CarKombiValueE m_52;
    CarKombiValueF m_80;
    CarKombiValueG m_144;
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
    CarKombiValueH m_196;
    CarKombiValueI m_212;
    CarKombiValueJ m_236;
    CarKombiValueK m_284;
    CHBString m_348;
    int m_352;
};

class CarKombiMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarKombiData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarKombiData m_data;
};

class CSPHCarKombiProxy {
public:
    void handleMessage(const CarKombiMessage &message) __asm__("FUN_09158288");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarKombiValueA m_100;
    CarKombiValueB m_120;
    CarKombiValueC m_140;
    CarKombiValueD m_144;
    CarKombiValueE m_152;
    CarKombiValueF m_180;
    CarKombiValueG m_244;
    int m_256;
    int m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
    int m_288;
    int m_292;
    CarKombiValueH m_296;
    CarKombiValueI m_312;
    CarKombiValueJ m_336;
    CarKombiValueK m_384;
    CHBString m_448;
    int m_452;
};

void CSPHCarKombiProxy::handleMessage(const CarKombiMessage &message)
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
                m_120 = message.data().v20();
                break;
            case 0xc0000002:
                m_140 = message.data().v40();
                break;
            case 0xc0000003:
                m_144 = message.data().v44();
                break;
            case 0xc0000004:
                m_152 = message.data().v52();
                break;
            case 0xc0000005:
                m_180 = message.data().v80();
                break;
            case 0xc0000008:
                m_244 = message.data().v144();
                break;
            case 0xc0000009:
                m_256 = message.data().v156();
                break;
            case 0xc0000006:
                m_260 = message.data().v160();
                break;
            case 0xc0000007:
                m_264 = message.data().v164();
                break;
            case 0xc000000a:
                m_268 = message.data().v168();
                break;
            case 0xc000000b:
                m_272 = message.data().v172();
                break;
            case 0xc000000c:
                m_276 = message.data().v176();
                break;
            case 0xc000000d:
                m_280 = message.data().v180();
                break;
            case 0xc000000e:
                m_284 = message.data().v184();
                break;
            case 0xc000000f:
                m_288 = message.data().v188();
                break;
            case 0xc0000010:
                m_292 = message.data().v192();
                break;
            case 0xc0000011:
                m_296 = message.data().v196();
                break;
            case 0xc0000012:
                m_312 = message.data().v212();
                break;
            case 0xc0000013:
                m_336 = message.data().v236();
                break;
            case 0xc0000014:
                m_384 = message.data().v284();
                break;
            case 0xc0000015:
                m_448 = message.data().v348();
                break;
            case 0xc0000016:
                m_452 = message.data().v352();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
