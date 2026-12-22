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

class BthsHmiCtrlValueA {
public:
    BthsHmiCtrlValueA &operator=(const BthsHmiCtrlValueA &other) __asm__("FUN_0913f9b8");

private:
    int m_0[7];
};

struct BthsHmiCtrlReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern BthsHmiCtrlReplyMap replyMap __asm__("d_09d80508");

class BthsHmiCtrlMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56; }
    const BthsHmiCtrlValueA &v60() const { return m_60; }
    const int &v88() const { return m_88; }
    const CHBString &v92() const { return m_92; }
    const int &v96() const { return m_96; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    BthsHmiCtrlValueA m_60;
    int m_88;
    CHBString m_92;
    int m_96;
};

class CSPHBthsHmiCtrlProxy {
public:
    void handleMessage(const BthsHmiCtrlMessage &message) __asm__("FUN_09140a30");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    BthsHmiCtrlValueA m_104;
    int m_132;
    CHBString m_136;
    char m_140[20];
    int m_160;
};

void CSPHBthsHmiCtrlProxy::handleMessage(const BthsHmiCtrlMessage &message)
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
                m_132 = message.v88();
                break;
            case 0xc0000003:
                m_136 = message.v92();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000) {
                m_160 = message.v96();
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
