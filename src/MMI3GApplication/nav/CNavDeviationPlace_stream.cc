/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN9CHBStringD1Ev=0x08077774 */
#include "navStreamObject.h"

class CNavDeviationPlace {
public:
    virtual ~CNavDeviationPlace();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3dd48");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3dc4c");
    void clear() __asm__("FUN_08e3db70");

private:
    unsigned short m_kind;
    unsigned short m_type;
    int m_longitude;
    int m_latitude;
    CHBString m_name;
};

class CNavDeviationLength {
public:
    virtual ~CNavDeviationLength();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3de64");
    void clear() __asm__("FUN_08e3de04");

private:
    int m_kind;
    int m_length;
};

bool CNavDeviationPlace::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    unsigned short kind = 0;
    unsigned short type = 0;
    unsigned short longitude = 0;
    unsigned short latitude = 0;
    CHBString name;
    CHBByteReader reader(payload);
    reader.read(kind);
    reader.read(type);
    reader.read(longitude);
    reader.read(latitude);
    reader.readText(STREAM_TEXT_MAXIMUM, name);
    if (reader.isReadErr()) {
        isRead = false;
        clear();
    } else {
        m_kind = kind;
        m_type = type;
        m_longitude = longitude;
        m_latitude = latitude;
        m_name = name;
    }
    return isRead;
}

bool CNavDeviationPlace::write(CNavDataBuffer &buffer) const
{
    unsigned short kind = m_kind;
    unsigned short type = m_type;
    unsigned short longitude = m_longitude;
    unsigned short latitude = m_latitude;
    buffer.writeShort(kind);
    buffer.writeShort(type);
    buffer.writeShort(longitude);
    buffer.writeShort(latitude);
    buffer.writeText(m_name);
    return true;
}

bool CNavDeviationLength::readFromStream(const CMostPayload &payload)
{
    clear();
    CHBByteReader reader(payload);
    bool isRead = false;
    unsigned short value = 0;
    reader.read(value);
    int size = value;
    if (size > 1) {
        reader.read(value);
        isRead = true;
        m_kind = value;
        if (m_kind) {
            if (size == 4) {
                reader.read(value);
                m_length = value;
            } else if (size > 5)
                reader.readCount(m_length);
            else
                isRead = false;
        }
    }
    return isRead;
}
