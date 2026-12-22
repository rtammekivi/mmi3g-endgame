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

class CHBBuffer {
public:
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

struct DiagnoseSpeechReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern DiagnoseSpeechReplyMap replyMap __asm__("d_09d7e4d0");

struct DiagnoseSpeechData {
    const CHBString &v0() const { return m_0; }
    const CHBString &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const CHBBuffer &v12() const { return m_12; }
    const CHBString &v28() const { return m_28; }
    const CHBString &v32() const { return m_32; }
    const CHBString &v36() const { return m_36; }
    const CHBBuffer &v40() const { return m_40; }
    const CHBString &v56() const { return m_56; }
    const CHBBuffer &v60() const { return m_60; }
    const short &v76() const { return m_76; }
    const short &v78() const { return m_78; }
    const short &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const CHBString &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const signed char &v96() const { return m_96; }

    CHBString m_0;
    CHBString m_4;
    int m_8;
    CHBBuffer m_12;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBBuffer m_40;
    CHBString m_56;
    CHBBuffer m_60;
    short m_76;
    short m_78;
    short m_80;
    int m_84;
    CHBString m_88;
    int m_92;
    signed char m_96;
};

class DiagnoseSpeechMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const DiagnoseSpeechData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    DiagnoseSpeechData m_data;
};

class CDiagnoseSpeechProxy {
public:
    void handleMessage(const DiagnoseSpeechMessage &message) __asm__("FUN_090854b4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CHBString m_100;
    CHBString m_104;
    int m_108;
    CHBBuffer m_112;
    CHBString m_128;
    CHBString m_132;
    CHBString m_136;
    CHBBuffer m_140;
    CHBString m_156;
    CHBBuffer m_160;
    short m_176;
    short m_178;
    short m_180;
    char m_182[70];
    int m_252;
    CHBString m_256;
    int m_260;
    signed char m_264;
};

void CDiagnoseSpeechProxy::handleMessage(const DiagnoseSpeechMessage &message)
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
            case 0xc0000000:
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_104 = message.data().v4();
                break;
            case 0xc0000002:
                m_108 = message.data().v8();
                break;
            case 0xc0000003:
                m_112 = message.data().v12();
                break;
            case 0xc000000c:
                m_128 = message.data().v28();
                break;
            case 0xc0000004:
                m_132 = message.data().v32();
                break;
            case 0xc0000005:
                m_136 = message.data().v36();
                break;
            case 0xc0000006:
                m_140 = message.data().v40();
                break;
            case 0xc0000007:
                m_156 = message.data().v56();
                break;
            case 0xc0000008:
                m_160 = message.data().v60();
                break;
            case 0xc0000009:
                m_176 = message.data().v76();
                break;
            case 0xc000000a:
                m_178 = message.data().v78();
                break;
            case 0xc000000b:
                m_180 = message.data().v80();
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
                message.data();
                break;
            case 0x80000001:
                m_252 = message.data().v84();
                break;
            case 0x80000002:
                m_252 = message.data().v84();
                break;
            case 0x80000003:
                m_252 = message.data().v84();
                m_256 = message.data().v88();
                m_260 = message.data().v92();
                break;
            case 0x80000004:
                m_252 = message.data().v84();
                break;
            case 0x80000005:
                m_252 = message.data().v84();
                break;
            case 0x80000006:
                m_264 = message.data().v96();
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
