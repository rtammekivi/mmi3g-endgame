/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */
#include "CHBString.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class MediaValueA {
public:
    MediaValueA &operator=(const MediaValueA &other) __asm__("FUN_091825cc");

private:
    int m_0[3];
};

class MediaValueB {
public:
    MediaValueB &operator=(const MediaValueB &other) __asm__("FUN_08780c34");

private:
    int m_0[10];
};

class MediaValueC {
public:
    MediaValueC &operator=(const MediaValueC &other) __asm__("FUN_08928458");

private:
    int m_0[11];
};

class MediaValueD {
public:
    MediaValueD &operator=(const MediaValueD &other) __asm__("FUN_08928358");

private:
    int m_0[9];
};

class MediaValueE {
public:
    MediaValueE &operator=(const MediaValueE &other) __asm__("FUN_0918253e");

private:
    int m_0[3];
};

class MediaValueF {
public:
    MediaValueF &operator=(const MediaValueF &other) __asm__("FUN_087acd44");

private:
    int m_0[7];
};

class MediaValueG {
public:
    MediaValueG &operator=(const MediaValueG &other) __asm__("FUN_09182fd8");

private:
    int m_0[8];
};

class CFieldA {
public:
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

struct MediaRecord72 {
    int m_0[18];
};

struct MediaPair8 {
    int m_0[2];
};

struct MediaReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern MediaReplyMap replyMap __asm__("d_09d80c10");

struct MediaTrackRecord {
    int m_0[2];
    CHBString m_8;
    int m_12;
    CHBString m_16;
    int m_20[2];
    int m_28[2];
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    int m_64[2];
    int m_72[2];
    int m_80[2];
    int m_88;
};

struct MediaData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const MediaValueA &v16() const { return m_16; }
    const MediaValueB &v28() const { return m_28; }
    const MediaValueB &v68() const { return m_68; }
    const MediaValueC &v108() const { return m_108; }
    const MediaValueD &v152() const { return m_152; }
    const MediaRecord72 &v188() const { return m_188; }
    const MediaValueE &v260() const { return m_260; }
    const MediaValueF &v272() const { return m_272; }
    const int &v300() const { return m_300; }
    const int &v304() const { return m_304; }
    const int &v308() const { return m_308; }
    const int &v312() const { return m_312; }
    const MediaValueG &v316() const { return m_316; }
    const int &v348() const { return m_348; }
    const CFieldA &v352() const { return m_352; }
    const int &v368() const { return m_368; }
    const CHBString &v372() const { return m_372; }
    const int &v376() const { return m_376; }
    const int &v380() const { return m_380; }
    const int &v384() const { return m_384; }
    const int &v388() const { return m_388; }
    const int &v392() const { return m_392; }
    const MediaValueB &v396() const { return m_396; }
    const int &v436() const { return m_436; }
    const int &v440() const { return m_440; }
    const MediaPair8 &v444() const { return m_444; }
    const int &v452() const { return m_452; }
    const MediaTrackRecord &v456() const { return m_456; }
    const CHBString &v548() const { return m_548; }
    const int &v552() const { return m_552; }
    const int &v556() const { return m_556; }
    const int &v560() const { return m_560; }
    const int &v564() const { return m_564; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    MediaValueA m_16;
    MediaValueB m_28;
    MediaValueB m_68;
    MediaValueC m_108;
    MediaValueD m_152;
    MediaRecord72 m_188;
    MediaValueE m_260;
    MediaValueF m_272;
    int m_300;
    int m_304;
    int m_308;
    int m_312;
    MediaValueG m_316;
    int m_348;
    CFieldA m_352;
    int m_368;
    CHBString m_372;
    int m_376;
    int m_380;
    int m_384;
    int m_388;
    int m_392;
    MediaValueB m_396;
    int m_436;
    int m_440;
    MediaPair8 m_444;
    int m_452;
    MediaTrackRecord m_456;
    CHBString m_548;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
};

class MediaMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const MediaData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    MediaData m_data;
};

class CSPHMediaProxy {
public:
    void handleMessage(const MediaMessage &message) __asm__("FUN_0918616c");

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
    MediaValueA m_116;
    MediaValueB m_128;
    MediaValueB m_168;
    MediaValueC m_208;
    MediaValueD m_252;
    MediaRecord72 m_288;
    MediaValueE m_360;
    MediaValueF m_372;
    int m_400;
    int m_404;
    int m_408;
    int m_412;
    MediaValueG m_416;
    int m_448;
    CFieldA m_452;
    int m_468;
    CHBString m_472;
    int m_476;
    int m_480;
    int m_484;
    int m_488;
    int m_492;
    char m_496[148];
    MediaValueB m_644;
    int m_684;
    int m_688;
    MediaPair8 m_692;
    int m_700;
    MediaTrackRecord m_704;
    CHBString m_796;
    int m_800;
    int m_804;
    int m_808;
    int m_812;
};

void CSPHMediaProxy::handleMessage(const MediaMessage &message)
{
    unsigned id = message.m_36;
    unsigned request = id;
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
            case 0xc0000007:
                m_100 = message.data().v0();
                break;
            case 0xc000000a:
                m_104 = message.data().v4();
                break;
            case 0xc0000004:
                m_108 = message.data().v8();
                break;
            case 0xc0000000:
                m_112 = message.data().v12();
                break;
            case 0xc0000002:
                m_116 = message.data().v16();
                break;
            case 0xc0000006:
                m_128 = message.data().v28();
                break;
            case 0xc0000009:
                m_168 = message.data().v68();
                break;
            case 0xc0000003:
                m_208 = message.data().v108();
                break;
            case 0xc0000008:
                m_252 = message.data().v152();
                break;
            case 0xc0000010:
                m_288 = message.data().v188();
                break;
            case 0xc0000001:
                m_360 = message.data().v260();
                break;
            case 0xc0000011:
                m_372 = message.data().v272();
                break;
            case 0xc0000012:
                m_400 = message.data().v300();
                break;
            case 0xc0000005:
                m_404 = message.data().v304();
                break;
            case 0xc000000b:
                m_408 = message.data().v308();
                break;
            case 0xc0000013:
                m_412 = message.data().v312();
                break;
            case 0xc000000c:
                m_416 = message.data().v316();
                break;
            case 0xc000000d:
                m_448 = message.data().v348();
                break;
            case 0xc0000014:
                m_452 = message.data().v352();
                break;
            case 0xc000000e:
                m_468 = message.data().v368();
                break;
            case 0xc000000f:
                m_472 = message.data().v372();
                break;
            case 0xc0000015:
                m_476 = message.data().v376();
                break;
            case 0xc0000016:
                m_480 = message.data().v380();
                break;
            case 0xc0000017:
                m_484 = message.data().v384();
                break;
            case 0xc0000018:
                m_488 = message.data().v388();
                break;
            case 0xc0000019:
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
            case 0x80000000:
                m_644 = message.data().v396();
                m_684 = message.data().v436();
                break;
            case 0x80000003:
                m_688 = message.data().v440();
                break;
            case 0x80000004:
                m_692 = message.data().v444();
                m_700 = message.data().v452();
                break;
            case 0x80000001:
                m_704 = message.data().v456();
                break;
            case 0x80000002:
                m_692 = message.data().v444();
                m_796 = message.data().v548();
                break;
            case 0x80000005:
                m_800 = message.data().v552();
                break;
            case 0x80000006:
                m_804 = message.data().v556();
                m_808 = message.data().v560();
                break;
            case 0x80000007:
                m_812 = message.data().v564();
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
