/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNavLinkNumberC1Ev=0x08e34614 _ZN14CNavLinkNumberD1Ev=0x08e34638 _ZNK7CHBListI14CNavLinkNumberEixEi=0x08e34154 _ZN7CHBListI14CNavLinkNumberE5clearEv=0x08e2b5e4 _ZN7CHBListI14CNavLinkNumberE6appendERKS0_=0x08e34440 */
#include "navStreamRecords.h"

extern template struct CHBList<CNavLinkNumber>;

extern const CHBTraceInfo linkNumberListWriteTrace __asm__("d_09d10fc4");
extern const CHBTraceInfo linkNumberListReadTrace __asm__("d_09d10fd0");

void clearLinkNumbers(CHBList<CNavLinkNumber> *numbers) __asm__("FUN_08e2b5e4");

bool CNavLinkNumberList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    CHBTrace trace(&linkNumberListWriteTrace);
    int size = m_numbers.count();
    if (size < 0)
        size = 0;
    buffer.writeCount(size);
    if (size > 0) {
        for (int i = 0; i < size && ok; i++)
            ok = m_numbers[i].write(buffer);
    }
    return ok;
}

const CNavLinkNumber &CNavLinkNumberList::at(int index) const
{
    if (index >= m_numbers.count() || index < 0)
        return m_default;
    return m_numbers[index];
}

bool CNavLinkNumberList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBTrace trace(&linkNumberListReadTrace);
    clearLinkNumbers(&m_numbers);
    CHBByteReader reader(payload);
    int count = 0;
    reader.readCount(count);
    if (count > 0) {
        CNavLinkNumber number;
        for (int i = 0; i < count && ok; i++) {
            ok = number.readFromStream(payload);
            if (ok)
                m_numbers.append(number);
        }
    }
    if (reader.isReadErr())
        ok = false;
    return ok;
}
