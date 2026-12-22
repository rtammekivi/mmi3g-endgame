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

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class ContactValueB {
public:
    ContactValueB &operator=(const ContactValueB &other) __asm__("FUN_08732f30");

private:
    int m_0[11];
};

class ContactValueC {
public:
    ContactValueC &operator=(const ContactValueC &other) __asm__("FUN_0873307c");

private:
    int m_0[5];
};

class ContactValueD {
public:
    ContactValueD &operator=(const ContactValueD &other) __asm__("FUN_087331cc");

private:
    int m_0[6];
};

class ContactValueE {
public:
    ContactValueE &operator=(const ContactValueE &other) __asm__("FUN_08733318");

private:
    int m_0[5];
};

class ContactValueF {
public:
    ContactValueF &operator=(const ContactValueF &other) __asm__("FUN_08733468");

private:
    int m_0[7];
};

class ContactValueG {
public:
    ContactValueG &operator=(const ContactValueG &other) __asm__("FUN_087335b0");

private:
    int m_0[6];
};

class ContactValueH {
public:
    ContactValueH &operator=(const ContactValueH &other) __asm__("FUN_087366bc");

private:
    int m_0[4];
};

class ContactValueI {
public:
    ContactValueI &operator=(const ContactValueI &other) __asm__("FUN_0873678e");

private:
    int m_0[2];
};

class ContactValueJ {
public:
    ContactValueJ &operator=(const ContactValueJ &other) __asm__("FUN_0873680a");

private:
    int m_0[2];
};

class ContactValueK {
public:
    ContactValueK &operator=(const ContactValueK &other) __asm__("FUN_0873688c");

private:
    int m_0[3];
};

class ContactValueL {
public:
    ContactValueL &operator=(const ContactValueL &other) __asm__("FUN_08736984");

private:
    int m_0[10];
};

class ContactValueM {
public:
    ContactValueM &operator=(const ContactValueM &other) __asm__("FUN_08736b08");

private:
    int m_0[3];
};

class ContactValueN {
public:
    ContactValueN &operator=(const ContactValueN &other) __asm__("FUN_08736b74");

private:
    int m_0[4];
};

class ContactValueO {
public:
    ContactValueO &operator=(const ContactValueO &other) __asm__("FUN_087371fc");

private:
    int m_0[22];
};

struct ContactAttributes {
    const ContactValueH &v0() const { return m_0; }
    const int &v16() const { return m_16; }
    const ContactValueI &v20() const { return m_20; }
    const ContactValueJ &v28() const { return m_28; }
    const int &v36() const { return m_36; }
    const ContactValueN &v40() const { return m_40; }
    const ContactValueK &v56() const { return m_56; }
    const int &v68() const { return m_68; }
    const ContactValueL &v72() const { return m_72; }
    const ContactValueB &v112() const { return m_112; }
    const ContactValueC &v156() const { return m_156; }
    const int &v176() const { return m_176; }
    const int &v180() const { return m_180; }
    const int &v184() const { return m_184; }
    const int &v188() const { return m_188; }
    const ContactValueO &v192() const { return m_192; }
    const ContactValueM &v280() const { return m_280; }
    const int &v292() const { return m_292; }
    const int &v296() const { return m_296; }
    const CHBPairList &v300() const { return m_300; }
    const int &v316() const { return m_316; }
    const int &v320() const { return m_320; }
    const ContactValueD &v324() const { return m_324; }
    const ContactValueO &v348() const { return m_348; }
    const int &v436() const { return m_436; }
    const ContactValueE &v440() const { return m_440; }
    const ContactValueF &v460() const { return m_460; }
    const ContactValueG &v488() const { return m_488; }
    const int &v512() const { return m_512; }
    const int &v516() const { return m_516; }
    const CHBPairList &v520() const { return m_520; }

    ContactValueH m_0;
    int m_16;
    ContactValueI m_20;
    ContactValueJ m_28;
    int m_36;
    ContactValueN m_40;
    ContactValueK m_56;
    int m_68;
    ContactValueL m_72;
    ContactValueB m_112;
    ContactValueC m_156;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    ContactValueO m_192;
    ContactValueM m_280;
    int m_292;
    int m_296;
    CHBPairList m_300;
    int m_316;
    int m_320;
    ContactValueD m_324;
    ContactValueO m_348;
    int m_436;
    ContactValueE m_440;
    ContactValueF m_460;
    ContactValueG m_488;
    int m_512;
    int m_516;
    CHBPairList m_520;
};

class ContactMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const ContactValueH &v56() const { return m_56.m_0; }
    const int &v72() const { return m_56.m_16; }
    const ContactValueI &v76() const { return m_56.m_20; }
    const ContactValueJ &v84() const { return m_56.m_28; }
    const int &v92() const { return m_56.m_36; }
    const ContactValueN &v96() const { return m_56.m_40; }
    const ContactValueK &v112() const { return m_56.m_56; }
    const int &v124() const { return m_56.m_68; }
    const ContactValueL &v128() const { return m_56.m_72; }
    const ContactValueB &v168() const { return m_56.m_112; }
    const ContactValueC &v212() const { return m_56.m_156; }
    const int &v232() const { return m_56.m_176; }
    const int &v236() const { return m_56.m_180; }
    const int &v240() const { return m_56.m_184; }
    const int &v244() const { return m_56.m_188; }
    const ContactValueO &v248() const { return m_56.m_192; }
    const ContactValueM &v336() const { return m_56.m_280; }
    const int &v348() const { return m_56.m_292; }
    const int &v352() const { return m_56.m_296; }
    const CHBPairList &v356() const { return m_56.m_300; }
    const int &v372() const { return m_56.m_316; }
    const int &v376() const { return m_56.m_320; }
    const ContactValueD &v380() const { return m_56.m_324; }
    const ContactValueO &v404() const { return m_56.m_348; }
    const int &v492() const { return m_56.m_436; }
    const ContactValueE &v496() const { return m_56.m_440; }
    const ContactValueF &v516() const { return m_56.m_460; }
    const ContactValueG &v544() const { return m_56.m_488; }
    const int &v568() const { return m_56.m_512; }
    const int &v572() const { return m_56.m_516; }
    const CHBPairList &v576() const { return m_56.m_520; }
    const ContactAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    ContactAttributes m_56;
};

class CPContactProxy {
public:
    void handleMessage(const ContactMessage &message) __asm__("FUN_087335f0");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    ContactValueH m_100;
    int m_116;
    ContactValueI m_120;
    ContactValueJ m_128;
    int m_136;
    ContactValueN m_140;
    ContactValueK m_156;
    int m_168;
    ContactValueL m_172;
    ContactValueB m_212;
    ContactValueC m_256;
    int m_276;
    int m_280;
    int m_284;
    int m_288;
    ContactValueO m_292;
    ContactValueM m_380;
    int m_392;
    int m_396;
    CHBPairList m_400;
    int m_416;
    char m_420[124];
    int m_544;
    ContactValueD m_548;
    ContactValueO m_572;
    int m_660;
    ContactValueE m_664;
    ContactValueF m_684;
    ContactValueG m_712;
    int m_736;
    int m_740;
    CHBPairList m_744;
};

struct ContactEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const ContactEventMap eventMap __asm__("d_09cf6664");

void CPContactProxy::handleMessage(const ContactMessage &message)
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
            case 0xc0000000:
                m_100 = message.attributes().m_0;
                break;
            case 0xc0000009:
                m_116 = message.v72();
                break;
            case 0xc000000f:
                m_120 = message.attributes().m_20;
                break;
            case 0xc0000001:
                m_128 = message.attributes().m_28;
                break;
            case 0xc000000a:
                m_136 = message.v92();
                break;
            case 0xc0000002:
                m_140 = message.attributes().m_40;
                break;
            case 0xc0000004:
                m_156 = message.attributes().m_56;
                break;
            case 0xc000000b:
                m_168 = message.v124();
                break;
            case 0xc000000c:
                m_172 = message.attributes().m_72;
                break;
            case 0xc0000007:
                m_212 = message.attributes().m_112;
                break;
            case 0xc0000008:
                m_256 = message.attributes().m_156;
                break;
            case 0xc0000003:
                m_276 = message.v232();
                break;
            case 0xc0000005:
                m_280 = message.v236();
                break;
            case 0xc0000006:
                m_284 = message.v240();
                break;
            case 0xc000000e:
                m_288 = message.v244();
                break;
            case 0xc000000d:
                m_292 = message.attributes().m_192;
                break;
            case 0xc0000010:
                m_380 = message.attributes().m_280;
                break;
            case 0xc0000011:
                m_392 = message.v348();
                break;
            case 0xc0000012:
                m_396 = message.v352();
                break;
            case 0xc0000013:
                m_400 = message.attributes().m_300;
                break;
            case 0xc0000014:
                m_416 = message.v372();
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
                m_544 = message.attributes().v320();
                break;
            case 0x80000013:
                m_544 = message.attributes().v320();
                break;
            case 0x80000007:
                m_548 = message.attributes().v324();
                m_544 = message.attributes().v320();
                break;
            case 0x80000008:
                m_544 = message.attributes().v320();
                break;
            case 0x80000000:
                m_544 = message.attributes().v320();
                m_572 = message.attributes().v348();
                break;
            case 0x80000005:
                m_544 = message.attributes().v320();
                break;
            case 0x80000004:
                m_544 = message.attributes().v320();
                break;
            case 0x80000003:
                m_544 = message.attributes().v320();
                break;
            case 0x80000002:
                m_544 = message.attributes().v320();
                break;
            case 0x80000001:
                m_544 = message.attributes().v320();
                break;
            case 0x80000009:
                m_544 = message.attributes().v320();
                break;
            case 0x8000000c:
                m_660 = message.attributes().v436();
                m_544 = message.attributes().v320();
                break;
            case 0x8000000a:
                m_544 = message.attributes().v320();
                break;
            case 0x8000000d:
                m_664 = message.attributes().v440();
                m_544 = message.attributes().v320();
                break;
            case 0x8000000e:
                m_684 = message.attributes().v460();
                m_544 = message.attributes().v320();
                break;
            case 0x8000000f:
                m_712 = message.attributes().v488();
                m_544 = message.attributes().v320();
                break;
            case 0x80000010:
                m_736 = message.attributes().v512();
                m_740 = message.attributes().v516();
                m_544 = message.attributes().v320();
                break;
            case 0x8000000b:
                m_544 = message.attributes().v320();
                break;
            case 0x80000011:
                m_744 = message.attributes().v520();
                m_544 = message.attributes().v320();
                break;
            case 0x80000012:
                m_544 = message.attributes().v320();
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
