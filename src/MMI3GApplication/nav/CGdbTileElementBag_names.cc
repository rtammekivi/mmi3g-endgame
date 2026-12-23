/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGHeapLockC1EP11CGHeapMutex=0x080b8bb8 _ZN10CGHeapLockD1Ev=0x080b8b88 _ZN17CGdbSectionReaderC1Ev=0x0924f204 strchr=0x0804ce00 qsort=0x08049718 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbTile.h"

extern "C" char *strchr(const char *text, int character);
extern "C" void qsort(void *data, unsigned count, unsigned size, int (*compare)(const void *, const void *));

struct SGdbBagSection;

struct SGdbBagElement {
    int isNamed() const { return m_nameIndex != -1; }
    unsigned short nameIndex() const { return m_nameIndex; }
    const char *name(const CGdbBagContent *content) const __asm__("FUN_0924f6ec");

    char m_kind;
    char m_1[13];
    short m_nameIndex;
    unsigned char m_nameCount;
    unsigned char m_priority;
    short m_18;
    int m_20[7];
};

struct SGdbBagNaming {
    unsigned short m_element;
    unsigned short m_language;
    unsigned short m_priority;
    char m_6;
    char m_kind;
    unsigned char m_next;
    char m_9[3];
};

class CGdbSectionReader {
public:
    CGdbSectionReader();
    void open(const char *data) __asm__("FUN_0924f248");
    int next() __asm__("FUN_0924f284");
    unsigned short priority() const { return m_priority; }
    short nameIndex() const { return m_nameIndex; }
    unsigned short language() const { return m_language; }
    char kind() const { return m_kind; }
    unsigned element() const { return m_element; }

private:
    friend class CGdbTileElementBag;

    int m_0[3];
    unsigned short m_count;
    short m_14;
    unsigned short m_priority;
    short m_nameIndex;
    int m_20;
    unsigned short m_language;
    char m_26;
    char m_kind;
    unsigned short m_element;
};

inline SGdbBagNaming &namingAt(SGdbBagNaming *namings, unsigned index)
{
    return namings[index];
}

extern CGHeapMutex sortMutex __asm__("d_09d0af84");
extern const CGdbBagContent *sortedBag __asm__("d_09d0af80");
extern int gdbLanguageCount __asm__("d_09a5a6e4");
extern const CGTraceInfo namesInfo __asm__("d_0981d2c0");
extern const char elementsCondition[] __asm__("s_0981c850");
extern const char elementsText[] __asm__("s_0981c860");
extern const char elementCondition[] __asm__("s_0981c8b4");
extern const char elementText[] __asm__("s_0981c88c");
extern const char namingCondition[] __asm__("s_0981c904");
extern const char namingText[] __asm__("s_0981c8e8");
extern const char sortedCondition[] __asm__("s_0981c950");
extern const char sortedText[] __asm__("s_0981c938");

const char *sectionEnd(const SGdbBagSection *section) __asm__("FUN_08caac34");
int additionalNameCount(int count) __asm__("FUN_08cab054");
int compareNameReferences(const void *first, const void *second) __asm__("FUN_08cabc1c");

void CGdbTileElementBag::createNames(const CGHeapReference &reference)
{
    const CGTraceInfo *const info = &namesInfo;
    CGTraceScope scope(info);
    SGdbBagElement *elements = m_content.elements();
    unsigned short *names = m_content.names();
    if (!elements) {
        CGCHECK(2, info, 440, elementsCondition, (elementsText));
    }
    if (!elements || !reference.isUsed())
        return;
    if (!m_content.m_isIncomplete) {
        expandStrings(reference);
        const char *section = sectionEnd(reinterpret_cast<const SGdbBagSection *>(reinterpret_cast<CGdbTile *>(reference.get())->content()));
        if (section) {
            SGdbBagNaming *namings = m_content.namings();
            CGdbSectionReader reader;
            unsigned short count = 0;
            reader.open(section);
            while (reader.next()) {
                if (count < m_content.getNumberOfNamings()) {
                    if (reader.m_element < m_content.m_count) {
                        SGdbBagElement &element = m_content.getElement(reader.element());
                        SGdbBagNaming &naming = namingAt(namings, count);
                        naming.m_element = reader.element();
                        naming.m_language = reader.language();
                        naming.m_priority = reader.priority();
                        naming.m_kind = reader.kind();
                        naming.m_next = 0;
                        if (element.nameIndex() == 0xffff) {
                            element.m_nameIndex = reader.nameIndex();
                            element.m_nameCount = 1;
                            if (reader.priority() < 255)
                                element.m_priority = reader.priority();
                            else
                                element.m_priority = 255;
                        } else {
                            naming.m_next = element.m_nameCount;
                            element.m_nameCount++;
                        }
                    } else {
                        CGCHECK(2, &namesInfo, 493, elementCondition, (elementText));
                    }
                } else {
                    CGCHECK(2, &namesInfo, 498, namingCondition, (namingText));
                }
                count++;
            }
        } else {
            if (!names)
                return;
            unsigned short count = 0;
            unsigned capacity = m_content.getNumberOfElements();
            for (unsigned i = 0; i < m_content.getNumberOfElements(); i++) {
                const SGdbBagElement &element = m_content.getElement(i);
                if (element.isNamed()) {
                    int parts = 1;
                    if (element.m_kind == 1 && gdbLanguageCount > 1) {
                        capacity += additionalNameCount(1);
                        const char *name = element.name(&m_content);
                        while (name) {
                            name = strchr(name, '~');
                            if (!name)
                                break;
                            name++;
                            parts++;
                        }
                    }
                    unsigned short part = i;
                    for (int j = 0; j < parts && count < capacity; j++) {
                        names[count] = part;
                        count++;
                        part += 0x4000;
                    }
                }
            }
            m_content.m_namedCount = count;
            if (count) {
                CGHeapLock lock(&sortMutex);
                const CGdbBagContent *previousBag = sortedBag;
                if (previousBag)
                    CGCHECK(2, &namesInfo, 550, sortedCondition, (sortedText));
                sortedBag = &m_content;
                qsort(names, (unsigned short)m_content.m_namedCount, 2, compareNameReferences);
                sortedBag = previousBag;
            }
        }
        m_content.m_isIncomplete = 1;
    }
}
