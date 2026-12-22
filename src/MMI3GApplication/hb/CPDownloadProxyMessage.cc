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

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class DownloadValueD {
public:
    DownloadValueD &operator=(const DownloadValueD &other) __asm__("FUN_08444368");

private:
    int m_0[4];
};

struct DownloadAttributes {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const long long &v8() const { return m_8; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const DownloadValueD &v24() const { return m_24; }
    const CHBString &v40() const { return m_40; }
    const CStringList &v44() const { return m_44; }
    const CStringList &v60() const { return m_60; }
    const CHBPairList &v76() const { return m_76; }
    const CHBString &v92() const { return m_92; }

    int m_0;
    int m_4;
    long long m_8;
    int m_16;
    int m_20;
    DownloadValueD m_24;
    CHBString m_40;
    CStringList m_44;
    CStringList m_60;
    CHBPairList m_76;
    CHBString m_92;
};

class DownloadMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56.m_0; }
    const int &v60() const { return m_56.m_4; }
    const long long &v64() const { return m_56.m_8; }
    const int &v72() const { return m_56.m_16; }
    const DownloadValueD &v80() const { return m_56.m_24; }
    const CHBString &v96() const { return m_56.m_40; }
    const CStringList &v100() const { return m_56.m_44; }
    const CStringList &v116() const { return m_56.m_60; }
    const CHBPairList &v132() const { return m_56.m_76; }
    const CHBString &v148() const { return m_56.m_92; }
    const DownloadAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    DownloadAttributes m_56;
};

class CPDownloadProxy {
public:
    void handleMessage(const DownloadMessage &message) __asm__("FUN_08719db4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    char m_104[44];
    int m_148;
    long long m_152;
    int m_160;
    int m_164;
    DownloadValueD m_168;
    CHBString m_184;
    CStringList m_188;
    CStringList m_204;
    CHBPairList m_220;
    CHBString m_236;
};

void CPDownloadProxy::handleMessage(const DownloadMessage &message)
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
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_160 = message.attributes().v16();
                break;
            case 0x80000001:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_164 = message.attributes().v20();
                m_160 = message.attributes().v16();
                break;
            case 0x80000002:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_160 = message.attributes().v16();
                break;
            case 0x80000003:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_168 = message.attributes().v24();
                m_160 = message.attributes().v16();
                break;
            case 0x80000004:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_160 = message.attributes().v16();
                break;
            case 0x80000005:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_184 = message.attributes().v40();
                m_160 = message.attributes().v16();
                break;
            case 0x80000006:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_160 = message.attributes().v16();
                break;
            case 0x80000007:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_188 = message.attributes().v44();
                m_160 = message.attributes().v16();
                break;
            case 0x80000008:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_160 = message.attributes().v16();
                break;
            case 0x80000009:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_204 = message.attributes().v60();
                m_160 = message.attributes().v16();
                break;
            case 0x8000000a:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_160 = message.attributes().v16();
                break;
            case 0x8000000b:
                m_148 = message.attributes().v4();
                m_152 = message.attributes().v8();
                m_220 = message.attributes().v76();
                m_160 = message.attributes().v16();
                break;
            case 0x8000000c:
                m_236 = message.attributes().v92();
                break;
            case 0x8000000d:
                m_160 = message.attributes().v16();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
