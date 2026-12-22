/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class DABTunerEngineeringValueA {
public:
    DABTunerEngineeringValueA &operator=(const DABTunerEngineeringValueA &other) __asm__("FUN_0916d548");

private:
    int m_0[6];
};

class DABTunerEngineeringValueB {
public:
    DABTunerEngineeringValueB &operator=(const DABTunerEngineeringValueB &other) __asm__("FUN_0916d2d8");

private:
    int m_0[5];
};

class DABTunerEngineeringValueC {
public:
    DABTunerEngineeringValueC &operator=(const DABTunerEngineeringValueC &other) __asm__("FUN_0916d3a4");

private:
    int m_0[6];
};

class DABTunerEngineeringValueD {
public:
    DABTunerEngineeringValueD &operator=(const DABTunerEngineeringValueD &other) __asm__("FUN_0916d474");

private:
    int m_0[15];
};

class CHBLogDevInfo {
public:
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");

private:
    int m_0;
};

struct DABTunerEngineeringRecord10 {
    char m_0[10];
};

struct DABTunerEngineeringRecord12 {
    char m_0[12];
};

struct DABTunerEngineeringRecord7 {
    char m_0[7];
};

struct DABTunerEngineeringPair8 {
    int m_0[2];
};

struct DABTunerEngineeringData {
    const int &v0() const { return m_0; }
    const DABTunerEngineeringRecord10 &v4() const { return m_4; }
    const DABTunerEngineeringRecord10 &v16() const { return m_16; }
    const signed char &v28() const { return m_28; }
    const signed char &v29() const { return m_29; }
    const int &v32() const { return m_32; }
    const DABTunerEngineeringRecord12 &v36() const { return m_36; }
    const DABTunerEngineeringRecord7 &v48() const { return m_48; }
    const DABTunerEngineeringValueA &v56() const { return m_56; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const DABTunerEngineeringPair8 &v100() const { return m_100; }
    const int &v108() const { return m_108; }
    const DABTunerEngineeringValueB &v112() const { return m_112; }
    const DABTunerEngineeringValueC &v132() const { return m_132; }
    const DABTunerEngineeringValueD &v156() const { return m_156; }
    const signed char &v216() const { return m_216; }
    const short &v218() const { return m_218; }
    const int &v220() const { return m_220; }
    const short &v224() const { return m_224; }
    const int &v228() const { return m_228; }
    const short &v232() const { return m_232; }
    const CHBLogDevInfo &v236() const { return m_236; }

    int m_0;
    DABTunerEngineeringRecord10 m_4;
    char m_14[2];
    DABTunerEngineeringRecord10 m_16;
    char m_26[2];
    signed char m_28;
    signed char m_29;
    int m_32;
    DABTunerEngineeringRecord12 m_36;
    DABTunerEngineeringRecord7 m_48;
    DABTunerEngineeringValueA m_56;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    DABTunerEngineeringPair8 m_100;
    int m_108;
    DABTunerEngineeringValueB m_112;
    DABTunerEngineeringValueC m_132;
    DABTunerEngineeringValueD m_156;
    signed char m_216;
    short m_218;
    int m_220;
    short m_224;
    int m_228;
    short m_232;
    CHBLogDevInfo m_236;
};

class DABTunerEngineeringMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const DABTunerEngineeringData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    DABTunerEngineeringData m_data;
};

class CSPHDABTunerEngineeringProxy {
public:
    void handleMessage(const DABTunerEngineeringMessage &message) __asm__("FUN_0916f2b8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    DABTunerEngineeringRecord10 m_104;
    char m_114[2];
    DABTunerEngineeringRecord10 m_116;
    char m_126[2];
    signed char m_128;
    signed char m_129;
    int m_132;
    DABTunerEngineeringRecord12 m_136;
    DABTunerEngineeringRecord7 m_148;
    DABTunerEngineeringValueA m_156;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    DABTunerEngineeringPair8 m_200;
    int m_208;
    DABTunerEngineeringValueB m_212;
    DABTunerEngineeringValueC m_232;
    DABTunerEngineeringValueD m_256;
    signed char m_316;
    short m_318;
    int m_320;
    short m_324;
    int m_328;
    short m_332;
    CHBLogDevInfo m_336;
};

void CSPHDABTunerEngineeringProxy::handleMessage(const DABTunerEngineeringMessage &message)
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
            case 0xc000000c:
                m_100 = message.data().v0();
                break;
            case 0xc000000b:
                m_104 = message.data().v4();
                break;
            case 0xc000000d:
                m_116 = message.data().v16();
                break;
            case 0xc000000e:
                m_128 = message.data().v28();
                break;
            case 0xc000000f:
                m_129 = message.data().v29();
                break;
            case 0xc0000010:
                m_132 = message.data().v32();
                break;
            case 0xc0000011:
                m_136 = message.data().v36();
                break;
            case 0xc000000a:
                m_148 = message.data().v48();
                break;
            case 0xc0000012:
                m_156 = message.data().v56();
                break;
            case 0xc0000006:
                m_180 = message.data().v80();
                break;
            case 0xc0000007:
                m_184 = message.data().v84();
                break;
            case 0xc0000009:
                m_188 = message.data().v88();
                break;
            case 0xc0000008:
                m_192 = message.data().v92();
                break;
            case 0xc0000013:
                m_196 = message.data().v96();
                break;
            case 0xc0000005:
                m_200 = message.data().v100();
                break;
            case 0xc0000014:
                m_208 = message.data().v108();
                break;
            case 0xc0000015:
                m_212 = message.data().v112();
                break;
            case 0xc0000016:
                m_232 = message.data().v132();
                break;
            case 0xc0000017:
                m_256 = message.data().v156();
                break;
            case 0xc0000018:
                m_316 = message.data().v216();
                break;
            case 0xc0000000:
                m_318 = message.data().v218();
                break;
            case 0xc0000001:
                m_320 = message.data().v220();
                break;
            case 0xc0000002:
                m_324 = message.data().v224();
                break;
            case 0xc0000003:
                m_328 = message.data().v228();
                break;
            case 0xc0000004:
                m_332 = message.data().v232();
                break;
            case 0xc0000019:
                m_336 = message.data().v236();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
