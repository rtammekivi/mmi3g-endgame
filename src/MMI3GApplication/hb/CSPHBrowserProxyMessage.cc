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

class BrowserValueA {
public:
    BrowserValueA &operator=(const BrowserValueA &other) __asm__("FUN_0913d74c");

private:
    int m_0[8];
};

struct BrowserReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern BrowserReplyMap replyMap __asm__("d_09d804b8");

class BrowserMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56; }
    const CHBString &v60() const { return m_60; }
    const CHBString &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const BrowserValueA &v76() const { return m_76; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const CHBString &v116() const { return m_116; }
    const int &v120() const { return m_120; }
    const int &v124() const { return m_124; }
    const int &v128() const { return m_128; }
    const int &v132() const { return m_132; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    CHBString m_60;
    CHBString m_64;
    int m_68;
    int m_72;
    BrowserValueA m_76;
    int m_108;
    int m_112;
    CHBString m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
};

class CSPHBrowserProxy {
public:
    void handleMessage(const BrowserMessage &message) __asm__("FUN_0913e6ac");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    CHBString m_104;
    CHBString m_108;
    int m_112;
    int m_116;
    BrowserValueA m_120;
    char m_152[52];
    int m_204;
    int m_208;
    CHBString m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
};

void CSPHBrowserProxy::handleMessage(const BrowserMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned request = id;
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
            case 0xc0000004:
                m_116 = message.v72();
                break;
            case 0xc0000005:
                m_120 = message.v76();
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
                m_204 = message.v108();
                m_208 = message.v112();
                m_212 = message.v116();
                break;
            case 0x80000001:
                m_216 = message.v120();
                break;
            case 0x80000002:
                m_220 = message.v124();
                m_224 = message.v128();
                break;
            case 0x80000003:
                m_228 = message.v132();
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
