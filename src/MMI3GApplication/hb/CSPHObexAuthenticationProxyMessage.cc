/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

class ObexAuthenticationMessage {
public:
    const CHBString &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const CHBString &v64() const { return m_64; }
    const int &v68() const { return m_68; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CHBString m_56;
    int m_60;
    CHBString m_64;
    int m_68;
};

class CSPHObexAuthenticationProxy {
public:
    void handleMessage(const ObexAuthenticationMessage &message) __asm__("FUN_091974c4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[116];
    CHBString m_116;
    int m_120;
    CHBString m_124;
    int m_128;
};

void CSPHObexAuthenticationProxy::handleMessage(const ObexAuthenticationMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_116 = message.v56();
                m_120 = message.v60();
                m_124 = message.v64();
                break;
            case 0x80000001:
                m_128 = message.v68();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
