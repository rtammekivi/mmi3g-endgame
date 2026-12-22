/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CNavDataBuffer.h"

void writeSignedShort(CNavDataBuffer *buffer, short value) __asm__("FUN_08df04e8");

class CNavSignPostData {
public:
    bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e387fc");

private:
    int m_0[3];
};

class CNavSignPostEntry {
public:
    virtual ~CNavSignPostEntry();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e389f0");

private:
    unsigned short m_id;
    CNavSignPostData m_data;
    unsigned char m_kind;
    short m_distance;
};

bool CNavSignPostEntry::write(CNavDataBuffer &buffer) const
{
    buffer.writeShort(m_id);
    bool isWritten = m_data.write(buffer);
    if (isWritten) {
        buffer.writeByte(m_kind);
        writeSignedShort(&buffer, m_distance);
    }
    return isWritten;
}
