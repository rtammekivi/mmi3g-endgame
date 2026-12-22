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

class CallListsValueA {
public:
    CallListsValueA &operator=(const CallListsValueA &other) __asm__("FUN_08985b70");

private:
    int m_0[9];
};

struct CallListsData {
    const int &v0() const { return m_0; }
    const CallListsValueA &v4() const { return m_4; }
    const CallListsValueA &v40() const { return m_40; }
    const CallListsValueA &v76() const { return m_76; }
    const CallListsValueA &v112() const { return m_112; }
    const CallListsValueA &v148() const { return m_148; }
    const CallListsValueA &v184() const { return m_184; }
    const int &v220() const { return m_220; }
    const int &v224() const { return m_224; }

    int m_0;
    CallListsValueA m_4;
    CallListsValueA m_40;
    CallListsValueA m_76;
    CallListsValueA m_112;
    CallListsValueA m_148;
    CallListsValueA m_184;
    int m_220;
    int m_224;
};

class CallListsMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CallListsData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CallListsData m_data;
};

class CSPHCallListsProxy {
public:
    void handleMessage(const CallListsMessage &message) __asm__("FUN_09142ff0");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    CallListsValueA m_104;
    CallListsValueA m_140;
    CallListsValueA m_176;
    CallListsValueA m_212;
    CallListsValueA m_248;
    CallListsValueA m_284;
    int m_320;
    int m_324;
};

void CSPHCallListsProxy::handleMessage(const CallListsMessage &message)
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
            case 0xc0000001:
                m_104 = message.data().v4();
                break;
            case 0xc0000002:
                m_140 = message.data().v40();
                break;
            case 0xc0000003:
                m_176 = message.data().v76();
                break;
            case 0xc0000004:
                m_212 = message.data().v112();
                break;
            case 0xc0000006:
                m_248 = message.data().v148();
                break;
            case 0xc0000005:
                m_284 = message.data().v184();
                break;
            case 0xc0000007:
                m_320 = message.data().v220();
                break;
            case 0xc0000008:
                m_324 = message.data().v224();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
