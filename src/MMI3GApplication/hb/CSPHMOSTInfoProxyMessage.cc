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

class MOSTInfoValueA {
public:
    MOSTInfoValueA &operator=(const MOSTInfoValueA &other) __asm__("FUN_09194580");

private:
    int m_0;
};

class CHBReportData {
public:
    CHBReportData &operator=(const CHBReportData &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CHBLogDevInfo {
public:
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");

private:
    int m_0[4];
};

class MOSTInfoMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const signed char &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const MOSTInfoValueA &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const short &v72() const { return m_72; }
    const signed char &v74() const { return m_74; }
    const int &v76() const { return m_76; }
    const CHBReportData &v80() const { return m_80; }
    const CHBLogDevInfo &v96() const { return m_96; }
    const short &v112() const { return m_112; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    signed char m_56;
    int m_60;
    MOSTInfoValueA m_64;
    int m_68;
    short m_72;
    signed char m_74;
    int m_76;
    CHBReportData m_80;
    CHBLogDevInfo m_96;
    short m_112;
};

class CSPHMOSTInfoProxy {
public:
    void handleMessage(const MOSTInfoMessage &message) __asm__("FUN_091953fc");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    signed char m_100;
    int m_104;
    MOSTInfoValueA m_108;
    char m_112[40];
    int m_152;
    short m_156;
    signed char m_158;
    int m_160;
    CHBReportData m_164;
    CHBLogDevInfo m_180;
    short m_196;
};

void CSPHMOSTInfoProxy::handleMessage(const MOSTInfoMessage &message)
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
                m_152 = message.v68();
                m_156 = message.v72();
                m_158 = message.v74();
                m_160 = message.v76();
                m_164 = message.v80();
                break;
            case 0x80000001:
                m_152 = message.v68();
                m_156 = message.v72();
                m_180 = message.v96();
                break;
            case 0x80000002:
                m_152 = message.v68();
                m_158 = message.v74();
                m_156 = message.v72();
                m_196 = message.v112();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
