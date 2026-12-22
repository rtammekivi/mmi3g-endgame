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

class ProfileManagerValueA {
public:
    ProfileManagerValueA &operator=(const ProfileManagerValueA &other) __asm__("FUN_0919f6d0");

private:
    int m_0[10];
};

struct ProfileManagerReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern ProfileManagerReplyMap replyMap __asm__("d_09d81000");

struct ProfileManagerData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const ProfileManagerValueA &v8() const { return m_8; }
    const int &v48() const { return m_48; }
    const int &v52() const { return m_52; }
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const CHBString &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const int &v96() const { return m_96; }
    const int &v100() const { return m_100; }
    const int &v104() const { return m_104; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }

    int m_0;
    int m_4;
    ProfileManagerValueA m_8;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    CHBString m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};

class ProfileManagerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const ProfileManagerData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    ProfileManagerData m_data;
};

class CSPHProfileManagerProxy {
public:
    void handleMessage(const ProfileManagerMessage &message) __asm__("FUN_091a087c");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    int m_104;
    ProfileManagerValueA m_108;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    char m_176[80];
    CHBString m_256;
    int m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
    int m_288;
    int m_292;
};

void CSPHProfileManagerProxy::handleMessage(const ProfileManagerMessage &message)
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
                m_148 = message.data().v48();
                break;
            case 0xc0000004:
                m_152 = message.data().v52();
                break;
            case 0xc0000005:
                m_156 = message.data().v56();
                break;
            case 0xc0000006:
                m_160 = message.data().v60();
                break;
            case 0xc0000007:
                m_164 = message.data().v64();
                break;
            case 0xc0000008:
                m_168 = message.data().v68();
                break;
            case 0xc0000009:
                m_172 = message.data().v72();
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
                m_256 = message.data().v76();
                break;
            case 0x80000007:
                m_260 = message.data().v80();
                m_264 = message.data().v84();
                break;
            case 0x80000009:
                m_260 = message.data().v80();
                m_264 = message.data().v84();
                break;
            case 0x80000002:
                m_260 = message.data().v80();
                m_268 = message.data().v88();
                m_272 = message.data().v92();
                m_276 = message.data().v96();
                break;
            case 0x80000001:
                m_280 = message.data().v100();
                m_256 = message.data().v76();
                m_264 = message.data().v84();
                break;
            case 0x80000003:
                m_260 = message.data().v80();
                break;
            case 0x80000004:
                m_260 = message.data().v80();
                break;
            case 0x80000005:
                m_260 = message.data().v80();
                break;
            case 0x80000006:
                m_260 = message.data().v80();
                break;
            case 0x80000008:
                m_260 = message.data().v80();
                break;
            case 0x8000000a:
                m_260 = message.data().v80();
                break;
            case 0x8000000b:
                m_284 = message.data().v104();
                m_288 = message.data().v108();
                m_292 = message.data().v112();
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
