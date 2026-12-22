/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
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

class MediaRecorderValueA {
public:
    MediaRecorderValueA &operator=(const MediaRecorderValueA &other) __asm__("FUN_08928358");

private:
    int m_0[9];
};

class MediaRecorderValueB {
public:
    MediaRecorderValueB &operator=(const MediaRecorderValueB &other) __asm__("FUN_08928458");

private:
    int m_0[11];
};

class MediaRecorderValueC {
public:
    MediaRecorderValueC &operator=(const MediaRecorderValueC &other) __asm__("FUN_0918ec96");

private:
    int m_0[3];
};

class MediaRecorderValueD {
public:
    MediaRecorderValueD &operator=(const MediaRecorderValueD &other) __asm__("FUN_08780c34");

private:
    int m_0[10];
};

class MediaRecorderValueE {
public:
    MediaRecorderValueE &operator=(const MediaRecorderValueE &other) __asm__("FUN_0918ed14");

private:
    int m_0[6];
};

class MediaRecorderValueF {
public:
    MediaRecorderValueF &operator=(const MediaRecorderValueF &other) __asm__("FUN_0918edb4");

private:
    int m_0[4];
};

class MediaRecorderValueG {
public:
    MediaRecorderValueG &operator=(const MediaRecorderValueG &other) __asm__("FUN_0918ee58");

private:
    int m_0[8];
};

class MediaRecorderValueH {
public:
    MediaRecorderValueH &operator=(const MediaRecorderValueH &other) __asm__("FUN_0918eee0");

private:
    int m_0[8];
};

class MediaRecorderValueI {
public:
    MediaRecorderValueI &operator=(const MediaRecorderValueI &other) __asm__("FUN_0918ef7c");

private:
    int m_0[4];
};

struct MediaRecorderPair8 {
    int m_0[2];
};

struct MediaRecorderReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern MediaRecorderReplyMap replyMap __asm__("d_09d80da0");

struct MediaRecorderData {
    const MediaRecorderValueA &v0() const { return m_0; }
    const MediaRecorderValueB &v36() const { return m_36; }
    const int &v80() const { return m_80; }
    const MediaRecorderValueC &v84() const { return m_84; }
    const MediaRecorderValueD &v96() const { return m_96; }
    const int &v136() const { return m_136; }
    const int &v140() const { return m_140; }
    const int &v144() const { return m_144; }
    const int &v148() const { return m_148; }
    const MediaRecorderValueE &v152() const { return m_152; }
    const CHBString &v176() const { return m_176; }
    const CHBString &v180() const { return m_180; }
    const MediaRecorderValueF &v184() const { return m_184; }
    const MediaRecorderValueG &v200() const { return m_200; }
    const MediaRecorderValueH &v232() const { return m_232; }
    const MediaRecorderValueI &v264() const { return m_264; }
    const int &v280() const { return m_280; }
    const int &v284() const { return m_284; }
    const MediaRecorderValueD &v288() const { return m_288; }
    const int &v328() const { return m_328; }
    const int &v332() const { return m_332; }
    const MediaRecorderPair8 &v336() const { return m_336; }
    const int &v344() const { return m_344; }

    MediaRecorderValueA m_0;
    MediaRecorderValueB m_36;
    int m_80;
    MediaRecorderValueC m_84;
    MediaRecorderValueD m_96;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    MediaRecorderValueE m_152;
    CHBString m_176;
    CHBString m_180;
    MediaRecorderValueF m_184;
    MediaRecorderValueG m_200;
    MediaRecorderValueH m_232;
    MediaRecorderValueI m_264;
    int m_280;
    int m_284;
    MediaRecorderValueD m_288;
    int m_328;
    int m_332;
    MediaRecorderPair8 m_336;
    int m_344;
};

class MediaRecorderMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const MediaRecorderData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    MediaRecorderData m_data;
};

class CSPHMediaRecorderProxy {
public:
    void handleMessage(const MediaRecorderMessage &message) __asm__("FUN_09191860");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    MediaRecorderValueA m_100;
    MediaRecorderValueB m_136;
    int m_180;
    MediaRecorderValueC m_184;
    MediaRecorderValueD m_196;
    int m_236;
    int m_240;
    int m_244;
    int m_248;
    MediaRecorderValueE m_252;
    CHBString m_276;
    CHBString m_280;
    MediaRecorderValueF m_284;
    MediaRecorderValueG m_300;
    MediaRecorderValueH m_332;
    MediaRecorderValueI m_364;
    int m_380;
    int m_384;
    char m_388[92];
    MediaRecorderValueD m_480;
    int m_520;
    int m_524;
    MediaRecorderPair8 m_528;
    int m_536;
};

void CSPHMediaRecorderProxy::handleMessage(const MediaRecorderMessage &message)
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
            case 0xc0000003:
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_136 = message.data().v36();
                break;
            case 0xc0000005:
                m_180 = message.data().v80();
                break;
            case 0xc0000000:
                m_184 = message.data().v84();
                break;
            case 0xc0000004:
                m_196 = message.data().v96();
                break;
            case 0xc0000002:
                m_236 = message.data().v136();
                break;
            case 0xc0000006:
                m_240 = message.data().v140();
                break;
            case 0xc0000007:
                m_244 = message.data().v144();
                break;
            case 0xc0000008:
                m_248 = message.data().v148();
                break;
            case 0xc0000009:
                m_252 = message.data().v152();
                break;
            case 0xc000000a:
                m_276 = message.data().v176();
                break;
            case 0xc000000b:
                m_280 = message.data().v180();
                break;
            case 0xc000000c:
                m_284 = message.data().v184();
                break;
            case 0xc000000d:
                m_300 = message.data().v200();
                break;
            case 0xc000000e:
                m_332 = message.data().v232();
                break;
            case 0xc000000f:
                m_364 = message.data().v264();
                break;
            case 0xc0000010:
                m_380 = message.data().v280();
                break;
            case 0xc0000011:
                m_384 = message.data().v284();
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
                m_480 = message.data().v288();
                m_520 = message.data().v328();
                break;
            case 0x80000001:
                m_524 = message.data().v332();
                m_528 = message.data().v336();
                m_536 = message.data().v344();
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
