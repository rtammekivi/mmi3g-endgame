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

class DABTunerValueA {
public:
    DABTunerValueA &operator=(const DABTunerValueA &other) __asm__("FUN_09076084");

private:
    int m_0[4];
};

class DABTunerValueB {
public:
    DABTunerValueB &operator=(const DABTunerValueB &other) __asm__("FUN_09076ca8");

private:
    int m_0[9];
};

class DABTunerValueC {
public:
    DABTunerValueC &operator=(const DABTunerValueC &other) __asm__("FUN_09076178");

private:
    int m_0[7];
};

class DABTunerValueD {
public:
    DABTunerValueD &operator=(const DABTunerValueD &other) __asm__("FUN_09076748");

private:
    int m_0[2];
};

class DABTunerValueE {
public:
    DABTunerValueE &operator=(const DABTunerValueE &other) __asm__("FUN_09168a30");

private:
    int m_0[7];
};

class DABTunerValueF {
public:
    DABTunerValueF &operator=(const DABTunerValueF &other) __asm__("FUN_09168b04");

private:
    int m_0[12];
};

class DABTunerValueG {
public:
    DABTunerValueG &operator=(const DABTunerValueG &other) __asm__("FUN_09168bd8");

private:
    int m_0[10];
};

class DABTunerValueH {
public:
    DABTunerValueH &operator=(const DABTunerValueH &other) __asm__("FUN_09168fe0");

private:
    int m_0[15];
};

class DABTunerValueI {
public:
    DABTunerValueI &operator=(const DABTunerValueI &other) __asm__("FUN_09168cac");

private:
    int m_0[5];
};

class DABTunerValueJ {
public:
    DABTunerValueJ &operator=(const DABTunerValueJ &other) __asm__("FUN_090765f8");

private:
    int m_0[4];
};

class DABTunerValueK {
public:
    DABTunerValueK &operator=(const DABTunerValueK &other) __asm__("FUN_09076800");

private:
    int m_0[10];
};

struct DABTunerData {
    const DABTunerValueA &v0() const { return m_0; }
    const DABTunerValueB &v16() const { return m_16; }
    const DABTunerValueC &v52() const { return m_52; }
    const DABTunerValueD &v80() const { return m_80; }
    const DABTunerValueE &v88() const { return m_88; }
    const DABTunerValueF &v116() const { return m_116; }
    const DABTunerValueG &v164() const { return m_164; }
    const DABTunerValueH &v204() const { return m_204; }
    const DABTunerValueI &v264() const { return m_264; }
    const DABTunerValueJ &v284() const { return m_284; }
    const int &v300() const { return m_300; }
    const signed char &v304() const { return m_304; }
    const int &v308() const { return m_308; }
    const int &v312() const { return m_312; }
    const int &v316() const { return m_316; }
    const short &v320() const { return m_320; }
    const int &v324() const { return m_324; }
    const int &v328() const { return m_328; }
    const short &v332() const { return m_332; }
    const DABTunerValueK &v336() const { return m_336; }
    const int &v376() const { return m_376; }
    const CHBString &v380() const { return m_380; }
    const int &v384() const { return m_384; }
    const int &v388() const { return m_388; }
    const int &v392() const { return m_392; }
    const int &v396() const { return m_396; }

    DABTunerValueA m_0;
    DABTunerValueB m_16;
    DABTunerValueC m_52;
    DABTunerValueD m_80;
    DABTunerValueE m_88;
    DABTunerValueF m_116;
    DABTunerValueG m_164;
    DABTunerValueH m_204;
    DABTunerValueI m_264;
    DABTunerValueJ m_284;
    int m_300;
    signed char m_304;
    int m_308;
    int m_312;
    int m_316;
    short m_320;
    int m_324;
    int m_328;
    short m_332;
    DABTunerValueK m_336;
    int m_376;
    CHBString m_380;
    int m_384;
    int m_388;
    int m_392;
    int m_396;
};

class DABTunerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const DABTunerData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    DABTunerData m_data;
};

class CSPHDABTunerProxy {
public:
    void handleMessage(const DABTunerMessage &message) __asm__("FUN_0916ac3c");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    DABTunerValueA m_100;
    DABTunerValueB m_116;
    DABTunerValueC m_152;
    DABTunerValueD m_180;
    DABTunerValueE m_188;
    DABTunerValueF m_216;
    DABTunerValueG m_264;
    DABTunerValueH m_304;
    DABTunerValueI m_364;
    DABTunerValueJ m_384;
    int m_400;
    signed char m_404;
    int m_408;
    int m_412;
    int m_416;
    short m_420;
    int m_424;
    int m_428;
    short m_432;
    DABTunerValueK m_436;
    int m_476;
    CHBString m_480;
    char m_484[104];
    int m_588;
    int m_592;
    int m_596;
    int m_600;
};

void CSPHDABTunerProxy::handleMessage(const DABTunerMessage &message)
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
                m_116 = message.data().v16();
                break;
            case 0xc0000002:
                m_152 = message.data().v52();
                break;
            case 0xc0000003:
                m_180 = message.data().v80();
                break;
            case 0xc0000004:
                m_188 = message.data().v88();
                break;
            case 0xc0000005:
                m_216 = message.data().v116();
                break;
            case 0xc0000006:
                m_264 = message.data().v164();
                break;
            case 0xc0000007:
                m_304 = message.data().v204();
                break;
            case 0xc0000008:
                m_364 = message.data().v264();
                break;
            case 0xc0000009:
                m_384 = message.data().v284();
                break;
            case 0xc000000a:
                m_400 = message.data().v300();
                break;
            case 0xc000000b:
                m_404 = message.data().v304();
                break;
            case 0xc000000c:
                m_408 = message.data().v308();
                break;
            case 0xc000000d:
                m_412 = message.data().v312();
                break;
            case 0xc000000e:
                m_416 = message.data().v316();
                break;
            case 0xc0000013:
                m_420 = message.data().v320();
                break;
            case 0xc0000014:
                m_424 = message.data().v324();
                break;
            case 0xc000000f:
                m_428 = message.data().v328();
                break;
            case 0xc0000015:
                m_432 = message.data().v332();
                break;
            case 0xc0000010:
                m_436 = message.data().v336();
                break;
            case 0xc0000011:
                m_476 = message.data().v376();
                break;
            case 0xc0000012:
                m_480 = message.data().v380();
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
                m_588 = message.data().v384();
                break;
            case 0x80000001:
                m_592 = message.data().v388();
                break;
            case 0x80000002:
                m_596 = message.data().v392();
                break;
            case 0x80000003:
                m_600 = message.data().v396();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
