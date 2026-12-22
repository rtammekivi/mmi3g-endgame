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

class SoundValueA {
public:
    SoundValueA &operator=(const SoundValueA &other) __asm__("FUN_091a9f40");

private:
    int m_0[3];
};

class SoundValueB {
public:
    SoundValueB &operator=(const SoundValueB &other) __asm__("FUN_091a9f8c");

private:
    int m_0[2];
};

class SoundValueC {
public:
    SoundValueC &operator=(const SoundValueC &other) __asm__("FUN_091a9fe4");

private:
    int m_0[2];
};

class SoundValueD {
public:
    SoundValueD &operator=(const SoundValueD &other) __asm__("FUN_091aa028");

private:
    int m_0[2];
};

class SoundValueE {
public:
    SoundValueE &operator=(const SoundValueE &other) __asm__("FUN_091aa06c");

private:
    int m_0[2];
};

class SoundValueF {
public:
    SoundValueF &operator=(const SoundValueF &other) __asm__("FUN_091aa0b0");

private:
    int m_0[2];
};

class SoundValueG {
public:
    SoundValueG &operator=(const SoundValueG &other) __asm__("FUN_091aa0f4");

private:
    int m_0[2];
};

class SoundValueH {
public:
    SoundValueH &operator=(const SoundValueH &other) __asm__("FUN_091aa138");

private:
    int m_0[2];
};

class SoundValueI {
public:
    SoundValueI &operator=(const SoundValueI &other) __asm__("FUN_091aa17c");

private:
    int m_0[2];
};

class SoundValueJ {
public:
    SoundValueJ &operator=(const SoundValueJ &other) __asm__("FUN_091aa1c0");

private:
    int m_0[2];
};

class SoundValueK {
public:
    SoundValueK &operator=(const SoundValueK &other) __asm__("FUN_091aa202");

private:
    int m_0[2];
};

class SoundValueL {
public:
    SoundValueL &operator=(const SoundValueL &other) __asm__("FUN_091aa242");

private:
    int m_0[2];
};

class SoundValueM {
public:
    SoundValueM &operator=(const SoundValueM &other) __asm__("FUN_091aa286");

private:
    int m_0;
};

class SoundValueN {
public:
    SoundValueN &operator=(const SoundValueN &other) __asm__("FUN_091aa2f2");

private:
    int m_0[12];
};

class SoundValueO {
public:
    SoundValueO &operator=(const SoundValueO &other) __asm__("FUN_091aa362");

private:
    int m_0[7];
};

struct SoundData {
    const SoundValueA &v0() const { return m_0; }
    const SoundValueB &v12() const { return m_12; }
    const SoundValueC &v20() const { return m_20; }
    const SoundValueD &v28() const { return m_28; }
    const SoundValueE &v36() const { return m_36; }
    const SoundValueF &v44() const { return m_44; }
    const SoundValueG &v52() const { return m_52; }
    const SoundValueH &v60() const { return m_60; }
    const SoundValueI &v68() const { return m_68; }
    const SoundValueJ &v76() const { return m_76; }
    const SoundValueK &v84() const { return m_84; }
    const SoundValueL &v92() const { return m_92; }
    const SoundValueM &v100() const { return m_100; }
    const SoundValueM &v104() const { return m_104; }
    const SoundValueM &v108() const { return m_108; }
    const SoundValueM &v112() const { return m_112; }
    const SoundValueM &v116() const { return m_116; }
    const SoundValueM &v120() const { return m_120; }
    const SoundValueM &v124() const { return m_124; }
    const SoundValueM &v128() const { return m_128; }
    const int &v132() const { return m_132; }
    const SoundValueN &v136() const { return m_136; }
    const SoundValueO &v184() const { return m_184; }
    const int &v212() const { return m_212; }
    const int &v216() const { return m_216; }
    const SoundValueM &v220() const { return m_220; }
    const int &v224() const { return m_224; }
    const int &v228() const { return m_228; }
    const short &v232() const { return m_232; }
    const int &v236() const { return m_236; }

    SoundValueA m_0;
    SoundValueB m_12;
    SoundValueC m_20;
    SoundValueD m_28;
    SoundValueE m_36;
    SoundValueF m_44;
    SoundValueG m_52;
    SoundValueH m_60;
    SoundValueI m_68;
    SoundValueJ m_76;
    SoundValueK m_84;
    SoundValueL m_92;
    SoundValueM m_100;
    SoundValueM m_104;
    SoundValueM m_108;
    SoundValueM m_112;
    SoundValueM m_116;
    SoundValueM m_120;
    SoundValueM m_124;
    SoundValueM m_128;
    int m_132;
    SoundValueN m_136;
    SoundValueO m_184;
    int m_212;
    int m_216;
    SoundValueM m_220;
    int m_224;
    int m_228;
    short m_232;
    int m_236;
};

class SoundMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SoundData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    SoundData m_data;
};

class CSPHSoundProxy {
public:
    void handleMessage(const SoundMessage &message) __asm__("FUN_091adf00");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    SoundValueA m_100;
    SoundValueB m_112;
    SoundValueC m_120;
    SoundValueD m_128;
    SoundValueE m_136;
    SoundValueF m_144;
    SoundValueG m_152;
    SoundValueH m_160;
    SoundValueI m_168;
    SoundValueJ m_176;
    SoundValueK m_184;
    SoundValueL m_192;
    SoundValueM m_200;
    SoundValueM m_204;
    SoundValueM m_208;
    SoundValueM m_212;
    SoundValueM m_216;
    SoundValueM m_220;
    SoundValueM m_224;
    SoundValueM m_228;
    int m_232;
    SoundValueN m_236;
    SoundValueO m_284;
    int m_312;
    char m_316[120];
    int m_436;
    SoundValueM m_440;
    int m_444;
    int m_448;
    short m_452;
    int m_456;
};

void CSPHSoundProxy::handleMessage(const SoundMessage &message)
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
            case 0xc0000000:
                m_112 = message.data().v12();
                break;
            case 0xc0000001:
                m_120 = message.data().v20();
                break;
            case 0xc0000002:
                m_128 = message.data().v28();
                break;
            case 0xc0000003:
                m_136 = message.data().v36();
                break;
            case 0xc0000004:
                m_144 = message.data().v44();
                break;
            case 0xc000000a:
                m_152 = message.data().v52();
                break;
            case 0xc0000005:
                m_160 = message.data().v60();
                break;
            case 0xc0000006:
                m_168 = message.data().v68();
                break;
            case 0xc0000007:
                m_176 = message.data().v76();
                break;
            case 0xc0000008:
                m_184 = message.data().v84();
                break;
            case 0xc000000b:
                m_192 = message.data().v92();
                break;
            case 0xc000000e:
                m_200 = message.data().v100();
                break;
            case 0xc000000f:
                m_204 = message.data().v104();
                break;
            case 0xc000000c:
                m_208 = message.data().v108();
                break;
            case 0xc000000d:
                m_212 = message.data().v112();
                break;
            case 0xc0000010:
                m_216 = message.data().v116();
                break;
            case 0xc0000011:
                m_220 = message.data().v120();
                break;
            case 0xc0000012:
                m_224 = message.data().v124();
                break;
            case 0xc0000013:
                m_228 = message.data().v128();
                break;
            case 0xc0000014:
                m_232 = message.data().v132();
                break;
            case 0xc0000015:
                m_236 = message.data().v136();
                break;
            case 0xc0000016:
                m_284 = message.data().v184();
                break;
            case 0xc0000017:
                m_312 = message.data().v212();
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
                m_436 = message.data().v216();
                m_440 = message.data().v220();
                break;
            case 0x80000001:
                m_436 = message.data().v216();
                m_440 = message.data().v220();
                break;
            case 0x80000004:
                m_436 = message.data().v216();
                m_444 = message.data().v224();
                break;
            case 0x80000005:
                m_448 = message.data().v228();
                m_440 = message.data().v220();
                break;
            case 0x80000002:
                m_452 = message.data().v232();
                m_456 = message.data().v236();
                break;
            case 0x80000003:
                m_452 = message.data().v232();
                m_456 = message.data().v236();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
