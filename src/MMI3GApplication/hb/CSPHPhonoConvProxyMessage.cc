/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

class PhonoConvMessage {
public:
    const CHBString &v56() const { return m_56; }
    const CHBString &v60() const { return m_60; }
    const CHBString &v64() const { return m_64; }
    const CHBString &v68() const { return m_68; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CHBString m_56;
    CHBString m_60;
    CHBString m_64;
    CHBString m_68;
};

class CSPHPhonoConvProxy {
public:
    void handleMessage(const PhonoConvMessage &message) __asm__("FUN_09198a10");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[116];
    CHBString m_116;
    CHBString m_120;
    CHBString m_124;
    CHBString m_128;
};

void CSPHPhonoConvProxy::handleMessage(const PhonoConvMessage &message)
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
            if (id == 0x80000000) {
                m_116 = message.v56();
                m_120 = message.v60();
                m_124 = message.v64();
                m_128 = message.v68();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
