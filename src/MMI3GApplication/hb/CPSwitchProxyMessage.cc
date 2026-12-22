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

class SwitchMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const int &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const int &v100() const { return m_100; }
    const int &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }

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
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};

class CPSwitchProxy {
public:
    void handleMessage(const SwitchMessage &message) __asm__("FUN_0871e0f8");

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
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    char m_152[60];
    int m_212;
    int m_216;
};

void CPSwitchProxy::handleMessage(const SwitchMessage &message)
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
                m_100 = message.v56();
                break;
            case 0xc0000000:
                m_104 = message.v60();
                break;
            case 0xc0000001:
                m_108 = message.v64();
                break;
            case 0xc0000002:
                m_112 = message.v68();
                break;
            case 0xc0000003:
                m_116 = message.v72();
                break;
            case 0xc0000004:
                m_120 = message.v76();
                break;
            case 0xc0000005:
                m_124 = message.v80();
                break;
            case 0xc0000006:
                m_128 = message.v84();
                break;
            case 0xc0000007:
                m_132 = message.v88();
                break;
            case 0xc0000008:
                m_136 = message.v92();
                break;
            case 0xc0000009:
                m_140 = message.v96();
                break;
            case 0xc000000a:
                m_144 = message.v100();
                break;
            case 0xc000000c:
                m_148 = message.v104();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000) {
                m_212 = message.v108();
                m_216 = message.v112();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
