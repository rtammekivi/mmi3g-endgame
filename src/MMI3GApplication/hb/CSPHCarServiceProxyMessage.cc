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

class CHBReportData {
public:
    CHBReportData &operator=(const CHBReportData &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CarServiceValueA {
public:
    CarServiceValueA &operator=(const CarServiceValueA &other) __asm__("FUN_0915fbc8");

private:
    int m_0[14];
};

class CarServiceValueB {
public:
    CarServiceValueB &operator=(const CarServiceValueB &other) __asm__("FUN_0915fcf4");

private:
    int m_0[4];
};

class CarServiceValueC {
public:
    CarServiceValueC &operator=(const CarServiceValueC &other) __asm__("FUN_0915fd8a");

private:
    int m_0;
};

class CarServiceValueD {
public:
    CarServiceValueD &operator=(const CarServiceValueD &other) __asm__("FUN_0915fe00");

private:
    int m_0[5];
};

struct CarServiceData {
    const int &v0() const { return m_0; }
    const signed char &v4() const { return m_4; }
    const CHBReportData &v8() const { return m_8; }
    const CarServiceValueA &v24() const { return m_24; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const CarServiceValueB &v88() const { return m_88; }
    const CarServiceValueC &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const short &v116() const { return m_116; }
    const short &v118() const { return m_118; }
    const int &v120() const { return m_120; }
    const CarServiceValueD &v124() const { return m_124; }
    const int &v144() const { return m_144; }
    const int &v148() const { return m_148; }
    const int &v152() const { return m_152; }
    const int &v156() const { return m_156; }
    const int &v160() const { return m_160; }
    const int &v164() const { return m_164; }
    const int &v168() const { return m_168; }
    const int &v172() const { return m_172; }
    const int &v176() const { return m_176; }
    const int &v180() const { return m_180; }
    const int &v184() const { return m_184; }

    int m_0;
    signed char m_4;
    CHBReportData m_8;
    CarServiceValueA m_24;
    int m_80;
    int m_84;
    CarServiceValueB m_88;
    CarServiceValueC m_104;
    int m_108;
    int m_112;
    short m_116;
    short m_118;
    int m_120;
    CarServiceValueD m_124;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
};

class CarServiceMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarServiceData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarServiceData m_data;
};

class CSPHCarServiceProxy {
public:
    void handleMessage(const CarServiceMessage &message) __asm__("FUN_091626b0");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    signed char m_104;
    CHBReportData m_108;
    CarServiceValueA m_124;
    int m_180;
    int m_184;
    CarServiceValueB m_188;
    CarServiceValueC m_204;
    int m_208;
    int m_212;
    short m_216;
    short m_218;
    int m_220;
    CarServiceValueD m_224;
    int m_244;
    int m_248;
    int m_252;
    int m_256;
    int m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
};

void CSPHCarServiceProxy::handleMessage(const CarServiceMessage &message)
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
            case 0xc0000008:
                m_104 = message.data().v4();
                break;
            case 0xc0000001:
                m_108 = message.data().v8();
                break;
            case 0xc0000002:
                m_124 = message.data().v24();
                break;
            case 0xc0000009:
                m_180 = message.data().v80();
                break;
            case 0xc000000a:
                m_184 = message.data().v84();
                break;
            case 0xc0000003:
                m_188 = message.data().v88();
                break;
            case 0xc0000004:
                m_204 = message.data().v104();
                break;
            case 0xc0000005:
                m_208 = message.data().v108();
                break;
            case 0xc0000006:
                m_212 = message.data().v112();
                break;
            case 0xc000000b:
                m_216 = message.data().v116();
                break;
            case 0xc000000c:
                m_218 = message.data().v118();
                break;
            case 0xc0000007:
                m_220 = message.data().v120();
                break;
            case 0xc000000d:
                m_224 = message.data().v124();
                break;
            case 0xc000000e:
                m_244 = message.data().v144();
                break;
            case 0xc000000f:
                m_248 = message.data().v148();
                break;
            case 0xc0000010:
                m_252 = message.data().v152();
                break;
            case 0xc0000011:
                m_256 = message.data().v156();
                break;
            case 0xc0000012:
                m_260 = message.data().v160();
                break;
            case 0xc0000013:
                m_264 = message.data().v164();
                break;
            case 0xc0000014:
                m_268 = message.data().v168();
                break;
            case 0xc0000015:
                m_272 = message.data().v172();
                break;
            case 0xc0000016:
                m_276 = message.data().v176();
                break;
            case 0xc0000017:
                m_280 = message.data().v180();
                break;
            case 0xc0000018:
                m_284 = message.data().v184();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
