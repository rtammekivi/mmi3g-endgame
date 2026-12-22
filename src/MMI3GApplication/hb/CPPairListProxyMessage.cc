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

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

struct PairListAttributes {
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const CHBPairList &v12() const { return m_12; }
    const CHBPairList &v28() const { return m_28; }

    CHBString m_0;
    int m_4;
    int m_8;
    CHBPairList m_12;
    CHBPairList m_28;
};

class ProxyMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CHBString &v56() const { return m_56.m_0; }
    const PairListAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    PairListAttributes m_56;
};

struct RequestTable {
    char m_0[28];
    const unsigned *m_replies;
};

extern RequestTable requestTable __asm__("d_09d83548");

class CPairListProxy {
public:
    void handleMessage(const ProxyMessage &message) __asm__("FUN_0922d9a8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CHBString m_100;
    char m_104[20];
    int m_124;
    int m_128;
    CHBPairList m_132;
    CHBPairList m_148;
};

void CPairListProxy::handleMessage(const ProxyMessage &message)
{
    unsigned request = message.m_36;
    unsigned type = message.m_32;
    unsigned id = request;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(request, valid ? 2 : 1);
        if (valid) {
            switch (request) {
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
        setAttributeState(request, valid ? 2 : 1);
        if (valid) {
            switch (request) {
            case 0x80000000:
                m_124 = message.attributes().v4();
                m_128 = message.attributes().v8();
                break;
            case 0x80000001:
                m_124 = message.attributes().v4();
                m_128 = message.attributes().v8();
                m_132 = message.attributes().v12();
                m_148 = message.attributes().v28();
                break;
            case 0x80000002:
                m_124 = message.attributes().v4();
                m_128 = message.attributes().v8();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = requestTable.m_replies[request];
        if (reply <= 0xbfffffff) {
            setAttributeState(reply, 1);
            id = reply;
        }
        break;
    }
    }
    dispatch(id, request, type, message.m_40);
}
