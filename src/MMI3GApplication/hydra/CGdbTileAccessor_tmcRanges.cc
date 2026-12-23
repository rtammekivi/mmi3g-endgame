/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CGdbTmcRangeReaderC1Ev=0x09252224 _ZN18CGdbTmcRangeReaderD1Ev=0x09252280 */
#include "CGdbTileAccessor.h"

extern const CGnTraceContext traceTmcRanges __asm__("d_099f3c54");
extern const char s_rangesGiven[] __asm__("s_099f3854");
extern const char s_invalidRanges[] __asm__("s_099f3870");
extern const char s_elementInRange[] __asm__("s_099f3644");
extern const char s_invalidIndex[] __asm__("s_099f3880");

class CGdbTmcRangeReader {
public:
    CGdbTmcRangeReader();
    ~CGdbTmcRangeReader();
    void open(const char *data) __asm__("FUN_09252434");
    void next() __asm__("FUN_09252490");
    CGdbElementType get(int index) const __asm__("FUN_092526a0");

    int m_0;
    int m_isValid;
    int m_8[11];
    int m_52[2];
    int m_60;
    int m_64[30];
    int m_count;
};

unsigned short CGdbTileAccessor::readTmcRanges(unsigned elementIndex, unsigned short first, unsigned short size,
                                               SGdbTmcRange *ranges) const
{
    CGnTraceScope trace(&traceTmcRanges);
    unsigned short count = 0;
    if ((!size || !ranges) + 0) {
        GN_ASSERT(&traceTmcRanges, GnError, 665, s_rangesGiven, (s_invalidRanges));
    } else if (elementIndex >= m_numberOfElements) {
        GN_ASSERT(&traceTmcRanges, GnError, 669, s_elementInRange, (s_invalidIndex));
    } else {
    const SGdbTileElement *element = m_elements->getElement(elementIndex);
    if (element->m_type == GdbWay && element->hasRanges() && element->m_numberOfPoints) {
        CGdbTmcRangeReader reader;
        reader.open(reinterpret_cast<const char *>(m_tile) + m_tile->m_size + m_tile->m_dataSize +
                    static_cast<unsigned short>(element->m_rangeOffset));
        unsigned short segment = 0;
        unsigned short start = 0;
        unsigned short used = 0;
        unsigned short position = 0;
        for (; (segment + 1 < element->m_numberOfPoints && count <= size) + 0; segment++) {
            reader.next();
            if (reader.m_isValid) {
                if ((position >= first + size || count >= size) + 0)
                    break;
                if (!reader.m_count) {
                    start = count;
                    used = 0;
                } else if (position + reader.m_count >= first) {
                    start = count;
                    used = 0;
                    for (unsigned short i = 0; i < static_cast<unsigned>(reader.m_count); i++) {
                        unsigned short index = position + i - first;
                        if (index < size) {
                            SGdbTmcRange &range = ranges[index];
                            range.m_type = reader.get(i);
                            range.m_first = segment;
                            range.m_last = segment + 1;
                            count++;
                            used++;
                        }
                    }
                }
                position += reader.m_count;
            } else {
                for (int i = 0; i < used; i++)
                    ranges[start + i].m_last = segment + 1;
            }
        }
    }
    }
    return count;
}
