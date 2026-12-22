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

class CHBReportData {
public:
    CHBReportData &operator=(const CHBReportData &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class MapViewerValueA {
public:
    MapViewerValueA &operator=(const MapViewerValueA &other) __asm__("FUN_09062fd8");

private:
    int m_0[7];
};

class MapViewerValueB {
public:
    MapViewerValueB &operator=(const MapViewerValueB &other) __asm__("FUN_081153c4");

private:
    int m_0[4];
};

class MapViewerValueC {
public:
    MapViewerValueC &operator=(const MapViewerValueC &other) __asm__("FUN_081152c8");

private:
    int m_0[4];
};

class MapViewerValueD {
public:
    MapViewerValueD &operator=(const MapViewerValueD &other) __asm__("FUN_09061834");

private:
    int m_0[2];
};

class MapViewerValueE {
public:
    MapViewerValueE &operator=(const MapViewerValueE &other) __asm__("FUN_090617c8");

private:
    int m_0[2];
};

class MapViewerValueF {
public:
    MapViewerValueF &operator=(const MapViewerValueF &other) __asm__("FUN_090583bc");

private:
    int m_0[5];
};

class MapViewerValueG {
public:
    MapViewerValueG &operator=(const MapViewerValueG &other) __asm__("FUN_09061b94");

private:
    int m_0[2];
};

class MapViewerValueH {
public:
    MapViewerValueH &operator=(const MapViewerValueH &other) __asm__("FUN_09061ae4");

private:
    int m_0[34];
};

class MapViewerValueI {
public:
    MapViewerValueI &operator=(const MapViewerValueI &other) __asm__("FUN_09063490");

private:
    int m_0[9];
};

class MapViewerValueJ {
public:
    MapViewerValueJ &operator=(const MapViewerValueJ &other) __asm__("FUN_09061c0c");

private:
    int m_0[4];
};

class CFieldA {
public:
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

class MapViewerValueK {
public:
    MapViewerValueK &operator=(const MapViewerValueK &other) __asm__("FUN_09063320");

private:
    int m_0;
};

struct MapViewerReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern MapViewerReplyMap replyMap __asm__("d_09d7e068");

struct MapViewerData {
    const int &v0() const { return m_0; }
    const signed char &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const CHBReportData &v16() const { return m_16; }
    const MapViewerValueA &v32() const { return m_32; }
    const MapViewerValueB &v60() const { return m_60; }
    const MapViewerValueB &v76() const { return m_76; }
    const float &v92() const { return m_92; }
    const MapViewerValueC &v96() const { return m_96; }
    const int &v112() const { return m_112; }
    const short &v116() const { return m_116; }
    const MapViewerValueD &v120() const { return m_120; }
    const int &v128() const { return m_128; }
    const MapViewerValueE &v132() const { return m_132; }
    const int &v140() const { return m_140; }
    const MapViewerValueF &v144() const { return m_144; }
    const int &v164() const { return m_164; }
    const int &v168() const { return m_168; }
    const int &v172() const { return m_172; }
    const float &v176() const { return m_176; }
    const CHBReportData &v180() const { return m_180; }
    const int &v196() const { return m_196; }
    const int &v200() const { return m_200; }
    const MapViewerValueG &v204() const { return m_204; }
    const int &v212() const { return m_212; }
    const MapViewerValueH &v216() const { return m_216; }
    const int &v352() const { return m_352; }
    const MapViewerValueI &v356() const { return m_356; }
    const MapViewerValueJ &v392() const { return m_392; }
    const int &v408() const { return m_408; }
    const int &v412() const { return m_412; }
    const CFieldA &v416() const { return m_416; }
    const float &v432() const { return m_432; }
    const MapViewerValueK &v436() const { return m_436; }

    int m_0;
    signed char m_4;
    int m_8;
    int m_12;
    CHBReportData m_16;
    MapViewerValueA m_32;
    MapViewerValueB m_60;
    MapViewerValueB m_76;
    float m_92;
    MapViewerValueC m_96;
    int m_112;
    short m_116;
    MapViewerValueD m_120;
    int m_128;
    MapViewerValueE m_132;
    int m_140;
    MapViewerValueF m_144;
    int m_164;
    int m_168;
    int m_172;
    float m_176;
    CHBReportData m_180;
    int m_196;
    int m_200;
    MapViewerValueG m_204;
    int m_212;
    MapViewerValueH m_216;
    int m_352;
    MapViewerValueI m_356;
    MapViewerValueJ m_392;
    int m_408;
    int m_412;
    CFieldA m_416;
    float m_432;
    MapViewerValueK m_436;
};

class MapViewerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const MapViewerData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    MapViewerData m_data;
};

class CSPHMapViewerProxy {
public:
    void handleMessage(const MapViewerMessage &message) __asm__("FUN_09066240");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    signed char m_104;
    int m_108;
    int m_112;
    CHBReportData m_116;
    MapViewerValueA m_132;
    MapViewerValueB m_160;
    MapViewerValueB m_176;
    float m_192;
    MapViewerValueC m_196;
    int m_212;
    short m_216;
    MapViewerValueD m_220;
    int m_228;
    MapViewerValueE m_232;
    int m_240;
    MapViewerValueF m_244;
    int m_264;
    int m_268;
    int m_272;
    float m_276;
    CHBReportData m_280;
    int m_296;
    int m_300;
    MapViewerValueG m_304;
    int m_312;
    MapViewerValueH m_316;
    int m_452;
    MapViewerValueI m_456;
    MapViewerValueJ m_492;
    char m_508[140];
    int m_648;
    int m_652;
    CFieldA m_656;
    float m_672;
    MapViewerValueK m_676;
};

void CSPHMapViewerProxy::handleMessage(const MapViewerMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned request = id;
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
            case 0xc0000002:
                m_100 = message.data().v0();
                break;
            case 0xc0000006:
                m_104 = message.data().v4();
                break;
            case 0xc0000012:
                m_108 = message.data().v8();
                break;
            case 0xc0000014:
                m_112 = message.data().v12();
                break;
            case 0xc0000017:
                m_116 = message.data().v16();
                break;
            case 0xc0000008:
                m_132 = message.data().v32();
                break;
            case 0xc0000007:
                m_160 = message.data().v60();
                break;
            case 0xc0000005:
                m_176 = message.data().v76();
                break;
            case 0xc0000000:
                m_192 = message.data().v92();
                break;
            case 0xc0000009:
                m_196 = message.data().v96();
                break;
            case 0xc000000a:
                m_212 = message.data().v112();
                break;
            case 0xc0000001:
                m_216 = message.data().v116();
                break;
            case 0xc0000004:
                m_220 = message.data().v120();
                break;
            case 0xc0000003:
                m_228 = message.data().v128();
                break;
            case 0xc000000b:
                m_232 = message.data().v132();
                break;
            case 0xc000000c:
                m_240 = message.data().v140();
                break;
            case 0xc000000d:
                m_244 = message.data().v144();
                break;
            case 0xc000000e:
                m_264 = message.data().v164();
                break;
            case 0xc000000f:
                m_268 = message.data().v168();
                break;
            case 0xc0000016:
                m_272 = message.data().v172();
                break;
            case 0xc0000015:
                m_276 = message.data().v176();
                break;
            case 0xc0000010:
                m_280 = message.data().v180();
                break;
            case 0xc0000011:
                m_296 = message.data().v196();
                break;
            case 0xc0000013:
                m_300 = message.data().v200();
                break;
            case 0xc0000018:
                m_304 = message.data().v204();
                break;
            case 0xc0000019:
                m_312 = message.data().v212();
                break;
            case 0xc000001a:
                m_316 = message.data().v216();
                break;
            case 0xc000001b:
                m_452 = message.data().v352();
                break;
            case 0xc000001c:
                m_456 = message.data().v356();
                break;
            case 0xc000001d:
                m_492 = message.data().v392();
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
            case 0x80000001:
                m_648 = message.data().v408();
                break;
            case 0x80000000:
                m_652 = message.data().v412();
                break;
            case 0x80000002:
                m_656 = message.data().v416();
                break;
            case 0x80000003:
                m_672 = message.data().v432();
                break;
            case 0x80000004:
                m_676 = message.data().v436();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_40);
}
