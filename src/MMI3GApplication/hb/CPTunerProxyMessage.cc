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

class TunerValueC {
public:
    TunerValueC &operator=(const TunerValueC &other) __asm__("FUN_0873946a");

private:
    int m_0[2];
};

struct TunerAttributes {
    const TunerValueC &v0() const { return m_0; }
    const CHBString &v8() const { return m_8; }
    const CHBString &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const int &v24() const { return m_24; }
    const CHBPairList &v28() const { return m_28; }
    const CHBPairList &v44() const { return m_44; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const int &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const char &v88() const { return m_88; }

    TunerValueC m_0;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
    CHBPairList m_28;
    CHBPairList m_44;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    char m_88;
};

class TunerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const TunerValueC &v56() const { return m_56.m_0; }
    const CHBString &v64() const { return m_56.m_8; }
    const CHBString &v68() const { return m_56.m_12; }
    const int &v72() const { return m_56.m_16; }
    const int &v76() const { return m_56.m_20; }
    const int &v80() const { return m_56.m_24; }
    const CHBPairList &v84() const { return m_56.m_28; }
    const CHBPairList &v100() const { return m_56.m_44; }
    const int &v116() const { return m_56.m_60; }
    const int &v120() const { return m_56.m_64; }
    const int &v124() const { return m_56.m_68; }
    const int &v128() const { return m_56.m_72; }
    const int &v132() const { return m_56.m_76; }
    const int &v136() const { return m_56.m_80; }
    const int &v140() const { return m_56.m_84; }
    const char &v144() const { return m_56.m_88; }
    const TunerAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    TunerAttributes m_56;
};

class CPTunerProxy {
public:
    void handleMessage(const TunerMessage &message) __asm__("FUN_08738194");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    TunerValueC m_100;
    CHBString m_108;
    CHBString m_112;
    int m_116;
    int m_120;
    int m_124;
    CHBPairList m_128;
    CHBPairList m_144;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    char m_184[64];
    int m_248;
    char m_252;
};

struct TunerEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const TunerEventMap eventMap __asm__("d_09cf66b0");

void CPTunerProxy::handleMessage(const TunerMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned attribute = id;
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
            case 0xc0000001:
                m_108 = message.v64();
                break;
            case 0xc0000000:
                m_112 = message.v68();
                break;
            case 0xc0000004:
                m_116 = message.v72();
                break;
            case 0xc0000003:
                m_120 = message.v76();
                break;
            case 0xc0000002:
                m_124 = message.v80();
                break;
            case 0xc0000005:
                m_128 = message.v84();
                break;
            case 0xc0000006:
                m_144 = message.v100();
                break;
            case 0xc0000007:
                m_160 = message.v116();
                break;
            case 0xc0000008:
                m_164 = message.v120();
                break;
            case 0xc0000009:
                m_168 = message.v124();
                break;
            case 0xc000000a:
                m_172 = message.v128();
                break;
            case 0xc000000b:
                m_176 = message.v132();
                break;
            case 0xc000000c:
                m_180 = message.v136();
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
            case 0x80000006:
                m_248 = message.attributes().v84();
                break;
            case 0x80000000:
                m_252 = message.attributes().v88();
                m_248 = message.attributes().v84();
                break;
            case 0x80000004:
                m_248 = message.attributes().v84();
                break;
            case 0x80000003:
                m_248 = message.attributes().v84();
                break;
            case 0x80000002:
                m_248 = message.attributes().v84();
                break;
            case 0x80000001:
                m_248 = message.attributes().v84();
                break;
            case 0x80000005:
                m_248 = message.attributes().v84();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = eventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
