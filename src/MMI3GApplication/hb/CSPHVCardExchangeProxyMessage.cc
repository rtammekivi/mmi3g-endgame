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

class VCardExchangeValueA {
public:
    VCardExchangeValueA &operator=(const VCardExchangeValueA &other) __asm__("FUN_09124e08");

private:
    int m_0[12];
};

struct VCardExchangeReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern VCardExchangeReplyMap replyMap __asm__("d_09d813dc");

struct VCardExchangeData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const int &v24() const { return m_24; }
    const int &v28() const { return m_28; }
    const int &v32() const { return m_32; }
    const VCardExchangeValueA &v36() const { return m_36; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const CHBString &v92() const { return m_92; }
    const CHBString &v96() const { return m_96; }
    const int &v100() const { return m_100; }
    const int &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    VCardExchangeValueA m_36;
    int m_84;
    int m_88;
    CHBString m_92;
    CHBString m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};

class VCardExchangeMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const VCardExchangeData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    VCardExchangeData m_data;
};

class CSPHVCardExchangeProxy {
public:
    void handleMessage(const VCardExchangeMessage &message) __asm__("FUN_091c4e18");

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
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    char m_132[72];
    int m_204;
    VCardExchangeValueA m_208;
    int m_256;
    int m_260;
    CHBString m_264;
    CHBString m_268;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
};

void CSPHVCardExchangeProxy::handleMessage(const VCardExchangeMessage &message)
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
            case 0xc0000004:
                m_116 = message.data().v16();
                break;
            case 0xc0000005:
                m_120 = message.data().v20();
                break;
            case 0xc0000006:
                m_124 = message.data().v24();
                break;
            case 0xc0000007:
                m_128 = message.data().v28();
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
                m_204 = message.data().v32();
                m_208 = message.data().v36();
                break;
            case 0x80000002:
                m_256 = message.data().v84();
                break;
            case 0x80000000:
                m_204 = message.data().v32();
                m_208 = message.data().v36();
                m_260 = message.data().v88();
                m_264 = message.data().v92();
                m_268 = message.data().v96();
                m_272 = message.data().v100();
                break;
            case 0x80000003:
                m_204 = message.data().v32();
                m_276 = message.data().v104();
                m_280 = message.data().v108();
                m_284 = message.data().v112();
                break;
            case 0x80000004:
                m_204 = message.data().v32();
                m_276 = message.data().v104();
                m_280 = message.data().v108();
                m_284 = message.data().v112();
                break;
            case 0x80000005:
                m_204 = message.data().v32();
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
