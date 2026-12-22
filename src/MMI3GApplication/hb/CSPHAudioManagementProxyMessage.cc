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

struct AudioManagementData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

class AudioManagementMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const AudioManagementData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    AudioManagementData m_data;
};

class CSPHAudioManagementProxy {
public:
    void handleMessage(const AudioManagementMessage &message) __asm__("FUN_09132140");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    char m_104[16];
    int m_120;
    int m_124;
    int m_128;
};

void CSPHAudioManagementProxy::handleMessage(const AudioManagementMessage &message)
{
    unsigned id = message.m_36;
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
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000002:
                m_120 = message.data().v4();
                break;
            case 0x80000004:
                m_120 = message.data().v4();
                break;
            case 0x80000003:
                m_120 = message.data().v4();
                break;
            case 0x80000006:
                m_120 = message.data().v4();
                m_124 = message.data().v8();
                break;
            case 0x80000000:
                m_120 = message.data().v4();
                break;
            case 0x80000001:
                m_120 = message.data().v4();
                m_128 = message.data().v12();
                break;
            case 0x80000005:
                m_120 = message.data().v4();
                m_128 = message.data().v12();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
