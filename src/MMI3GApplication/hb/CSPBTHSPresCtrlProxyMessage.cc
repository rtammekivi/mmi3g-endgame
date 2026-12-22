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

class BTHSPresCtrlMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const signed char &v56() const { return m_56; }
    const CHBString &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    signed char m_56;
    CHBString m_60;
    int m_64;
    int m_68;
};

class CSPBTHSPresCtrlProxy {
public:
    void handleMessage(const BTHSPresCtrlMessage &message) __asm__("FUN_091b5dec");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    signed char m_100;
    CHBString m_104;
    int m_108;
    int m_112;
};

void CSPBTHSPresCtrlProxy::handleMessage(const BTHSPresCtrlMessage &message)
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
                m_104 = message.v60();
                break;
            case 0xc0000002:
                m_108 = message.v64();
                break;
            case 0xc0000003:
                m_112 = message.v68();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
