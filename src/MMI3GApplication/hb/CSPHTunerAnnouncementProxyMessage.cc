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

class TunerAnnouncementMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const short &v56() const { return m_56; }
    const short &v58() const { return m_58; }
    const int &v60() const { return m_60; }
    const CHBString &v64() const { return m_64; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    short m_56;
    short m_58;
    int m_60;
    CHBString m_64;
};

class CSPHTunerAnnouncementProxy {
public:
    void handleMessage(const TunerAnnouncementMessage &message) __asm__("FUN_091bde80");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    short m_100;
    short m_102;
    int m_104;
    CHBString m_108;
};

void CSPHTunerAnnouncementProxy::handleMessage(const TunerAnnouncementMessage &message)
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
                m_100 = message.v56();
                break;
            case 0xc0000001:
                m_102 = message.v58();
                break;
            case 0xc0000002:
                m_104 = message.v60();
                break;
            case 0xc0000003:
                m_108 = message.v64();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
