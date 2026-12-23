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

class CHBDmsStatusCode {
public:
    CHBDmsStatusCode &operator=(const CHBDmsStatusCode &status)
    {
        if (this != &status)
            m_code = status.m_code;
        return *this;
    }

private:
    int m_code;
};

class CHBDmsTableState {
public:
    CHBDmsTableState &operator=(const CHBDmsTableState &state) __asm__("FUN_0832cfd4");

private:
    int m_0[2];
};

class CHBDmsRowOffsets {
public:
    CHBDmsRowOffsets &operator=(const CHBDmsRowOffsets &offsets) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CHBDmsResultSet {
public:
    CHBDmsResultSet &operator=(const CHBDmsResultSet &result) __asm__("FUN_08322bbc");

private:
    int m_0[22];
};

struct CHBDmsSqlAttributes {
    CHBDmsTableState m_0;
    CHBDmsStatusCode m_8;
    int m_12;
    int m_16;
    CHBDmsResultSet m_20;
    CHBDmsRowOffsets m_108;
};

class CHBDmsSqlMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CHBDmsTableState &v56() const { return m_56.m_0; }
    const CHBDmsStatusCode &v64() const { return m_56.m_8; }
    const int &v68() const { return m_56.m_12; }
    const int &v72() const { return m_56.m_16; }
    const CHBDmsResultSet &v76() const { return m_56.m_20; }
    const CHBDmsSqlAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CHBDmsSqlAttributes m_56;
};

struct CHBDmsSqlMessageMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const CHBDmsSqlMessageMap sqlEventMap __asm__("d_09d76938");

class CHBDmsSqlProxyClient {
public:
    void handleMessage(const CHBDmsSqlMessage &message) __asm__("FUN_08f5fcac");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CHBDmsTableState m_100;
    char m_108[24];
    CHBDmsStatusCode m_132;
    int m_136;
    int m_140;
    CHBDmsResultSet m_144;
    CHBDmsRowOffsets m_232;
};

void CHBDmsSqlProxyClient::handleMessage(const CHBDmsSqlMessage &message)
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
            case 0x80000003:
                m_132 = message.v64();
                m_136 = message.v68();
                m_140 = message.v72();
                break;
            case 0x80000000:
                m_132 = message.v64();
                m_144 = message.v76();
                m_136 = message.v68();
                break;
            case 0x80000002:
                m_132 = message.v64();
                break;
            case 0x80000001: {
                const CHBDmsSqlAttributes &attributes = message.attributes();
                m_132 = attributes.m_8;
                m_232 = attributes.m_108;
                m_140 = message.v72();
                break;
            }
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = sqlEventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
