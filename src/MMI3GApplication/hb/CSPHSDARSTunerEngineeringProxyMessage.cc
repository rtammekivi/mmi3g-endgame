/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class SDARSTunerEngineeringValueA {
public:
    SDARSTunerEngineeringValueA &operator=(const SDARSTunerEngineeringValueA &other) __asm__("FUN_091a2f08");

private:
    int m_0;
};

struct SDARSTunerEngineeringRecord4 {
    char m_0[4];
};

struct SDARSTunerEngineeringRecord8 {
    char m_0[8];
};

struct SDARSTunerEngineeringData {
    const int &v0() const { return m_0; }
    const SDARSTunerEngineeringRecord4 &v4() const { return m_4; }
    const SDARSTunerEngineeringRecord8 &v8() const { return m_8; }
    const SDARSTunerEngineeringValueA &v16() const { return m_16; }

    int m_0;
    SDARSTunerEngineeringRecord4 m_4;
    SDARSTunerEngineeringRecord8 m_8;
    SDARSTunerEngineeringValueA m_16;
};

class SDARSTunerEngineeringMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SDARSTunerEngineeringData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    SDARSTunerEngineeringData m_data;
};

class CSPHSDARSTunerEngineeringProxy {
public:
    void handleMessage(const SDARSTunerEngineeringMessage &message) __asm__("FUN_091a38b4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    SDARSTunerEngineeringRecord4 m_104;
    SDARSTunerEngineeringRecord8 m_108;
    SDARSTunerEngineeringValueA m_116;
};

void CSPHSDARSTunerEngineeringProxy::handleMessage(const SDARSTunerEngineeringMessage &message)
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
                m_108 = message.data().v8();
                break;
            case 0xc0000003:
                m_116 = message.data().v16();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
