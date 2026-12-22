/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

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

class StatusValueB {
public:
    StatusValueB &operator=(const StatusValueB &other) __asm__("FUN_0871bf3c");

private:
    int m_0[8];
};

class StatusValueC {
public:
    StatusValueC &operator=(const StatusValueC &other) __asm__("FUN_0871c0b8");

private:
    int m_0[6];
};

class StatusValueD {
public:
    StatusValueD &operator=(const StatusValueD &other) __asm__("FUN_0907a6d8");

private:
    int m_0[5];
};

class StatusValueE {
public:
    StatusValueE &operator=(const StatusValueE &other) __asm__("FUN_0907aaa4");

private:
    int m_0[8];
};

struct StatusData20 {
    int m_0[5];
};

struct StatusData28 {
    int m_0[7];
};

struct StatusData32 {
    int m_0[8];
};

struct StatusData12 {
    int m_0[3];
};

struct StatusAttributes {
    const int &v0() const { return m_0; }
    const CHBString &v4() const { return m_4; }
    const CHBString &v8() const { return m_8; }
    const StatusData20 &v12() const { return m_12; }
    const StatusData28 &v32() const { return m_32; }
    const StatusData32 &v60() const { return m_60; }
    const StatusData12 &v92() const { return m_92; }
    const StatusValueD &v104() const { return m_104; }
    const StatusValueB &v124() const { return m_124; }
    const StatusValueC &v156() const { return m_156; }
    const StatusValueE &v180() const { return m_180; }
    const int &v212() const { return m_212; }
    const int &v216() const { return m_216; }

    int m_0;
    CHBString m_4;
    CHBString m_8;
    StatusData20 m_12;
    StatusData28 m_32;
    StatusData32 m_60;
    StatusData12 m_92;
    StatusValueD m_104;
    StatusValueB m_124;
    StatusValueC m_156;
    StatusValueE m_180;
    int m_212;
    int m_216;
};

class StatusMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56.m_0; }
    const CHBString &v60() const { return m_56.m_4; }
    const CHBString &v64() const { return m_56.m_8; }
    const StatusData20 &v68() const { return m_56.m_12; }
    const StatusData28 &v88() const { return m_56.m_32; }
    const StatusData32 &v116() const { return m_56.m_60; }
    const StatusData12 &v148() const { return m_56.m_92; }
    const StatusValueD &v160() const { return m_56.m_104; }
    const StatusValueB &v180() const { return m_56.m_124; }
    const StatusValueC &v212() const { return m_56.m_156; }
    const StatusValueE &v236() const { return m_56.m_180; }
    const int &v268() const { return m_56.m_212; }
    const int &v272() const { return m_56.m_216; }
    const StatusAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    StatusAttributes m_56;
};

class CPStatusProxy {
public:
    void handleMessage(const StatusMessage &message) __asm__("FUN_0871c0f8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    CHBString m_104;
    CHBString m_108;
    StatusData20 m_112;
    StatusData28 m_132;
    StatusData32 m_160;
    StatusData12 m_192;
    StatusValueD m_204;
    StatusValueB m_224;
    StatusValueC m_256;
    StatusValueE m_280;
    int m_312;
    char m_316[52];
    int m_368;
};

void CPStatusProxy::handleMessage(const StatusMessage &message)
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
                m_104 = message.attributes().m_4;
                break;
            case 0xc000000b:
                m_108 = message.attributes().m_8;
                break;
            case 0xc0000002:
                m_112 = message.attributes().m_12;
                break;
            case 0xc0000009:
                m_132 = message.attributes().m_32;
                break;
            case 0xc000000a:
                m_160 = message.attributes().m_60;
                break;
            case 0xc0000008:
                m_192 = message.attributes().m_92;
                break;
            case 0xc0000003:
                m_204 = message.attributes().m_104;
                break;
            case 0xc0000004:
                m_224 = message.attributes().m_124;
                break;
            case 0xc0000005:
                m_256 = message.attributes().m_156;
                break;
            case 0xc0000006:
                m_280 = message.attributes().m_180;
                break;
            case 0xc0000007:
                m_312 = message.v268();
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
                m_368 = message.attributes().v216();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
