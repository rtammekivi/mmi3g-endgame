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

class ProfileManagerValueA {
public:
    ProfileManagerValueA &operator=(const ProfileManagerValueA &other) __asm__("FUN_0883e8a4");

private:
    int m_0;
};

struct ProfileManagerReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern ProfileManagerReplyMap replyMap __asm__("d_09d8156c");

struct ProfileManagerData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const ProfileManagerValueA &v24() const { return m_24; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    ProfileManagerValueA m_24;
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

class CSPProfileManagerProxy {
public:
    void handleMessage(const ProfileManagerMessage &message) __asm__("FUN_091cda34");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    char m_104[28];
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    ProfileManagerValueA m_152;
};

void CSPProfileManagerProxy::handleMessage(const ProfileManagerMessage &message)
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
                m_132 = message.data().v4();
                m_136 = message.data().v8();
                m_140 = message.data().v12();
                m_144 = message.data().v16();
                m_148 = message.data().v20();
                break;
            case 0x80000003:
                m_132 = message.data().v4();
                break;
            case 0x80000001:
                m_132 = message.data().v4();
                break;
            case 0x80000002:
                m_132 = message.data().v4();
                break;
            case 0x80000004:
                m_132 = message.data().v4();
                m_152 = message.data().v24();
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
