/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN11CTripChangeC1Ev=0x08e3ce54 _ZN11CTripChangeD1Ev=0x08e3cec4 _ZN11CTripChangeD0Ev=0x08e3cf14 _ZTV11CTripChange=0x09869fd8 _ZN16CTripChangeEntryC1Ev=0x08e3d170 _ZN16CTripChangeEntryD1Ev=0x08e3d18c _ZdlPv=0x0807e414 */
#include "navStreamObject.h"

#pragma interface

class CTripChangeEntry {
public:
    CTripChangeEntry();
    virtual ~CTripChangeEntry();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3d1c0");
    CTripChangeEntry &operator=(const CTripChangeEntry &other)
    {
        m_segment = other.m_segment;
        m_length = other.m_length;
        return *this;
    }

    int m_segment;
    int m_length;
};

class CTripChange {
public:
    enum { MAXIMUM = 16 };

    CTripChange();
    virtual ~CTripChange();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3d074");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3cfb8");

private:
    int m_count;
    CTripChangeEntry m_default;
    CTripChangeEntry m_entries[MAXIMUM];
};

CTripChange::CTripChange()
    : m_count(0)
{
    for (int i = 0; i < MAXIMUM; i++)
        m_entries[i] = m_default;
    m_count = 0;
}

CTripChange::~CTripChange()
{
}

bool CTripChange::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    CHBByteReader reader(payload);
    reader.readCount(m_count);
    if (m_count < 0) {
        m_count = 0;
        isRead = false;
    } else if (m_count > MAXIMUM) {
        m_count = MAXIMUM;
        isRead = false;
    }
    bool isFailed = false;
    for (int i = 0; i < m_count && !isFailed; i++) {
        if (!m_entries[i].readFromStream(payload)) {
            isRead = false;
            isFailed = true;
        }
    }
    if (reader.isReadErr()) {
        isRead = false;
        m_count = 0;
    }
    return isRead;
}

bool CTripChange::write(CNavDataBuffer &buffer) const
{
    buffer.writeCount(m_count);
    for (int i = 0; i < m_count; i++) {
        buffer.writeShort(m_entries[i].m_segment);
        buffer.writeCount(m_entries[i].m_length);
    }
    return true;
}
