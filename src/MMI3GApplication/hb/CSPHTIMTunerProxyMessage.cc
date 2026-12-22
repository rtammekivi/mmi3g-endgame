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

class TIMTunerValueA {
public:
    TIMTunerValueA &operator=(const TIMTunerValueA &other) __asm__("FUN_091b854c");

private:
    int m_0[7];
};

class TIMTunerValueB {
public:
    TIMTunerValueB &operator=(const TIMTunerValueB &other) __asm__("FUN_091b83e0");

private:
    int m_0[5];
};

struct TIMTunerRecord6 {
    char m_0[6];
};

struct TIMTunerRecord2 {
    char m_0[2];
};

struct TIMTunerPair8 {
    int m_0[2];
};

struct TIMTunerData {
    const TIMTunerValueA &v0() const { return m_0; }
    const TIMTunerValueB &v28() const { return m_28; }
    const TIMTunerRecord6 &v48() const { return m_48; }
    const TIMTunerRecord2 &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const TIMTunerPair8 &v64() const { return m_64; }
    const int &v72() const { return m_72; }

    TIMTunerValueA m_0;
    TIMTunerValueB m_28;
    TIMTunerRecord6 m_48;
    char m_54[2];
    TIMTunerRecord2 m_56;
    int m_60;
    TIMTunerPair8 m_64;
    int m_72;
};

class TIMTunerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const TIMTunerData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    TIMTunerData m_data;
};

class CSPHTIMTunerProxy {
public:
    void handleMessage(const TIMTunerMessage &message) __asm__("FUN_091b91a0");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    TIMTunerValueA m_100;
    TIMTunerValueB m_128;
    TIMTunerRecord6 m_148;
    char m_154[2];
    TIMTunerRecord2 m_156;
    int m_160;
    TIMTunerPair8 m_164;
    char m_172[28];
    int m_200;
};

void CSPHTIMTunerProxy::handleMessage(const TIMTunerMessage &message)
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
            case 0xc0000002:
                m_128 = message.data().v28();
                break;
            case 0xc0000001:
                m_148 = message.data().v48();
                break;
            case 0xc0000003:
                m_156 = message.data().v56();
                break;
            case 0xc0000004:
                m_160 = message.data().v60();
                break;
            case 0xc0000005:
                m_164 = message.data().v64();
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
                m_200 = message.data().v72();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
