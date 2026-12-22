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

class SMSValueA {
public:
    SMSValueA &operator=(const SMSValueA &other) __asm__("FUN_091a5ea8");

private:
    int m_0[3];
};

class SMSValueB {
public:
    SMSValueB &operator=(const SMSValueB &other) __asm__("FUN_08964040");

private:
    int m_0[5];
};

class SMSValueC {
public:
    SMSValueC &operator=(const SMSValueC &other) __asm__("FUN_08964190");

private:
    int m_0[12];
};

class SMSValueD {
public:
    SMSValueD &operator=(const SMSValueD &other) __asm__("FUN_091a5de0");

private:
    int m_0[9];
};

class SMSValueE {
public:
    SMSValueE &operator=(const SMSValueE &other) __asm__("FUN_091a5f58");

private:
    int m_0;
};

struct SMSReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern SMSReplyMap replyMap __asm__("d_09d810f8");

struct SMSData {
    const int &v0() const { return m_0; }
    const SMSValueA &v4() const { return m_4; }
    const SMSValueB &v16() const { return m_16; }
    const SMSValueC &v36() const { return m_36; }
    const int &v84() const { return m_84; }
    const CHBString &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const SMSValueD &v100() const { return m_100; }
    const SMSValueE &v136() const { return m_136; }

    int m_0;
    SMSValueA m_4;
    SMSValueB m_16;
    SMSValueC m_36;
    int m_84;
    CHBString m_88;
    int m_92;
    int m_96;
    SMSValueD m_100;
    SMSValueE m_136;
};

class SMSMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SMSData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    SMSData m_data;
};

class CSPHSMSProxy {
public:
    void handleMessage(const SMSMessage &message) __asm__("FUN_091a88e4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    SMSValueA m_104;
    SMSValueB m_116;
    SMSValueC m_136;
    int m_184;
    CHBString m_188;
    int m_192;
    char m_196[40];
    int m_236;
    SMSValueD m_240;
    SMSValueE m_276;
};

void CSPHSMSProxy::handleMessage(const SMSMessage &message)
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
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_104 = message.data().v4();
                break;
            case 0xc0000002:
                m_116 = message.data().v16();
                break;
            case 0xc0000003:
                m_136 = message.data().v36();
                break;
            case 0xc0000004:
                m_184 = message.data().v84();
                break;
            case 0xc0000005:
                m_188 = message.data().v88();
                break;
            case 0xc0000006:
                m_192 = message.data().v92();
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
                m_236 = message.data().v96();
                m_240 = message.data().v100();
                break;
            case 0x80000001:
                m_236 = message.data().v96();
                break;
            case 0x80000002:
                m_236 = message.data().v96();
                break;
            case 0x80000003:
                m_236 = message.data().v96();
                break;
            case 0x80000004:
                m_236 = message.data().v96();
                break;
            case 0x80000005:
                m_236 = message.data().v96();
                break;
            case 0x80000006:
                m_236 = message.data().v96();
                break;
            case 0x80000007:
                m_236 = message.data().v96();
                break;
            case 0x80000008:
                m_236 = message.data().v96();
                break;
            case 0x80000009:
                m_236 = message.data().v96();
                break;
            case 0x8000000a:
                m_236 = message.data().v96();
                m_276 = message.data().v136();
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
