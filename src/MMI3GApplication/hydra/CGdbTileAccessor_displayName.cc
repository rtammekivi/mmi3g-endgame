/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: strchr=0x0804ce00 */
#include "CGdbSectionReader.h"
#include "CGdbTileAccessor.h"

char *findCharacter(const char *text, int character) __asm__("strchr");

extern const CGnTraceContext traceDisplayName __asm__("d_099f3c84");
extern const CGnTraceContext traceFirstText __asm__("d_099f3c90");
extern const CGnTraceContext traceSecondByte __asm__("d_099f3c9c");
extern const CGnTraceContext traceThirdByte __asm__("d_099f3ca8");
extern const CGnTraceContext traceText __asm__("d_099f3cb4");
extern const CGnTraceContext traceDisplayIndex __asm__("d_099f3cc0");
extern const char s_bufferGiven[] __asm__("s_099f3a30");
extern const char s_bufferMissing[] __asm__("s_099f3a50");
extern const char s_text[] __asm__("s_099f39b0");
extern const char s_invalidText[] __asm__("s_099f3a70");
extern const char s_secondInRange[] __asm__("s_099f3a88");
extern const char s_invalidSequence[] __asm__("s_099f3aa0");
extern const char s_thirdInRange[] __asm__("s_099f3ab8");
extern const char s_unsupportedSequence[] __asm__("s_099f3af4");
extern const char s_elementInRange[] __asm__("s_099f3644");
extern const char s_invalidIndex[] __asm__("s_099f3880");

enum { FirstStringIndex = 0x3ff40000, NoString = 0xffff, NoNameType = -1 };

struct SGdbNameTypeTarget {
    unsigned short &operator*() const { return *m_type; }

    unsigned short *m_type;
};

inline int isNamePart(const char *text)
{
    return *text && *text != NameEnd;
}

inline int isFilled(unsigned length)
{
    return length != 0;
}

unsigned CGdbTileAccessor::readDisplayName(unsigned elementIndex, unsigned short nameIndex, SGdbNameOptions options,
                                           unsigned size, char *name, unsigned short *const type, char *language) const
{
    SGdbNameTypeTarget target = {type};
    *target = 0;
    if (language)
        *language = 0;
    if ((!size || !name) + 0) {
        GN_LIGHT_ASSERT(false, &traceDisplayName, GnWarning, 993, s_bufferGiven, (s_bufferMissing));
        return 0;
    }
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        if (element->m_nameIndex == -1)
            return 0;
        const char *text = 0;
        if (m_elements->m_numberOfNamedElements || !m_elements->m_numberOfIndexEntries) {
            text = m_elements->getString(element->getStringIndex() + FirstStringIndex);
            if (!text) {
                GN_LIGHT_ASSERT(false, &traceFirstText, GnError, 1008, s_text, (s_invalidText));
                return 0;
            }
            while (nameIndex) {
                nameIndex--;
                const char *end = findCharacter(text, NameEnd);
                if (!end)
                    return 0;
                text = end + 1;
            }
            if (options.isTypeRead()) {
                if (*text) {
                    if (m_tile->isUnicode()) {
                        const char *next = text + 1;
                        unsigned short character = static_cast<unsigned char>(*text);
                        if (character > 191) {
                            unsigned char second = *next++;
                            if ((character & 0xe0) == 0xc0) {
                                GN_LIGHT_ASSERT(second >= 0x80 && second < 0xc0, &traceSecondByte, GnError, 1035,
                                                s_secondInRange, (s_invalidSequence));
                                character = (character & 63) << 6 | (second & 63);
                            } else {
                                unsigned char third = *next++;
                                GN_LIGHT_ASSERT((character & 0xf0) == 0xe0 && (third >= 0x80 && third < 0xc0),
                                                &traceThirdByte, GnError, 1041, s_thirdInRange,
                                                (s_unsupportedSequence));
                                character = (character & 63) << 12 | (second & 63) << 6 | (third & 63);
                            }
                        }
                        if (next[0] == '\xc2' && next[1] == '\xa7') {
                            *target = character;
                            text = next + 2;
                        }
                    } else {
                        if (text[1] == '\xa7') {
                            *target = text[0];
                            text += 2;
                        } else if (text[1] && text[2] == '\xa7') {
                            *target = text[0] << 8 | text[1];
                            text += 3;
                        }
                    }
                }
            }
        } else {
            unsigned short string = NoString;
            if (nameIndex == 0 && (element->m_nameType != NoNameType || options.isAccentKept())) {
                string = element->m_nameIndex;
                *target = static_cast<unsigned char>(element->m_nameType);
            } else {
                unsigned short numberOfEntries = m_elements->m_numberOfIndexEntries;
                for (unsigned short i = 0; i < numberOfEntries; i++) {
                    const SGdbTileIndexEntry *entry = m_elements->getIndexEntry(i);
                    if (entry && entry->m_element == elementIndex) {
                        if (!nameIndex) {
                            unsigned dataSize;
                            CGdbSectionReader::readHeader(sectionEnd(m_tile), entry->m_text, string, dataSize);
                            *target = entry->m_nameKind;
                            break;
                        }
                        nameIndex--;
                    }
                }
            }
            if (string != NoString)
                text = m_elements->getString(string + FirstStringIndex);
            if (!text) {
                GN_LIGHT_ASSERT(false, &traceText, GnError, 1108, s_text, (s_invalidText));
                return 0;
            }
        }
        selectNameLanguage(options, text, language);
        unsigned length = 0;
        while (isNamePart(text) && *text != LanguageMark && length + 1 < size)
            name[length++] = *text++;
        name[length] = 0;
        if (options.isUnaccented() & isFilled(length)) {
            unaccentName(name, m_tile->isUnicode());
            length -= name[length - 1] == 0;
        }
        return length;
    }
    GN_LIGHT_ASSERT(false, &traceDisplayIndex, GnError, 1137, s_elementInRange, (s_invalidIndex));
    return 0;
}
