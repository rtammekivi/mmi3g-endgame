/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CNavTrackpointListC1Ev=0x08e30234 _ZN18CNavTrackpointListC1Ei=0x08e301c4 _ZN18CNavTrackpointListD0Ev=0x08e305e8 _ZN18CNavTrackpointListD1Ev=0x08e30654 _ZTV18CNavTrackpointList=0x09868a8c _ZdlPv=0x0807e414 _ZN14CNavTrackpointC1Ev=0x08e310a8 _ZN14CNavTrackpointD1Ev=0x08e310dc _ZN7CHBListI14CNavTrackpointEC1Ei=0x08e30154 _ZN7CHBListI14CNavTrackpointED1Ev=0x081df6c4 _ZN7CHBListI14CNavTrackpointEixEi=0x08e30294 _ZNK7CHBListI14CNavTrackpointEixEi=0x08e302cc _ZN7CHBListI14CNavTrackpointE6appendERKS0_=0x08e3083c _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec */
#include "CNavTrackpointList.h"

static inline int isOutside(int index, int count)
{
    return (index < 0) | (index >= count);
}

static inline int isBeyond(int index, int count)
{
    return (index < 0) | (index > count);
}

static inline int isAtLeast(int index, int limit)
{
    return index >= limit;
}

extern template struct CHBList<CNavTrackpoint>;

int hasReadError(const CNavDataBuffer &buffer) __asm__("FUN_08df0450");

static inline int listCapacity(int capacity)
{
    if (capacity >= CNavTrackpointList::FIXED)
        return capacity;
    return CNavTrackpointList::FIXED;
}

CNavTrackpointList::CNavTrackpointList(int capacity) : m_count(0), m_more(listCapacity(capacity))
{
    m_count = 0;
}

CNavTrackpointList::CNavTrackpointList() : m_count(0), m_more(FIXED)
{
    m_count = 0;
}

const CNavTrackpoint &CNavTrackpointList::at(int index) const
{
    return isOutside(index, count()) ? m_default : !isAtLeast(index, FIXED) ? m_fixed[index] : m_more[index - FIXED];
}

bool CNavTrackpointList::write(int count, CNavDataBuffer &buffer) const
{
    bool ok = true;
    for (int i = 0; i < count && ok; i++)
        ok = at(i).write(buffer);
    return ok;
}

bool CNavTrackpointList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    int size = count();
    buffer.writeCount(size);
    for (int i = 0; i < size && ok; i++)
        ok = at(i).write(buffer);
    return ok;
}

CNavTrackpointList::~CNavTrackpointList()
{
    clear();
    m_count = 0;
}

CNavTrackpoint &CNavTrackpointList::operator[](int index)
{
    int size = count();
    if (isBeyond(index, size)) {
        m_default.clear();
        return m_default;
    }
    if (!isAtLeast(index, FIXED)) {
        if (index == m_count)
            m_count = index + 1;
        return m_fixed[index];
    }
    if (index == size)
        m_more.append(m_default);
    return m_more[index - FIXED];
}

bool CNavTrackpointList::read(int count, CNavDataBuffer &buffer)
{
    clear();
    bool ok = true;
    for (int i = 0; i < count && ok; i++)
        ok = (*this)[i].read(buffer);
    if (hasReadError(buffer)) {
        clear();
        ok = false;
    }
    return ok;
}

bool CNavTrackpointList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    clear();
    CHBByteReader reader(payload);
    int count = 0;
    reader.readCount(count);
    if (reader.isReadErr() || count < 0) {
        count = 0;
        ok = false;
    }
    for (int i = 0; i < count && ok; i++)
        ok = (*this)[i].readFromStream(payload);
    if (reader.isReadErr()) {
        clear();
        ok = false;
    }
    return ok;
}

void CNavTrackpoint::set(int longitude, int latitude, int altitude, int timeHigh, int timeLow, unsigned short flags, int speed)
{
    m_longitude = longitude;
    m_latitude = latitude;
    m_altitude = altitude;
    m_timeHigh = timeHigh;
    m_timeLow = timeLow;
    m_flags = flags;
    m_speed = speed;
}

bool CNavTrackpoint::readFromStream(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    reader.readCount(m_longitude);
    reader.readCount(m_latitude);
    unsigned short value = 0;
    reader.read(value);
    m_altitude = value;
    reader.readInt(m_timeHigh);
    reader.readInt(m_timeLow);
    reader.read(m_flags);
    reader.read(value);
    m_speed = value;
    return !reader.isReadErr();
}
