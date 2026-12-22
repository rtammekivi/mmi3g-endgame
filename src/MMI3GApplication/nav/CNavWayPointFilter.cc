/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN18CNavWayPointFilterD1Ev=0x08e30ab0 _ZTV18CNavWayPointFilter=0x09868aac memcpy=0x08049910 */
#include "CNavWayPointFilter.h"

extern const char sourceFile[] __asm__("s_09868ac8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

static inline int isAtLeast(int value, int limit)
{
    return !(value < limit);
}

static inline int isPartial(int id, int stored, int count)
{
    return (id != CNavWayPointFilter::IDS) & (stored != count);
}

static inline int isInside(int id, int stored, int count)
{
    return (id < CNavWayPointFilter::IDS) & (stored < count);
}

void CNavWayPointFilter::clear()
{
    m_ids = 0;
    m_other = 0;
    m_value8000 = 0;
    m_value4000 = 0;
    m_value2000 = 0;
    m_value1000 = 0;
    m_value800 = 0;
    m_value400 = 0;
    m_count = 0;
    for (int i = 0; i < VALUES; i++)
        m_values[i] = 0;
}

bool CNavWayPointFilter::setValue(unsigned id, int value)
{
    unsigned ids = m_ids;
    m_count = 0;
    bool isSet = (ids & id) != 0;
    m_ids = ids | id;
    switch (id) {
    case 0x8000:
        m_value8000 = value;
        break;
    case 0x4000:
        m_value4000 = value;
        break;
    case 0x2000:
        m_value2000 = value;
        break;
    case 0x1000:
        m_value1000 = value;
        break;
    case 0x800:
        m_value800 = value;
        break;
    case 0x400:
        m_value400 = value;
        break;
    default:
        m_other = value;
        break;
    }
    return isSet;
}

void CNavWayPointFilter::distribute()
{
    int stored = 0;
    int i = 0;
    int count = m_count;
    unsigned ids = m_ids;
    unsigned id = FIRST_ID;
    for (; isInside(i, stored, count); i++) {
        if (id & ids) {
            setValue(id, m_values[stored]);
            stored++;
            ids &= ~id;
        }
        id >>= 1;
    }
    m_count = count;
    if (isPartial(i, stored, count) || ids)
        hbAssertFailed(146, sourceFile);
}

bool CNavWayPointFilter::getValue(unsigned id, int &value) const
{
    value = 0;
    bool isSet = (m_ids & id) != 0;
    if (isSet) {
        int found = m_other;
        switch (id) {
        case 0x8000:
            found = m_value8000;
            break;
        case 0x4000:
            found = m_value4000;
            break;
        case 0x2000:
            found = m_value2000;
            break;
        case 0x1000:
            found = m_value1000;
            break;
        case 0x800:
            found = m_value800;
            break;
        case 0x400:
            found = m_value400;
            break;
        }
        value = found;
    }
    return isSet;
}

const int &CNavWayPointFilter::operator[](int index)
{
    if (m_ids && !m_count) {
        int value = 0;
        unsigned id = FIRST_ID;
        int stored = 0;
        for (int i = 0; !isAtLeast(stored, VALUES) && i < IDS; i++) {
            if (id & m_ids) {
                getValue(id, value);
                m_values[stored++] = value;
            }
            id >>= 1;
        }
        m_count = stored;
    }
    if (index < 0 || index >= m_count)
        return m_other;
    return m_values[index];
}

int CNavWayPointFilter::valueAt(int index) const
{
    int result = m_other;
    if (m_ids && !m_count) {
        int value = 0;
        unsigned id = FIRST_ID;
        int stored = 0;
        for (int i = 0; !isAtLeast(stored, VALUES) && i < IDS; i++) {
            if (id & m_ids) {
                getValue(id, value);
                if (stored == index) {
                    result = value;
                    break;
                }
                stored++;
            }
            id >>= 1;
        }
    }
    return result;
}

bool CNavWayPointFilter::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBByteReader reader(payload);
    clear();
    unsigned short ids = 0;
    reader.read(ids);
    m_ids = ids;
    int count;
    reader.readCount(count);
    if (count < 0) {
        count = 0;
        ok = false;
    }
    if (!isAtLeast(VALUES, count))
        count = VALUES;
    int value = 0;
    for (int i = 0; i < count; i++) {
        reader.readInt(value);
        m_values[i] = value;
    }
    if (reader.isReadErr())
        ok = false;
    else if (ok) {
        m_count = count;
        distribute();
    }
    return ok;
}

bool CNavWayPointFilter::store(CNavDataBuffer &buffer)
{
    bool ok = true;
    buffer.writeShort(m_ids);
    (*this)[0];
    buffer.writeCount(m_count);
    for (int i = 0; i < m_count; i++)
        buffer.writeInt(m_values[i]);
    if (m_ids) {
        if (m_count == 0)
            ok = false;
    }
    return ok;
}

bool CNavWayPointFilter::write(CNavDataBuffer &buffer) const
{
    CNavWayPointFilter filter(*this);
    return filter.store(buffer);
}
