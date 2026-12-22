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

struct BtPresCtrlReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern BtPresCtrlReplyMap replyMap __asm__("d_09d80418");

class BtPresCtrlMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56; }
    const CHBString &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const signed char &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const CHBString &v76() const { return m_76; }
    const CHBString &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const int &v100() const { return m_100; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    CHBString m_60;
    int m_64;
    signed char m_68;
    int m_72;
    CHBString m_76;
    CHBString m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
};

class CSPHBtPresCtrlProxy {
public:
    void handleMessage(const BtPresCtrlMessage &message) __asm__("FUN_09139d88");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    CHBString m_104;
    int m_108;
    char m_112[48];
    signed char m_160;
    int m_164;
    CHBString m_168;
    CHBString m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
};

void CSPHBtPresCtrlProxy::handleMessage(const BtPresCtrlMessage &message)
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
            case 0xc0000000:
                m_100 = message.v56();
                break;
            case 0xc0000001:
                m_104 = message.v60();
                break;
            case 0xc0000002:
                m_108 = message.v64();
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
                m_160 = message.v68();
                break;
            case 0x80000001:
                m_160 = message.v68();
                break;
            case 0x80000002:
                m_160 = message.v68();
                break;
            case 0x80000003:
                m_164 = message.v72();
                break;
            case 0x80000004:
                m_168 = message.v76();
                m_172 = message.v80();
                m_176 = message.v84();
                break;
            case 0x80000005:
                m_180 = message.v88();
                break;
            case 0x80000006:
                m_184 = message.v92();
                m_188 = message.v96();
                break;
            case 0x80000007:
                m_192 = message.v100();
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
