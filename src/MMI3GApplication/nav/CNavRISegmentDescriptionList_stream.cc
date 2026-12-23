/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI24CNavRISegmentDescriptionEixEi=0x08e375bc _ZNK7CHBListI24CNavRISegmentDescriptionEixEi=0x08e374e4 */
#include "navStreamRecords.h"

extern template struct CHBList<CNavRISegmentDescription>;

extern const CHBTraceInfo segmentListReadTrace __asm__("d_09d11070");
extern const char segmentReadFailed[] __asm__("s_098697a8");

const CNavRISegmentDescription &CNavRISegmentDescriptionList::at(int index) const
{
    const CNavRISegmentDescription *element;
    if (index < m_descriptions.count() && index >= 0 && (element = &m_descriptions[index]))
        return *element;
    return m_default;
}

bool CNavRISegmentDescriptionList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    int size = count();
    buffer.writeCount(size);
    for (int i = 0; i < size && ok; i++)
        ok = at(i).write(buffer);
    return ok;
}

CNavRISegmentDescription &CNavRISegmentDescriptionList::operator[](int index)
{
    if (index == m_descriptions.count())
        addElement(m_default);
    CNavRISegmentDescription *element;
    if (index < m_descriptions.count() && index >= 0 && (element = &m_descriptions[index]))
        return *element;
    return m_default;
}

bool CNavRISegmentDescriptionList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBTrace trace(&segmentListReadTrace);
    CHBByteReader reader(payload);
    int size = 0;
    clear();
    reader.readCount(size);
    if (static_cast<unsigned>(size) > 4096)
        size = 0;
    for (int i = 0; i < size && ok; i++)
        ok = (*this)[i].readFromStream(payload);
    if (size != count())
        ok = false;
    if (reader.isReadErr()) {
        trace.info(segmentReadFailed);
        ok = false;
    }
    return ok;
}
