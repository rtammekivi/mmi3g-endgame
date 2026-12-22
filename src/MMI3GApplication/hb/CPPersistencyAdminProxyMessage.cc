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

class CHBMemoryStream {
public:
    CHBMemoryStream &operator=(const CHBMemoryStream &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

struct CPPersistencyAdminProxyAttributes {
    const int &v0() const { return m_0; }
    const char &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const CHBString &v16() const { return m_16; }
    const char &v20() const { return m_20; }
    const char &v21() const { return m_21; }
    const CInterfaceVersion &v22() const { return m_22; }
    const CHBMemoryStream &v28() const { return m_28; }
    const int &v52() const { return m_52; }
    const char &v56() const { return m_56; }

    int m_0;
    char m_4;
    int m_8;
    int m_12;
    CHBString m_16;
    char m_20;
    char m_21;
    CInterfaceVersion m_22;
    CHBMemoryStream m_28;
    int m_52;
    char m_56;
};

class CPPersistencyAdminProxyMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56.m_0; }
    const char &v60() const { return m_56.m_4; }
    const int &v64() const { return m_56.m_8; }
    const int &v68() const { return m_56.m_12; }
    const CHBString &v72() const { return m_56.m_16; }
    const char &v76() const { return m_56.m_20; }
    const char &v77() const { return m_56.m_21; }
    const CInterfaceVersion &v78() const { return m_56.m_22; }
    const CHBMemoryStream &v84() const { return m_56.m_28; }
    const int &v108() const { return m_56.m_52; }
    const char &v112() const { return m_56.m_56; }
    const CPPersistencyAdminProxyAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CPPersistencyAdminProxyAttributes m_56;
};

class CPPersistencyAdminProxy {
public:
    void handleMessage(const CPPersistencyAdminProxyMessage &message) __asm__("FUN_09030944");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    char m_104;
    char m_105[3];
    int m_108;
    char m_112[44];
    int m_156;
    CHBString m_160;
    char m_164;
    char m_165;
    CInterfaceVersion m_166;
    CHBMemoryStream m_172;
    int m_196;
    char m_200;
};

struct CPPersistencyAdminProxyEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const CPPersistencyAdminProxyEventMap eventMap __asm__("d_09d7d830");

void CPPersistencyAdminProxy::handleMessage(const CPPersistencyAdminProxyMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned attribute = id;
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
            case 0xc0000001:
                m_100 = message.v56();
                break;
            case 0xc0000000:
                m_104 = message.v60();
                break;
            case 0xc0000002:
                m_108 = message.v64();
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
                m_156 = message.attributes().v12();
                break;
            case 0x80000001:
                m_156 = message.attributes().v12();
                break;
            case 0x80000004:
                m_160 = message.attributes().v16();
                m_164 = message.attributes().v20();
                m_165 = message.attributes().v21();
                m_166 = message.attributes().v22();
                m_172 = message.attributes().v28();
                break;
            case 0x80000005:
                m_160 = message.attributes().v16();
                m_164 = message.attributes().v20();
                m_165 = message.attributes().v21();
                m_156 = message.attributes().v12();
                break;
            case 0x80000006:
                m_160 = message.attributes().v16();
                m_165 = message.attributes().v21();
                m_166 = message.attributes().v22();
                m_172 = message.attributes().v28();
                break;
            case 0x80000007:
                m_160 = message.attributes().v16();
                m_165 = message.attributes().v21();
                m_156 = message.attributes().v12();
                break;
            case 0x80000002:
                m_156 = message.attributes().v12();
                break;
            case 0x80000003:
                m_156 = message.attributes().v12();
                break;
            case 0x80000008:
                m_196 = message.attributes().v52();
                break;
            case 0x80000009:
                m_200 = message.attributes().v56();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = eventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
