/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN18CGdbElementAddressD1Ev=0x09250d14 _ZN15CGdbElementTextD1Ev=0x09252280 _ZN19CGdbElementIteratorC1ERK15CGHeapReference=0x08cb4b04 __sdivsi3_i4=0x08048e3c _ZN12CGHeapObjectC2EiP12CGHeapHandle=0x080b6a3c _ZN14CGdbBagContentC1Ei=0x0924ffd0 _ZTV18CGdbTileElementBag=0x0981c5a4 _ZN18CGdbTileElementBagC1ERK15CGHeapReferencetit=0x08caacc4 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbDatabase.h"
#include "CGdbTile.h"

class CGdbElementAddress {
public:
    ~CGdbElementAddress();

private:
    int m_0[36];
};

class CGdbElementText {
public:
    ~CGdbElementText();

private:
    int m_0[50];
};

class CGdbElementIterator {
public:
    CGdbElementIterator(const CGHeapReference &tile);
    void start() __asm__("FUN_08cb3e70");
    int next() __asm__("FUN_08cb3f90");
    int isNamed() const { return m_kind == 1; }

private:
    int m_0[2];
    char m_kind;
    int m_12[19];
    CGHeapReference m_tile;
    int m_92[131];
    CGdbElementAddress m_address;
    CGdbElementText m_text;
};

extern const CGTraceInfo createInfo __asm__("d_0981d290");
extern const char tileCondition[] __asm__("s_0981c718");
extern const char tileText[] __asm__("s_0981c720");
extern int gdbLanguageCount __asm__("d_09a5a6e4");

CGdbTileElementBag::CGdbTileElementBag(const CGHeapReference &tile, unsigned short count, int hasSections, unsigned short sectionCount)
    : CGHeapObject(26, 0), m_content(count), m_userLockCounter(0)
{
    CGTraceScope scope(&createInfo);
    if (!tile.isUsed())
        CGCHECK(2, &createInfo, 48, tileCondition, (tileText));
    CGTraceMark mark;
    m_content.m_namedCount = 0;
    int names = 0;
    if (!hasSections && gdbLanguageCount > 1) {
        CGdbElementIterator iterator(tile);
        iterator.start();
        while (iterator.next())
            names += iterator.isNamed();
    }
    char *elements = reinterpret_cast<char *>(this + 1);
    m_content.setElements(elements);
    char *strings = elements + CGdbBagContent::elementsSize(m_content.m_count);
    m_content.setStrings(strings);
    if (hasSections) {
        int stringsEnd = reinterpret_cast<int>(strings + m_content.m_count * 2);
        int sections = stringsEnd + (-stringsEnd & 3);
        m_content.setSections(reinterpret_cast<char *>(sections), sectionCount);
        m_content.setEnd(reinterpret_cast<char *>(sections + sectionCount * 12));
    } else {
        char *additionalNames = strings + m_content.m_count * 2;
        m_content.setAdditionalNames(additionalNames);
        if (gdbLanguageCount > 1) {
            char *end = additionalNames + (m_content.m_count * 2 + names * (gdbLanguageCount * 2 - 2));
            m_content.setEnd(end);
            int alignment = 4;
            int rest = reinterpret_cast<int>(end) % alignment;
            if (rest)
                m_content.setEnd(end + (alignment - rest));
        } else {
            m_content.setEnd(additionalNames + m_content.m_count * 2);
        }
    }
    m_content.setText(0);
    m_content.m_texts.m_databaseTextOffset = reinterpret_cast<CGdbTile *>(tile.get())->database()->text() - reinterpret_cast<char *>(&m_content);
    setBroken();
}
