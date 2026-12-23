/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGdbTileAccessor.h"

extern const CGnTraceContext traceNameElement __asm__("d_099f3c60");
extern const char s_nameInRange[] __asm__("s_099f38d8");
extern const char s_nameOutOfRange[] __asm__("s_099f3948");

bool CGdbTileAccessor::readNamedElement(unsigned index, unsigned short &element, unsigned short &name,
                                        unsigned short *count) const
{
    if (index < m_elements->m_numberOfNamedElements) {
        unsigned entry = m_elements->getNamedElement(index);
        element = entry & 0x3fff;
        name = entry >> 14 & 3;
        if (count) {
            *count = 0;
            index++;
            unsigned short text = m_elements->getElement(element)->m_nameIndex;
            while (index < m_elements->m_numberOfNamedElements) {
                unsigned next = m_elements->getNamedElement(index);
                unsigned nextElement = next & 0x3fff;
                if ((next >> 14 & 3) != name)
                    break;
                if (static_cast<unsigned short>(m_elements->getElement(nextElement)->m_nameIndex) != text)
                    break;
                index++;
                ++*count;
            }
        }
        return true;
    }
    if (index < m_elements->m_numberOfIndexEntries) {
        const SGdbTileIndexEntry *entry = m_elements->getIndexEntry(index);
        if (!entry)
            return false;
        element = entry->m_element;
        name = entry->m_name;
        if (count) {
            unsigned i = 1;
            while (index + i < m_elements->m_numberOfIndexEntries) {
                if (m_elements->getIndexEntry(index + i)->m_text != entry->m_text)
                    break;
                i++;
            }
            *count = i - 1;
        }
        return true;
    }
    GN_LIGHT_ASSERT(index < m_elements->m_numberOfNamedElements || index < m_elements->m_numberOfIndexEntries,
                    &traceNameElement, GnError, 932, s_nameInRange, (s_nameOutOfRange));
    return false;
}
