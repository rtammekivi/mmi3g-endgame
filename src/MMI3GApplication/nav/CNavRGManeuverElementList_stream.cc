/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN21CNavRGManeuverElementC1Ev=0x08e385a0 _ZN21CNavRGManeuverElementD1Ev=0x08e385c4 _ZTV21CNavRGManeuverElement=0x09869958 _ZNK7CHBListI21CNavRGManeuverElementEixEi=0x08e37ea0 */
#include "navStreamRecords.h"

extern template struct CHBList<CNavRGManeuverElement>;

extern const CHBTraceInfo maneuverListReadTrace __asm__("d_09d1107c");
extern const char addElementFailed[] __asm__("s_0986988c");
extern const char elementReadFailed[] __asm__("s_098698d8");

bool CNavRGManeuverElementList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    int size = count();
    if (size < 0)
        size = 0;
    buffer.writeByte(m_kind);
    buffer.writeByte(m_size);
    buffer.writeCount(size);
    if (size > 0) {
        for (int i = 0; i < size && ok; i++)
            ok = m_elements[i].write(buffer);
    }
    return ok;
}

const CNavRGManeuverElement &CNavRGManeuverElementList::at(int index) const
{
    if (index >= m_elements.count() || index < 0)
        return m_default;
    return m_elements[index];
}

bool CNavRGManeuverElementList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBTrace trace(&maneuverListReadTrace);
    int count = 0;
    CHBByteReader reader(payload);
    reader.read(m_kind);
    reader.read(m_size);
    reader.readCount(count);
    if (count == 0)
        count = m_size;
    clear();
    if (count > 0) {
        {
            CNavRGManeuverElement element;
            int size = count;
            for (int i = 0; i < size && ok; i++) {
                ok = element.readFromStream(payload);
                if (ok && !addElement(element))
                    trace.info(addElementFailed);
            }
        }
        if (!ok)
            trace.info(elementReadFailed);
    }
    return true;
}

CNavRGManeuverElement::CNavRGManeuverElement() : m_type(0), m_direction(0), m_distance(0)
{
}

void CNavRGManeuverElement::set(int type, unsigned char direction, unsigned char distance)
{
    m_type = type;
    m_direction = direction;
    m_distance = distance;
}

bool CNavRGManeuverElement::write(CNavDataBuffer &buffer) const
{
    CHBString text;
    buffer.writeByte(m_type);
    buffer.writeByte(m_direction);
    buffer.writeByte(m_distance);
    return true;
}
