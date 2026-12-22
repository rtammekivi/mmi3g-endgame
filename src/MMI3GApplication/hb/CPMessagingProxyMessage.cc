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

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class MessagingValueE {
public:
    MessagingValueE &operator=(const MessagingValueE &other) __asm__("FUN_08728218");

private:
    int m_0[9];
};

class MessagingValueF {
public:
    MessagingValueF &operator=(const MessagingValueF &other) __asm__("FUN_0872ac54");

private:
    int m_0[5];
};

struct MessagingAttributes {
    const MessagingValueF &v0() const { return m_0; }
    const CStringList &v20() const { return m_20; }
    const CStringList &v36() const { return m_36; }
    const int &v52() const { return m_52; }
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const MessagingValueE &v76() const { return m_76; }
    const CHBString &v112() const { return m_112; }
    const MessagingValueE &v116() const { return m_116; }
    const char &v152() const { return m_152; }
    const CStringList &v156() const { return m_156; }
    const CHBString &v172() const { return m_172; }
    const int &v176() const { return m_176; }
    const CHBString &v180() const { return m_180; }
    const CHBPairList &v184() const { return m_184; }
    const int &v200() const { return m_200; }
    const int &v204() const { return m_204; }
    const char &v208() const { return m_208; }
    const CHBPairList &v212() const { return m_212; }
    const CHBPairList &v228() const { return m_228; }
    const int &v244() const { return m_244; }
    const int &v248() const { return m_248; }
    const CHBString &v252() const { return m_252; }
    const int &v256() const { return m_256; }
    const int &v260() const { return m_260; }
    const CHBString &v264() const { return m_264; }
    const CIntList &v268() const { return m_268; }
    const int &v284() const { return m_284; }
    const int &v288() const { return m_288; }
    const int &v292() const { return m_292; }
    const int &v296() const { return m_296; }
    const int &v300() const { return m_300; }
    const CHBString &v304() const { return m_304; }
    const int &v308() const { return m_308; }
    const int &v312() const { return m_312; }
    const long long &v316() const { return m_316; }
    const long long &v324() const { return m_324; }
    const long long &v332() const { return m_332; }

    MessagingValueF m_0;
    CStringList m_20;
    CStringList m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    MessagingValueE m_76;
    CHBString m_112;
    MessagingValueE m_116;
    char m_152;
    CStringList m_156;
    CHBString m_172;
    int m_176;
    CHBString m_180;
    CHBPairList m_184;
    int m_200;
    int m_204;
    char m_208;
    CHBPairList m_212;
    CHBPairList m_228;
    int m_244;
    int m_248;
    CHBString m_252;
    int m_256;
    int m_260;
    CHBString m_264;
    CIntList m_268;
    int m_284;
    int m_288;
    int m_292;
    int m_296;
    int m_300;
    CHBString m_304;
    int m_308;
    int m_312;
    long long m_316;
    long long m_324;
    long long m_332;
};

class MessagingMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const MessagingValueF &v56() const { return m_56.m_0; }
    const CStringList &v76() const { return m_56.m_20; }
    const CStringList &v92() const { return m_56.m_36; }
    const int &v108() const { return m_56.m_52; }
    const int &v112() const { return m_56.m_56; }
    const int &v116() const { return m_56.m_60; }
    const int &v120() const { return m_56.m_64; }
    const int &v124() const { return m_56.m_68; }
    const int &v128() const { return m_56.m_72; }
    const MessagingValueE &v132() const { return m_56.m_76; }
    const CHBString &v168() const { return m_56.m_112; }
    const MessagingValueE &v172() const { return m_56.m_116; }
    const char &v208() const { return m_56.m_152; }
    const CStringList &v212() const { return m_56.m_156; }
    const CHBString &v228() const { return m_56.m_172; }
    const int &v232() const { return m_56.m_176; }
    const CHBString &v236() const { return m_56.m_180; }
    const CHBPairList &v240() const { return m_56.m_184; }
    const int &v256() const { return m_56.m_200; }
    const int &v260() const { return m_56.m_204; }
    const char &v264() const { return m_56.m_208; }
    const CHBPairList &v268() const { return m_56.m_212; }
    const CHBPairList &v284() const { return m_56.m_228; }
    const int &v300() const { return m_56.m_244; }
    const int &v304() const { return m_56.m_248; }
    const CHBString &v308() const { return m_56.m_252; }
    const int &v312() const { return m_56.m_256; }
    const int &v316() const { return m_56.m_260; }
    const CHBString &v320() const { return m_56.m_264; }
    const CIntList &v324() const { return m_56.m_268; }
    const int &v340() const { return m_56.m_284; }
    const int &v344() const { return m_56.m_288; }
    const int &v348() const { return m_56.m_292; }
    const int &v352() const { return m_56.m_296; }
    const int &v356() const { return m_56.m_300; }
    const CHBString &v360() const { return m_56.m_304; }
    const int &v364() const { return m_56.m_308; }
    const int &v368() const { return m_56.m_312; }
    const long long &v372() const { return m_56.m_316; }
    const long long &v380() const { return m_56.m_324; }
    const long long &v388() const { return m_56.m_332; }
    const MessagingAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    MessagingAttributes m_56;
};

class CPMessagingProxy {
public:
    void handleMessage(const MessagingMessage &message) __asm__("FUN_0872c8ec");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    MessagingValueF m_100;
    CStringList m_120;
    CStringList m_136;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    MessagingValueE m_176;
    CHBString m_212;
    MessagingValueE m_216;
    char m_252;
    char m_253[167];
    CStringList m_420;
    CHBString m_436;
    int m_440;
    CHBString m_444;
    CHBPairList m_448;
    int m_464;
    int m_468;
    char m_472;
    CHBPairList m_476;
    CHBPairList m_492;
    int m_508;
    int m_512;
    CHBString m_516;
    int m_520;
    int m_524;
    CHBString m_528;
    CIntList m_532;
    int m_548;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
    CHBString m_568;
    int m_572;
    int m_576;
    long long m_580;
    long long m_588;
    long long m_596;
};

struct MessagingEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const MessagingEventMap eventMap __asm__("d_09cf65f0");

void CPMessagingProxy::handleMessage(const MessagingMessage &message)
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
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.attributes().m_0;
                break;
            case 0xc0000001:
                m_120 = message.attributes().m_20;
                break;
            case 0xc0000002:
                m_136 = message.attributes().m_36;
                break;
            case 0xc0000005:
                m_152 = message.v108();
                break;
            case 0xc0000003:
                m_156 = message.v112();
                break;
            case 0xc0000004:
                m_160 = message.v116();
                break;
            case 0xc0000006:
                m_164 = message.v120();
                break;
            case 0xc0000007:
                m_168 = message.v124();
                break;
            case 0xc0000008:
                m_172 = message.v128();
                break;
            case 0xc000000b:
                m_176 = message.attributes().m_76;
                break;
            case 0xc0000009:
                m_212 = message.attributes().m_112;
                break;
            case 0xc000000a:
                m_216 = message.attributes().m_116;
                break;
            case 0xc000000c:
                m_252 = message.v208();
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
                m_420 = message.attributes().v156();
                break;
            case 0x80000009:
                m_436 = message.attributes().v172();
                break;
            case 0x80000001:
                m_440 = message.attributes().v176();
                m_444 = message.attributes().v180();
                m_448 = message.attributes().v184();
                break;
            case 0x80000002:
                m_464 = message.attributes().v200();
                m_444 = message.attributes().v180();
                break;
            case 0x80000006:
                m_468 = message.attributes().v204();
                break;
            case 0x80000003:
                m_472 = message.attributes().v208();
                break;
            case 0x80000004:
                m_476 = message.attributes().v212();
                m_492 = message.attributes().v228();
                break;
            case 0x80000007:
                m_508 = message.attributes().v244();
                break;
            case 0x80000005:
                m_512 = message.attributes().v248();
                break;
            case 0x8000000a:
                m_516 = message.attributes().v252();
                m_520 = message.attributes().v256();
                break;
            case 0x8000000b:
                m_524 = message.attributes().v260();
                m_528 = message.attributes().v264();
                break;
            case 0x8000000c:
                m_532 = message.attributes().v268();
                m_548 = message.attributes().v284();
                break;
            case 0x8000000e:
                m_552 = message.attributes().v288();
                m_556 = message.attributes().v292();
                break;
            case 0x8000000d:
                m_516 = message.attributes().v252();
                m_520 = message.attributes().v256();
                break;
            case 0x80000008:
                m_560 = message.attributes().v296();
                m_564 = message.attributes().v300();
                m_568 = message.attributes().v304();
                m_572 = message.attributes().v308();
                break;
            case 0x80000011:
                m_420 = message.attributes().v156();
                break;
            case 0x80000012:
                m_576 = message.attributes().v312();
                m_580 = message.attributes().v316();
                m_588 = message.attributes().v324();
                m_596 = message.attributes().v332();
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
