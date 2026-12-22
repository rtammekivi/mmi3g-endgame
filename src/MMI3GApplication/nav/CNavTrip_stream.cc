/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec */
#include "CNavTripSegmentList.h"

void writeFlag(CNavDataBuffer *buffer, int value) __asm__("FUN_08df01a0");

int CNavTrip::readFromStream(const CMostPayload &payload, int hasId)
{
    int ok = 1;
    m_isResolved = 1;
    if (m_segments.count())
        m_segments.clear();
    m_id = 0;
    m_location.clear();
    CHBByteReader reader(payload);
    if (hasId) {
        unsigned short id = 0;
        reader.read(id);
        m_id = id;
    }
    ok = m_segments.readFromStream(payload);
    if (ok) {
        unsigned char value = 0;
        reader.read(value);
        m_isResolved = value != 0;
        ok = reader.isReadErr() ^ 1;
        if (ok) {
            ok = m_location.readFromStream(payload);
            if (!ok) {
                m_location.clear();
                m_isResolved = 1;
            } else {
                ok = reader.isReadErr() ^ 1;
            }
        }
    }
    return ok;
}

bool CNavTrip::write(CNavDataBuffer &buffer) const
{
    buffer.writeShort(m_id);
    bool ok = m_segments.write(buffer);
    if (ok) {
        int isResolved = m_isResolved;
        if (m_location.count() < 0) {
            writeFlag(&buffer, 1);
            buffer.writeCount(0);
        } else {
            writeFlag(&buffer, isResolved);
            ok = m_location.write(buffer);
        }
    }
    return ok;
}
