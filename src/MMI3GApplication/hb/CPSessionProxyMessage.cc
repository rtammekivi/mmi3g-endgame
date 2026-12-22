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

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class SessionValueC {
public:
    SessionValueC &operator=(const SessionValueC &other) __asm__("FUN_0861f1d8");

private:
    int m_0[5];
};

class SessionValueD {
public:
    SessionValueD &operator=(const SessionValueD &other) __asm__("FUN_087253cc");

private:
    int m_0[2];
};

struct SessionAttributes {
    const SessionValueD &v0() const { return m_0; }
    const SessionValueC &v8() const { return m_8; }
    const int &v28() const { return m_28; }
    const CHBPairList &v32() const { return m_32; }
    const int &v48() const { return m_48; }
    const CHBPairList &v52() const { return m_52; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const char &v76() const { return m_76; }
    const CHBString &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const char &v88() const { return m_88; }
    const CHBString &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const CHBString &v100() const { return m_100; }
    const char &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const CHBString &v116() const { return m_116; }

    SessionValueD m_0;
    SessionValueC m_8;
    int m_28;
    CHBPairList m_32;
    int m_48;
    CHBPairList m_52;
    int m_68;
    int m_72;
    char m_76;
    CHBString m_80;
    int m_84;
    char m_88;
    CHBString m_92;
    int m_96;
    CHBString m_100;
    char m_104;
    int m_108;
    int m_112;
    CHBString m_116;
};

class SessionMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SessionValueD &v56() const { return m_56.m_0; }
    const SessionValueC &v64() const { return m_56.m_8; }
    const int &v84() const { return m_56.m_28; }
    const CHBPairList &v88() const { return m_56.m_32; }
    const int &v104() const { return m_56.m_48; }
    const CHBPairList &v108() const { return m_56.m_52; }
    const int &v124() const { return m_56.m_68; }
    const int &v128() const { return m_56.m_72; }
    const char &v132() const { return m_56.m_76; }
    const CHBString &v136() const { return m_56.m_80; }
    const int &v140() const { return m_56.m_84; }
    const char &v144() const { return m_56.m_88; }
    const CHBString &v148() const { return m_56.m_92; }
    const int &v152() const { return m_56.m_96; }
    const CHBString &v156() const { return m_56.m_100; }
    const char &v160() const { return m_56.m_104; }
    const int &v164() const { return m_56.m_108; }
    const int &v168() const { return m_56.m_112; }
    const CHBString &v172() const { return m_56.m_116; }
    const SessionAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    SessionAttributes m_56;
};

class CPSessionProxy {
public:
    void handleMessage(const SessionMessage &message) __asm__("FUN_08726e24");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    SessionValueD m_100;
    SessionValueC m_108;
    int m_128;
    CHBPairList m_132;
    int m_148;
    CHBPairList m_152;
    char m_168[76];
    int m_244;
    int m_248;
    char m_252;
    CHBString m_256;
    int m_260;
    char m_264;
    CHBString m_268;
    int m_272;
    CHBString m_276;
    char m_280;
    int m_284;
    int m_288;
    CHBString m_292;
};

void CPSessionProxy::handleMessage(const SessionMessage &message)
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
                m_108 = message.v64();
                break;
            case 0xc0000002:
                m_128 = message.v84();
                break;
            case 0xc0000003:
                m_132 = message.v88();
                break;
            case 0xc0000004:
                m_148 = message.v104();
                break;
            case 0xc0000005:
                m_152 = message.v108();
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
                m_244 = message.attributes().v68();
                m_248 = message.attributes().v72();
                m_252 = message.attributes().v76();
                m_256 = message.attributes().v80();
                break;
            case 0x80000001:
                m_260 = message.attributes().v84();
                m_264 = message.attributes().v88();
                m_268 = message.attributes().v92();
                break;
            case 0x80000002:
                m_272 = message.attributes().v96();
                m_276 = message.attributes().v100();
                m_280 = message.attributes().v104();
                m_284 = message.attributes().v108();
                m_288 = message.attributes().v112();
                m_292 = message.attributes().v116();
                break;
            case 0x80000003:
                m_272 = message.attributes().v96();
                m_276 = message.attributes().v100();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
