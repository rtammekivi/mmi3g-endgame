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

class CarLightValueA {
public:
    CarLightValueA &operator=(const CarLightValueA &other) __asm__("FUN_09159dfc");

private:
    int m_0[8];
};

class CarLightValueB {
public:
    CarLightValueB &operator=(const CarLightValueB &other) __asm__("FUN_09159d40");

private:
    int m_0[6];
};

class CarLightMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarLightValueA &v56() const { return m_56; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const int &v100() const { return m_100; }
    const int &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const int &v116() const { return m_116; }
    const CarLightValueB &v120() const { return m_120; }
    const int &v144() const { return m_144; }
    const int &v148() const { return m_148; }
    const int &v152() const { return m_152; }
    const int &v156() const { return m_156; }
    const int &v160() const { return m_160; }
    const int &v164() const { return m_164; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarLightValueA m_56;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    CarLightValueB m_120;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
};

class CSPHCarLightProxy {
public:
    void handleMessage(const CarLightMessage &message) __asm__("FUN_0915b818");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarLightValueA m_100;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    CarLightValueB m_164;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
};

void CSPHCarLightProxy::handleMessage(const CarLightMessage &message)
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
            case 0xc000000d:
                m_100 = message.v56();
                break;
            case 0xc000000f:
                m_132 = message.v88();
                break;
            case 0xc000000e:
                m_136 = message.v92();
                break;
            case 0xc0000005:
                m_140 = message.v96();
                break;
            case 0xc0000006:
                m_144 = message.v100();
                break;
            case 0xc0000007:
                m_148 = message.v104();
                break;
            case 0xc0000008:
                m_152 = message.v108();
                break;
            case 0xc0000009:
                m_156 = message.v112();
                break;
            case 0xc000000a:
                m_160 = message.v116();
                break;
            case 0xc000000b:
                m_164 = message.v120();
                break;
            case 0xc0000003:
                m_188 = message.v144();
                break;
            case 0xc0000001:
                m_192 = message.v148();
                break;
            case 0xc0000000:
                m_196 = message.v152();
                break;
            case 0xc0000002:
                m_200 = message.v156();
                break;
            case 0xc000000c:
                m_204 = message.v160();
                break;
            case 0xc0000004:
                m_208 = message.v164();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
