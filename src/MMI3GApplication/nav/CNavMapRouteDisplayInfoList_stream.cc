/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI23CNavMapRouteDisplayInfoEixEi=0x08e38eec */
#include "navStreamRecords.h"

extern template struct CHBList<CNavMapRouteDisplayInfo>;

extern const CHBTraceInfo infoListReadTrace __asm__("d_09d11088");
extern const char infoReadFailed[] __asm__("s_098699d8");

CNavMapRouteDisplayInfo &CNavMapRouteDisplayInfoList::operator[](int index)
{
    if (index == m_infos.count())
        addElement(m_default);
    CNavMapRouteDisplayInfo *element;
    if (index < m_infos.count() && index >= 0 && (element = &m_infos[index]))
        return *element;
    return m_default;
}

bool CNavMapRouteDisplayInfoList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBTrace trace(&infoListReadTrace);
    int size = 0;
    clear();
    CHBByteReader reader(payload);
    reader.readCount(size);
    if (static_cast<unsigned>(size) > 4096)
        size = 0;
    for (int i = 0; i < size && ok; i++)
        ok = (*this)[i].readFromStream(payload);
    if (size != count())
        ok = false;
    if (reader.isReadErr()) {
        trace.info(infoReadFailed);
        ok = false;
    }
    return ok;
}
