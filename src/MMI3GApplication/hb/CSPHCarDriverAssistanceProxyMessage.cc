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

class CarDriverAssistanceValueA {
public:
    CarDriverAssistanceValueA &operator=(const CarDriverAssistanceValueA &other) __asm__("FUN_091542f4");

private:
    int m_0[6];
};

class CarDriverAssistanceValueB {
public:
    CarDriverAssistanceValueB &operator=(const CarDriverAssistanceValueB &other) __asm__("FUN_0915426c");

private:
    int m_0[4];
};

class CarDriverAssistanceValueC {
public:
    CarDriverAssistanceValueC &operator=(const CarDriverAssistanceValueC &other) __asm__("FUN_09154394");

private:
    int m_0[4];
};

class CarDriverAssistanceValueD {
public:
    CarDriverAssistanceValueD &operator=(const CarDriverAssistanceValueD &other) __asm__("FUN_09154414");

private:
    int m_0[2];
};

class CarDriverAssistanceValueE {
public:
    CarDriverAssistanceValueE &operator=(const CarDriverAssistanceValueE &other) __asm__("FUN_09154476");

private:
    int m_0;
};

struct CarDriverAssistanceData {
    const CarDriverAssistanceValueA &v0() const { return m_0; }
    const int &v24() const { return m_24; }
    const int &v28() const { return m_28; }
    const int &v32() const { return m_32; }
    const CarDriverAssistanceValueB &v36() const { return m_36; }
    const int &v52() const { return m_52; }
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const CarDriverAssistanceValueC &v68() const { return m_68; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const CarDriverAssistanceValueD &v96() const { return m_96; }
    const int &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const int &v116() const { return m_116; }
    const CarDriverAssistanceValueE &v120() const { return m_120; }
    const int &v124() const { return m_124; }

    CarDriverAssistanceValueA m_0;
    int m_24;
    int m_28;
    int m_32;
    CarDriverAssistanceValueB m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    CarDriverAssistanceValueC m_68;
    int m_84;
    int m_88;
    int m_92;
    CarDriverAssistanceValueD m_96;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    CarDriverAssistanceValueE m_120;
    int m_124;
};

class CarDriverAssistanceMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarDriverAssistanceData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarDriverAssistanceData m_data;
};

class CSPHCarDriverAssistanceProxy {
public:
    void handleMessage(const CarDriverAssistanceMessage &message) __asm__("FUN_09152cc8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarDriverAssistanceValueA m_100;
    int m_124;
    int m_128;
    int m_132;
    CarDriverAssistanceValueB m_136;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    CarDriverAssistanceValueC m_168;
    int m_184;
    int m_188;
    int m_192;
    CarDriverAssistanceValueD m_196;
    int m_204;
    int m_208;
    int m_212;
    int m_216;
    CarDriverAssistanceValueE m_220;
    int m_224;
};

void CSPHCarDriverAssistanceProxy::handleMessage(const CarDriverAssistanceMessage &message)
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
            case 0xc0000009:
                m_100 = message.data().v0();
                break;
            case 0xc0000003:
                m_124 = message.data().v24();
                break;
            case 0xc0000005:
                m_128 = message.data().v28();
                break;
            case 0xc000000f:
                m_132 = message.data().v32();
                break;
            case 0xc0000008:
                m_136 = message.data().v36();
                break;
            case 0xc000000d:
                m_152 = message.data().v52();
                break;
            case 0xc000000c:
                m_156 = message.data().v56();
                break;
            case 0xc0000004:
                m_160 = message.data().v60();
                break;
            case 0xc000000e:
                m_164 = message.data().v64();
                break;
            case 0xc000000a:
                m_168 = message.data().v68();
                break;
            case 0xc0000000:
                m_184 = message.data().v84();
                break;
            case 0xc0000001:
                m_188 = message.data().v88();
                break;
            case 0xc0000002:
                m_192 = message.data().v92();
                break;
            case 0xc000000b:
                m_196 = message.data().v96();
                break;
            case 0xc0000006:
                m_204 = message.data().v104();
                break;
            case 0xc0000007:
                m_208 = message.data().v108();
                break;
            case 0xc0000010:
                m_212 = message.data().v112();
                break;
            case 0xc0000011:
                m_216 = message.data().v116();
                break;
            case 0xc0000012:
                m_220 = message.data().v120();
                break;
            case 0xc0000013:
                m_224 = message.data().v124();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
