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

struct ProfMgrAdbReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern ProfMgrAdbReplyMap replyMap __asm__("d_09d815bc");

struct ProfMgrAdbData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const int &v24() const { return m_24; }
    const int &v28() const { return m_28; }
    const int &v32() const { return m_32; }
    const int &v36() const { return m_36; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
};

class ProfMgrAdbMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const ProfMgrAdbData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    ProfMgrAdbData m_data;
};

class CSPProfMgrAdbProxy {
public:
    void handleMessage(const ProfMgrAdbMessage &message) __asm__("FUN_091cffb0");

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
    char m_124[40];
    int m_164;
    int m_168;
    int m_172;
    int m_176;
};

void CSPProfMgrAdbProxy::handleMessage(const ProfMgrAdbMessage &message)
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
                m_164 = message.data().v24();
                m_168 = message.data().v28();
                m_172 = message.data().v32();
                break;
            case 0x80000002:
                m_176 = message.data().v36();
                break;
            case 0x80000005:
                m_176 = message.data().v36();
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
