/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGdbSectionReader.h"
#include "CGdbTileAccessor.h"

extern const CGnTraceContext traceNamingItem __asm__("d_099f3ccc");
extern const char s_namingItemInRange[] __asm__("s_099f3b48");
extern const char s_nameOutOfRange[] __asm__("s_099f3948");

enum { NoNamedElement = 4095 };

inline int isNameText(char character)
{
    return character && character != LanguageMark;
}

bool CGdbTileAccessor::readNamingItem(unsigned index, SGdbNameOptions options, unsigned size, char *name,
                                      SGdbNamingItem &item) const
{
    const SGdbTileIndexEntry *entry = m_elements->getIndexEntry(index);
    if (entry) {
        item.m_element = entry->m_element;
        item.m_nameKind = entry->m_nameKind;
        item.m_minimumScale = m_elements->getScale(entry->m_minimumScale);
        item.m_maximumScale = m_elements->getScale(entry->m_maximumScale);
        item.m_language[0] = 0;
        unsigned short string;
        CGdbSectionReader::readHeader(sectionEnd(m_tile), entry->m_text, string, item.m_size);
        unsigned count = 1;
        while (index + count < m_elements->m_numberOfIndexEntries) {
            if (m_elements->getIndexEntry(index + count)->m_text != entry->m_text)
                break;
            count++;
        }
        item.m_count = count - 1;
        if ((name && size) + 0) {
            size--;
            const char *text = m_elements->getString(string + 0x3ff40000);
            char *target = name;
            selectNameLanguage(options, text, item.m_language);
            while (isNameText(*text) && size) {
                *target++ = *text++;
                size--;
            }
            *target = 0;
            if (options.isUnaccented())
                unaccentName(name, m_tile->m_isUnicode != 0);
        }
        return true;
    }
    if (index < m_elements->m_numberOfNamedElements) {
        unsigned short nameIndex;
        if (!getNamedElement(index, item.m_element, nameIndex, &item.m_count))
            return false;
        int isFound = getDisplayName(item.m_element, nameIndex, reinterpret_cast<void *>(options.m_value & ~1), size, name,
                                      &item.m_nameKind, reinterpret_cast<bool *>(item.m_language));
        item.m_minimumScale = 0;
        item.m_maximumScale = 0;
        item.m_size = 0;
        return isFound != 0;
    }
    GN_LIGHT_ASSERT(false, &traceNamingItem, GnError, 839, s_namingItemInRange, (s_nameOutOfRange));
    if ((name && size) + 0)
        *name = 0;
    item.m_element = NoNamedElement;
    item.m_nameKind = 0;
    item.m_minimumScale = 0;
    item.m_maximumScale = 0;
    item.m_size = 0;
    item.m_language[0] = 0;
    item.m_count = 0;
    return false;
}
