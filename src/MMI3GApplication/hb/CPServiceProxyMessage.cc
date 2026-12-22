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

class CIntList {
public:
    CIntList &operator=(const CIntList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class ServiceValueD {
public:
    ServiceValueD &operator=(const ServiceValueD &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

struct ServiceAttributes {
    const CHBString &v0() const { return m_0; }
    const CHBPairList &v4() const { return m_4; }
    const CStringList &v20() const { return m_20; }
    const CHBPairList &v36() const { return m_36; }
    const CIntList &v52() const { return m_52; }
    const CHBPairList &v68() const { return m_68; }
    const char &v84() const { return m_84; }
    const char &v85() const { return m_85; }
    const CStringList &v88() const { return m_88; }
    const CIntList &v104() const { return m_104; }
    const int &v120() const { return m_120; }
    const int &v124() const { return m_124; }
    const ServiceValueD &v128() const { return m_128; }
    const CHBPairList &v144() const { return m_144; }
    const int &v160() const { return m_160; }
    const int &v164() const { return m_164; }
    const int &v168() const { return m_168; }
    const int &v172() const { return m_172; }
    const int &v176() const { return m_176; }
    const int &v180() const { return m_180; }
    const CHBString &v184() const { return m_184; }
    const CHBString &v188() const { return m_188; }
    const CHBString &v192() const { return m_192; }
    const CHBString &v196() const { return m_196; }

    CHBString m_0;
    CHBPairList m_4;
    CStringList m_20;
    CHBPairList m_36;
    CIntList m_52;
    CHBPairList m_68;
    char m_84;
    char m_85;
    CStringList m_88;
    CIntList m_104;
    int m_120;
    int m_124;
    ServiceValueD m_128;
    CHBPairList m_144;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    CHBString m_184;
    CHBString m_188;
    CHBString m_192;
    CHBString m_196;
};

class ServiceMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CHBString &v56() const { return m_56.m_0; }
    const CHBPairList &v60() const { return m_56.m_4; }
    const CStringList &v76() const { return m_56.m_20; }
    const CHBPairList &v92() const { return m_56.m_36; }
    const CIntList &v108() const { return m_56.m_52; }
    const CHBPairList &v124() const { return m_56.m_68; }
    const char &v140() const { return m_56.m_84; }
    const char &v141() const { return m_56.m_85; }
    const CStringList &v144() const { return m_56.m_88; }
    const CIntList &v160() const { return m_56.m_104; }
    const int &v176() const { return m_56.m_120; }
    const int &v180() const { return m_56.m_124; }
    const ServiceValueD &v184() const { return m_56.m_128; }
    const CHBPairList &v200() const { return m_56.m_144; }
    const int &v216() const { return m_56.m_160; }
    const int &v220() const { return m_56.m_164; }
    const int &v224() const { return m_56.m_168; }
    const int &v228() const { return m_56.m_172; }
    const int &v232() const { return m_56.m_176; }
    const int &v236() const { return m_56.m_180; }
    const CHBString &v240() const { return m_56.m_184; }
    const CHBString &v244() const { return m_56.m_188; }
    const CHBString &v248() const { return m_56.m_192; }
    const CHBString &v252() const { return m_56.m_196; }
    const ServiceAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    int m_44;
    char m_48[8];
    ServiceAttributes m_56;
};

class CPServiceProxy {
public:
    void handleMessage(const ServiceMessage &message) __asm__("FUN_08721574");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CHBString m_100;
    char m_104[96];
    CHBPairList m_200;
    CStringList m_216;
    CHBPairList m_232;
    CIntList m_248;
    CHBPairList m_264;
    char m_280;
    char m_281;
    CStringList m_284;
    CIntList m_300;
    int m_316;
    int m_320;
    ServiceValueD m_324;
    CHBPairList m_340;
    int m_356;
    int m_360;
    int m_364;
    int m_368;
    int m_372;
    int m_376;
    CHBString m_380;
    CHBString m_384;
    CHBString m_388;
    CHBString m_392;
    int m_396;
};

struct ServiceEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const ServiceEventMap eventMap __asm__("d_09cf6500");

void CPServiceProxy::handleMessage(const ServiceMessage &message)
{
    unsigned id = message.m_36;
    unsigned attribute = id;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (!valid) {
            m_396 = message.m_44;
        } else {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.attributes().m_0;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (!valid) {
            m_396 = message.m_44;
        } else {
            switch (id) {
            case 0x80000000:
                m_200 = message.attributes().v4();
                m_216 = message.attributes().v20();
                break;
            case 0x80000001:
                m_232 = message.attributes().v36();
                m_216 = message.attributes().v20();
                m_248 = message.attributes().v52();
                break;
            case 0x80000002:
                m_264 = message.attributes().v68();
                m_280 = message.attributes().v84();
                m_281 = message.attributes().v85();
                break;
            case 0x8000000a:
                m_284 = message.attributes().v88();
                m_300 = message.attributes().v104();
                break;
            case 0x80000003:
                m_316 = message.attributes().v120();
                break;
            case 0x80000004:
                m_320 = message.attributes().v124();
                break;
            case 0x80000005:
                m_324 = message.attributes().v128();
                break;
            case 0x80000006:
                m_324 = message.attributes().v128();
                break;
            case 0x80000007:
                m_216 = message.attributes().v20();
                break;
            case 0x80000008:
                m_340 = message.attributes().v144();
                break;
            case 0x80000009:
                m_356 = message.attributes().v160();
                m_360 = message.attributes().v164();
                m_364 = message.attributes().v168();
                m_368 = message.attributes().v172();
                m_372 = message.attributes().v176();
                m_376 = message.attributes().v180();
                m_380 = message.attributes().v184();
                m_384 = message.attributes().v188();
                break;
            case 0x8000000b:
                m_388 = message.attributes().v192();
                m_392 = message.attributes().v196();
                break;
            }
        }
        break;
    case 0x204:
        m_396 = message.m_44;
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
