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

class TVTunerValueA {
public:
    TVTunerValueA &operator=(const TVTunerValueA &other) __asm__("FUN_089b4644");

private:
    int m_0[7];
};

class TVTunerValueB {
public:
    TVTunerValueB &operator=(const TVTunerValueB &other) __asm__("FUN_0907cba8");

private:
    int m_0[20];
};

class TVTunerValueC {
public:
    TVTunerValueC &operator=(const TVTunerValueC &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class TVTunerValueD {
public:
    TVTunerValueD &operator=(const TVTunerValueD &other) __asm__("FUN_091bf6c0");

private:
    int m_0[10];
};

class TVTunerValueE {
public:
    TVTunerValueE &operator=(const TVTunerValueE &other) __asm__("FUN_0907d3f4");

private:
    int m_0[20];
};

class TVTunerValueF {
public:
    TVTunerValueF &operator=(const TVTunerValueF &other) __asm__("FUN_091bf794");

private:
    int m_0[11];
};

struct TVTunerData {
    const int &v0() const { return m_0; }
    const TVTunerValueA &v4() const { return m_4; }
    const TVTunerValueB &v32() const { return m_32; }
    const int &v112() const { return m_112; }
    const int &v116() const { return m_116; }
    const int &v120() const { return m_120; }
    const int &v124() const { return m_124; }
    const int &v128() const { return m_128; }
    const int &v132() const { return m_132; }
    const int &v136() const { return m_136; }
    const int &v140() const { return m_140; }
    const int &v144() const { return m_144; }
    const TVTunerValueC &v148() const { return m_148; }
    const TVTunerValueC &v164() const { return m_164; }
    const int &v180() const { return m_180; }
    const int &v184() const { return m_184; }
    const int &v188() const { return m_188; }
    const TVTunerValueD &v192() const { return m_192; }
    const TVTunerValueE &v232() const { return m_232; }
    const signed char &v312() const { return m_312; }
    const int &v316() const { return m_316; }
    const CHBString &v320() const { return m_320; }
    const short &v324() const { return m_324; }
    const TVTunerValueF &v328() const { return m_328; }
    const int &v372() const { return m_372; }
    const signed char &v376() const { return m_376; }
    const int &v380() const { return m_380; }

    int m_0;
    TVTunerValueA m_4;
    TVTunerValueB m_32;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    TVTunerValueC m_148;
    TVTunerValueC m_164;
    int m_180;
    int m_184;
    int m_188;
    TVTunerValueD m_192;
    TVTunerValueE m_232;
    signed char m_312;
    int m_316;
    CHBString m_320;
    short m_324;
    TVTunerValueF m_328;
    int m_372;
    signed char m_376;
    int m_380;
};

class TVTunerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const TVTunerData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    TVTunerData m_data;
};

class CSPHTVTunerProxy {
public:
    void handleMessage(const TVTunerMessage &message) __asm__("FUN_091c1768");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    TVTunerValueA m_104;
    TVTunerValueB m_132;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    int m_236;
    int m_240;
    int m_244;
    TVTunerValueC m_248;
    TVTunerValueC m_264;
    int m_280;
    int m_284;
    int m_288;
    TVTunerValueD m_292;
    TVTunerValueE m_332;
    signed char m_412;
    int m_416;
    CHBString m_420;
    short m_424;
    TVTunerValueF m_428;
    int m_472;
    signed char m_476;
    char m_477[111];
    int m_588;
};

void CSPHTVTunerProxy::handleMessage(const TVTunerMessage &message)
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
                m_104 = message.data().v4();
                break;
            case 0xc0000002:
                m_132 = message.data().v32();
                break;
            case 0xc0000003:
                m_212 = message.data().v112();
                break;
            case 0xc0000004:
                m_216 = message.data().v116();
                break;
            case 0xc0000005:
                m_220 = message.data().v120();
                break;
            case 0xc0000013:
                m_224 = message.data().v124();
                break;
            case 0xc0000011:
                m_228 = message.data().v128();
                break;
            case 0xc0000006:
                m_232 = message.data().v132();
                break;
            case 0xc0000012:
                m_236 = message.data().v136();
                break;
            case 0xc0000007:
                m_240 = message.data().v140();
                break;
            case 0xc0000008:
                m_244 = message.data().v144();
                break;
            case 0xc000000c:
                m_248 = message.data().v148();
                break;
            case 0xc0000009:
                m_264 = message.data().v164();
                break;
            case 0xc000000a:
                m_280 = message.data().v180();
                break;
            case 0xc000000b:
                m_284 = message.data().v184();
                break;
            case 0xc000000d:
                m_288 = message.data().v188();
                break;
            case 0xc000000f:
                m_292 = message.data().v192();
                break;
            case 0xc0000010:
                m_332 = message.data().v232();
                break;
            case 0xc000000e:
                m_412 = message.data().v312();
                break;
            case 0xc0000014:
                m_416 = message.data().v316();
                break;
            case 0xc0000015:
                m_420 = message.data().v320();
                break;
            case 0xc0000016:
                m_424 = message.data().v324();
                break;
            case 0xc0000017:
                m_428 = message.data().v328();
                break;
            case 0xc0000018:
                m_472 = message.data().v372();
                break;
            case 0xc0000019:
                m_476 = message.data().v376();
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
                m_588 = message.data().v380();
                break;
            case 0x80000001:
                m_588 = message.data().v380();
                break;
            case 0x80000002:
                m_588 = message.data().v380();
                break;
            case 0x80000003:
                m_588 = message.data().v380();
                break;
            case 0x80000004:
                m_588 = message.data().v380();
                break;
            case 0x80000005:
                m_588 = message.data().v380();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
