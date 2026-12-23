/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CNavVersionC1Ev=0x08e317f4 _ZN11CNavVersionD1Ev=0x08e31874 _ZTV11CNavVersion=0x09868bdc */
#include "navStreamObject.h"

extern const char noText[] __asm__("s_09868b90");
extern const char noRelease[] __asm__("s_09868bf4");
extern const char noBuild[] __asm__("s_09868bfc");

inline int succeeded(int result)
{
    return result;
}

class CNavVersion : public CNavStreamObject {
public:
    CNavVersion();
    virtual ~CNavVersion();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e319c0");
    int readFromStream(const CMostPayload &payload) __asm__("FUN_08e318dc");

private:
    int m_id;
    CHBString m_release;
    CHBString m_build;
    int m_kind;
};

class CNavVersionInfo {
public:
    virtual ~CNavVersionInfo();
    virtual void removeAll();
    virtual int addElement(const CNavVersion &version);
    int readFromStream(const CMostPayload &payload) __asm__("FUN_08e31614");

private:
    int m_4[15];
    CNavVersion m_software;
    CNavVersion m_database;
    CHBString m_name;
    CHBString m_region;
    CNavVersion m_hardware;
    CNavVersion m_protocol;
};

int CNavVersionInfo::readFromStream(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    m_software.readFromStream(payload);
    m_database.readFromStream(payload);
    CHBString empty(noText);
    m_name = empty;
    m_region = empty;
    reader.readText(STREAM_TEXT_MAXIMUM, m_name);
    reader.readText(STREAM_TEXT_MAXIMUM, m_region);
    m_hardware.readFromStream(payload);
    int ok = m_protocol.readFromStream(payload);
    removeAll();
    if (ok) {
        int count = 0;
        reader.readCount(count);
        if (count > 0) {
            CNavVersion version;
            for (int i = 0; i < count && succeeded(ok); i++) {
                ok = version.readFromStream(payload);
                if (reader.isReadErr())
                    ok = 0;
                else if (ok)
                    ok = addElement(version);
            }
        }
    }
    return ok;
}

CNavVersion::CNavVersion() : m_id(0), m_kind(0)
{
    CHBString release(noRelease);
    m_release = release;
    CHBString build(noBuild);
    m_build = build;
}

int CNavVersion::readFromStream(const CMostPayload &payload)
{
    int ok = 0;
    CHBByteReader reader(payload);
    CHBString release;
    CHBString build;
    unsigned short id = 0;
    unsigned short kind = 0;
    reader.read(id);
    reader.readText(STREAM_TEXT_MAXIMUM, release);
    reader.readText(STREAM_TEXT_MAXIMUM, build);
    reader.read(kind);
    if (!reader.isReadErr()) {
        ok = 1;
        m_id = id;
        m_release = release;
        m_build = build;
        m_kind = kind;
    }
    return ok;
}

bool CNavVersion::write(CNavDataBuffer &buffer) const
{
    unsigned short kind = m_kind;
    buffer.writeShort(m_id);
    buffer.writeText(m_release);
    buffer.writeText(m_build);
    buffer.writeShort(kind);
    return true;
}
