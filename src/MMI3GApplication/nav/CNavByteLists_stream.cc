/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZNK7CHBListIhEixEi=0x08085ec0 _ZN7CHBListIhE6resizeEiRKh=0x08066840 _ZN7CHBListIhE7reserveEi=0x080667d0 _ZN7CHBListIhE6appendERKh=0x08066ae0 */
#include "navStreamRecords.h"

extern template struct CHBList<unsigned char>;

bool CNavMetricSystemList::write(CNavDataBuffer &buffer) const
{
    int size = m_systems.count();
    buffer.writeCount(size);
    for (int i = 0; i < size; i++)
        buffer.writeByte(m_systems[i]);
    return true;
}

bool CNavMetricSystemList::readFromStream(const CMostPayload &payload)
{
    m_current = 1;
    m_systems.resize(0, 0);
    CHBByteReader reader(payload);
    int size = 0;
    reader.readCount(size);
    if (!reader.isReadErr() && size > 0) {
        m_systems.reserve(size);
        for (int i = 0; i < size; i++) {
            unsigned char value = 0;
            reader.read(value);
            m_systems.append(value);
        }
    }
    return !reader.isReadErr();
}

bool CNavCharacterSetList::write(CNavDataBuffer &buffer) const
{
    int size = m_sets.count();
    buffer.writeCount(size);
    for (int i = 0; i < size; i++)
        buffer.writeByte(m_sets[i]);
    return true;
}

bool CNavCharacterSetList::readFromStream(const CMostPayload &payload)
{
    m_sets.resize(0, 0);
    CHBByteReader reader(payload);
    int size = 0;
    reader.readCount(size);
    if (!reader.isReadErr() && size > 0) {
        m_sets.reserve(size);
        for (int i = 0; i < size; i++) {
            unsigned char value = 0;
            reader.read(value);
            m_sets.append(value);
        }
    }
    return !reader.isReadErr();
}
