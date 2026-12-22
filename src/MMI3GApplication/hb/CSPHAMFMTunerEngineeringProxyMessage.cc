/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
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

class AMFMTunerEngineeringValueA {
public:
    AMFMTunerEngineeringValueA &operator=(const AMFMTunerEngineeringValueA &other) __asm__("FUN_09074994");

private:
    int m_0[4];
};

class AMFMTunerEngineeringValueB {
public:
    AMFMTunerEngineeringValueB &operator=(const AMFMTunerEngineeringValueB &other) __asm__("FUN_09074b7c");

private:
    int m_0[4];
};

class AMFMTunerEngineeringValueC {
public:
    AMFMTunerEngineeringValueC &operator=(const AMFMTunerEngineeringValueC &other) __asm__("FUN_09075076");

private:
    int m_0[4];
};

class AMFMTunerEngineeringValueD {
public:
    AMFMTunerEngineeringValueD &operator=(const AMFMTunerEngineeringValueD &other) __asm__("FUN_09074cdc");

private:
    int m_0[7];
};

class AMFMTunerEngineeringValueE {
public:
    AMFMTunerEngineeringValueE &operator=(const AMFMTunerEngineeringValueE &other) __asm__("FUN_09074f9e");

private:
    int m_0[10];
};

class AMFMTunerEngineeringValueF {
public:
    AMFMTunerEngineeringValueF &operator=(const AMFMTunerEngineeringValueF &other) __asm__("FUN_09074db0");

private:
    int m_0[3];
};

struct AMFMTunerEngineeringRecord12 {
    int m_0[3];
};

struct AMFMTunerEngineeringRecord44 {
    int m_0[11];
};

struct AMFMTunerEngineeringRecord11 {
    char m_0[11];
};

struct AMFMTunerEngineeringRecord28 {
    int m_0[7];
};

struct AMFMTunerEngineeringRecord40 {
    int m_0[10];
};

struct AMFMTunerEngineeringData {
    const int &v0() const { return m_0; }
    const AMFMTunerEngineeringRecord12 &v4() const { return m_4; }
    const AMFMTunerEngineeringRecord44 &v16() const { return m_16; }
    const AMFMTunerEngineeringRecord11 &v60() const { return m_60; }
    const AMFMTunerEngineeringRecord28 &v72() const { return m_72; }
    const AMFMTunerEngineeringRecord40 &v100() const { return m_100; }
    const AMFMTunerEngineeringValueA &v140() const { return m_140; }
    const int &v156() const { return m_156; }
    const AMFMTunerEngineeringValueB &v160() const { return m_160; }
    const int &v176() const { return m_176; }
    const int &v180() const { return m_180; }
    const CHBString &v184() const { return m_184; }
    const signed char &v188() const { return m_188; }
    const int &v192() const { return m_192; }
    const int &v196() const { return m_196; }
    const AMFMTunerEngineeringValueC &v200() const { return m_200; }
    const signed char &v216() const { return m_216; }
    const AMFMTunerEngineeringValueD &v220() const { return m_220; }
    const CHBString &v248() const { return m_248; }
    const AMFMTunerEngineeringValueE &v252() const { return m_252; }
    const AMFMTunerEngineeringValueF &v292() const { return m_292; }
    const int &v304() const { return m_304; }
    const int &v308() const { return m_308; }

    int m_0;
    AMFMTunerEngineeringRecord12 m_4;
    AMFMTunerEngineeringRecord44 m_16;
    AMFMTunerEngineeringRecord11 m_60;
    AMFMTunerEngineeringRecord28 m_72;
    AMFMTunerEngineeringRecord40 m_100;
    AMFMTunerEngineeringValueA m_140;
    int m_156;
    AMFMTunerEngineeringValueB m_160;
    int m_176;
    int m_180;
    CHBString m_184;
    signed char m_188;
    int m_192;
    int m_196;
    AMFMTunerEngineeringValueC m_200;
    signed char m_216;
    AMFMTunerEngineeringValueD m_220;
    CHBString m_248;
    AMFMTunerEngineeringValueE m_252;
    AMFMTunerEngineeringValueF m_292;
    int m_304;
    int m_308;
};

class AMFMTunerEngineeringMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const AMFMTunerEngineeringData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    AMFMTunerEngineeringData m_data;
};

class CSPHAMFMTunerEngineeringProxy {
public:
    void handleMessage(const AMFMTunerEngineeringMessage &message) __asm__("FUN_0912fa28");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    AMFMTunerEngineeringRecord12 m_104;
    AMFMTunerEngineeringRecord44 m_116;
    AMFMTunerEngineeringRecord11 m_160;
    AMFMTunerEngineeringRecord28 m_172;
    AMFMTunerEngineeringRecord40 m_200;
    AMFMTunerEngineeringValueA m_240;
    int m_256;
    AMFMTunerEngineeringValueB m_260;
    int m_276;
    int m_280;
    CHBString m_284;
    signed char m_288;
    int m_292;
    int m_296;
    AMFMTunerEngineeringValueC m_300;
    signed char m_316;
    AMFMTunerEngineeringValueD m_320;
    CHBString m_348;
    AMFMTunerEngineeringValueE m_352;
    AMFMTunerEngineeringValueF m_392;
    int m_404;
    int m_408;
};

void CSPHAMFMTunerEngineeringProxy::handleMessage(const AMFMTunerEngineeringMessage &message)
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
            case 0xc000000b:
                m_100 = message.data().v0();
                break;
            case 0xc0000005:
                m_104 = message.data().v4();
                break;
            case 0xc0000006:
                m_116 = message.data().v16();
                break;
            case 0xc0000007:
                m_160 = message.data().v60();
                break;
            case 0xc0000008:
                m_172 = message.data().v72();
                break;
            case 0xc0000009:
                m_200 = message.data().v100();
                break;
            case 0xc000000a:
                m_240 = message.data().v140();
                break;
            case 0xc000000c:
                m_256 = message.data().v156();
                break;
            case 0xc000000d:
                m_260 = message.data().v160();
                break;
            case 0xc000000e:
                m_276 = message.data().v176();
                break;
            case 0xc0000000:
                m_280 = message.data().v180();
                break;
            case 0xc0000001:
                m_284 = message.data().v184();
                break;
            case 0xc0000002:
                m_288 = message.data().v188();
                break;
            case 0xc0000003:
                m_292 = message.data().v192();
                break;
            case 0xc0000004:
                m_296 = message.data().v196();
                break;
            case 0xc000000f:
                m_300 = message.data().v200();
                break;
            case 0xc0000010:
                m_316 = message.data().v216();
                break;
            case 0xc0000011:
                m_320 = message.data().v220();
                break;
            case 0xc0000012:
                m_348 = message.data().v248();
                break;
            case 0xc0000013:
                m_352 = message.data().v252();
                break;
            case 0xc0000014:
                m_392 = message.data().v292();
                break;
            case 0xc0000015:
                m_404 = message.data().v304();
                break;
            case 0xc0000016:
                m_408 = message.data().v308();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
