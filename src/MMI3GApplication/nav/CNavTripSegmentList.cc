/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CNavLocationDescriptionC1Ev=0x08e3a9fc _ZN15CNavTripSegmentC1Ev=0x08e31aa0 _ZTV15CNavTripSegment=0x09868c04 _ZNK7CHBListI15CNavTripSegmentEixEi=0x08e31f8c _ZN7CHBListI15CNavTripSegmentEixEi=0x08e3207c _ZN7CHBListI15CNavTripSegmentE6appendERKS0_=0x08e32460 */
#include "CNavTripSegmentList.h"

extern template struct CHBList<CNavTripSegment>;

extern const CHBTraceInfo tripSegmentReadTrace __asm__("d_09d10f7c");
extern const char readFailedText[] __asm__("s_09868c1c");

void removeLastSegment(CHBList<CNavTripSegment> *segments) __asm__("FUN_08e31e4c");

CNavTripSegment::CNavTripSegment() : m_kind(0), m_count(0)
{
    for (int i = 0; i < VALUES; i++)
        m_values[i] = 0;
    m_values[0] = 1;
}

CNavTripSegment &CNavTripSegment::operator=(const CNavTripSegment &other)
{
    if (this != &other) {
        m_location = other.m_location;
        m_kind = other.m_kind;
        m_count = other.m_count;
        setValues(m_count, other.m_values);
    }
    return *this;
}

bool CNavTripSegment::readFromStream(const CMostPayload &payload)
{
    CHBTrace trace(&tripSegmentReadTrace);
    CHBByteReader reader(payload);
    bool ok = m_location.readFromStream(payload);
    if (ok) {
        unsigned char value = 0;
        reader.read(value);
        m_kind = value;
        int count = 0;
        reader.readCount(count);
        m_count = 0;
        if (count >= 0) {
            for (int i = 0; i < count; i++) {
                reader.read(value);
                if (i < VALUES)
                    m_values[i] = value;
            }
            m_count = count;
            if (count > VALUES)
                m_count = VALUES;
        } else {
            ok = false;
        }
    }
    if (reader.isReadErr())
        ok = false;
    if (!ok)
        trace.info(readFailedText);
    return ok;
}

bool CNavTripSegment::write(CNavDataBuffer &buffer) const
{
    int count = m_location.count();
    bool ok = m_location.write(buffer);
    if (count != m_location.count())
        ok = false;
    else if (ok) {
        buffer.writeByte(m_kind);
        int size = m_count;
        if (size < 0)
            size = 0;
        if (m_count > VALUES)
            size = VALUES;
        buffer.writeCount(size);
        for (int i = 0; i < size; i++)
            buffer.writeByte(m_values[i]);
    }
    return ok;
}

bool CNavTripSegmentList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    if (static_cast<unsigned>(m_segments.count()) > MAXIMUM)
        return false;
    buffer.writeInt(m_segments.count());
    int size = m_segments.count();
    for (int i = 0; i < size && ok; i++)
        ok = m_segments[i].write(buffer);
    return ok;
}

static inline int isOutside(int index, int count)
{
    return (index < 0) | (index >= count);
}

const CNavTripSegment &CNavTripSegmentList::at(int index) const
{
    if (isOutside(index, m_segments.count()))
        return m_default;
    return m_segments[index];
}

CNavTripSegment &CNavTripSegmentList::operator[](int index)
{
    int count = m_segments.count();
    if (count == index) {
        m_segments.append(m_default);
        count = m_segments.count();
    }
    if (isOutside(index, count))
        return m_default;
    return m_segments[index];
}

bool CNavTripSegmentList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    clear();
    CHBByteReader reader(payload);
    int count = 0;
    reader.readCount(count);
    int size = count;
    if (size > MAXIMUM)
        return false;
    int stored = 0;
    for (int i = 0; i < size && ok; i++) {
        m_segments.append(m_default);
        CNavTripSegment &segment = m_segments[m_segments.count() - 1];
        ok = segment.readFromStream(payload);
        if (ok)
            stored++;
        else
            removeLastSegment(&m_segments);
    }
    if (stored != count)
        ok = false;
    if (reader.isReadErr())
        ok = false;
    return ok;
}
