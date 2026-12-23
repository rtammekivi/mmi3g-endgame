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

class CHBAttributeFlag {
public:
    CHBAttributeFlag &operator=(const CHBAttributeFlag &flag)
    {
        m_value = flag.m_value;
        return *this;
    }

private:
    int m_value;
};

class CHBDmsAdministrationMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const CHBString &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const CHBAttributeFlag &v72() const { return m_72; }
    const CHBString &v76() const { return m_76; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    int m_60;
    CHBString m_64;
    int m_68;
    CHBAttributeFlag m_72;
    CHBString m_76;
};

struct CHBDmsAdministrationMessageMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const CHBDmsAdministrationMessageMap administrationEventMap __asm__("d_09d76908");

class CHBDmsAdministrationProxy {
public:
    void handleMessage(const CHBDmsAdministrationMessage &message) __asm__("FUN_08f5a870");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    char m_104[24];
    int m_128;
    CHBString m_132;
    int m_136;
    CHBAttributeFlag m_140;
    CHBString m_144;
};

void CHBDmsAdministrationProxy::handleMessage(const CHBDmsAdministrationMessage &message)
{
    unsigned id = message.m_36;
    unsigned attribute = id;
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
                m_100 = message.v56();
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
                m_128 = message.v60();
                break;
            case 0x80000001:
                m_128 = message.v60();
                break;
            case 0x80000002:
                m_128 = message.v60();
                break;
            case 0x80000003:
                m_132 = message.v64();
                m_136 = message.v68();
                m_140 = message.v72();
                break;
            case 0x80000004:
                m_140 = message.v72();
                break;
            case 0x80000005:
                m_140 = message.v72();
                m_144 = message.v76();
                break;
            case 0x80000006:
                m_140 = message.v72();
                m_144 = message.v76();
                break;
            case 0x80000007:
                m_140 = message.v72();
                break;
            case 0x80000008:
                m_140 = message.v72();
                break;
            case 0x80000009:
                m_140 = message.v72();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = administrationEventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
