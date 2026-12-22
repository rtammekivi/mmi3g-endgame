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

class PlayerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const int &v76() const { return m_76; }
    const char &v80() const { return m_80; }
    const char &v81() const { return m_81; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const int &v100() const { return m_100; }
    const int &v104() const { return m_104; }
    const char &v108() const { return m_108; }
    const char &v109() const { return m_109; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    char m_80;
    char m_81;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    char m_108;
    char m_109;
};

class CPPlayerProxy {
public:
    void handleMessage(const PlayerMessage &message) __asm__("FUN_0876be30");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    char m_124;
    char m_125;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    char m_152;
    char m_153;
};

void CPPlayerProxy::handleMessage(const PlayerMessage &message)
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
                m_100 = message.v56();
                break;
            case 0xc0000001:
                m_104 = message.v60();
                break;
            case 0xc0000002:
                m_108 = message.v64();
                break;
            case 0xc0000003:
                m_112 = message.v68();
                break;
            case 0xc0000004:
                m_116 = message.v72();
                break;
            case 0xc0000005:
                m_120 = message.v76();
                break;
            case 0xc0000006:
                m_124 = message.v80();
                break;
            case 0xc0000007:
                m_125 = message.v81();
                break;
            case 0xc0000008:
                m_128 = message.v84();
                break;
            case 0xc0000009:
                m_132 = message.v88();
                break;
            case 0xc000000a:
                m_136 = message.v92();
                break;
            case 0xc000000b:
                m_140 = message.v96();
                break;
            case 0xc000000c:
                m_144 = message.v100();
                break;
            case 0xc000000d:
                m_148 = message.v104();
                break;
            case 0xc000000e:
                m_152 = message.v108();
                break;
            case 0xc000000f:
                m_153 = message.v109();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
