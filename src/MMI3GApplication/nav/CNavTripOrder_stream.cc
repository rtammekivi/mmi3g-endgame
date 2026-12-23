/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZNK7CHBListItEixEi=0x080860a8 _ZN7CHBListItE6resizeEiRKt=0x0806b6c8 _ZN7CHBListItE7reserveEi=0x08062744 _ZN7CHBListItE6appendERKt=0x08064768 */
#include "navStreamRecords.h"

extern template struct CHBList<unsigned short>;

bool CNavTripOrder::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    int size = m_order.count();
    if (size > 0) {
        if (size > MAXIMUM)
            size = MAXIMUM;
        buffer.writeCount(size);
        for (int i = 0; i < size && ok; i++)
            buffer.writeShort(m_order[i]);
    } else {
        buffer.writeCount(0);
        ok = false;
    }
    return ok;
}

bool CNavTripOrder::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBByteReader reader(payload);
    m_order.resize(0, 0);
    int size = 0;
    reader.readCount(size);
    if (size >= 0) {
        if (size > MAXIMUM)
            size = MAXIMUM;
        m_order.reserve(size);
        unsigned short value = 0;
        for (int i = 0; i < size; i++) {
            reader.read(value);
            m_order.append(value);
        }
        size = m_order.count();
    } else {
        ok = false;
    }
    if (reader.isReadErr())
        ok = false;
    return ok;
}
