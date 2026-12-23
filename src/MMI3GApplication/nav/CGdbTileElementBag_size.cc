/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN18CGdbElementAddressD1Ev=0x09250d14 _ZN15CGdbElementTextD1Ev=0x09252280 _ZN19CGdbElementIteratorC1ERK15CGHeapReference=0x08cb4b04 _ZN17CGdbSectionReaderC1Ev=0x0924f204 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbTile.h"

struct SGdbBagSection;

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

class CGdbSectionReader {
public:
    CGdbSectionReader();
    void open(const char *data) __asm__("FUN_0924f248");
    unsigned short count() const { return m_count; }

private:
    int m_0[3];
    unsigned short m_count;
    int m_16[4];
};

extern const CGTraceInfo sizeInfo __asm__("d_0981d2a8");
extern int gdbLanguageCount __asm__("d_09a5a6e4");

const char *sectionEnd(const SGdbBagSection *section) __asm__("FUN_08caac34");
int additionalNameCount(int count) __asm__("FUN_08cab054");
int bagSize(int count, int hasSections, const CGHeapReference &reference, unsigned short *sectionCount) __asm__("FUN_08cab064");

int bagSize(const int count, int hasSections, const CGHeapReference &reference, unsigned short *sectionCount)
{
    CGTraceScope scope(&sizeInfo);
    int size = count * 48;
    *sectionCount = 0;
    if (hasSections) {
        size += count * 2;
        size += -size & 3;
        CGdbSectionReader reader;
        reader.open(sectionEnd(reinterpret_cast<const SGdbBagSection *>(reinterpret_cast<CGdbTile *>(reference.get())->content())));
        *sectionCount = reader.count();
        size += reader.count() * 12;
    } else {
        int names;
        if (gdbLanguageCount > 1) {
            CGdbElementIterator iterator(reference);
            iterator.start();
            names = 0;
            while (iterator.next())
                names += iterator.isNamed();
            names = additionalNameCount(names);
        }
        if (gdbLanguageCount > 1)
            size += (count * 2 + names) * 2;
        else
            size += count * 4;
    }
    size += 3;
    int stringCount;
    int stringSize;
    reinterpret_cast<CGdbTile *>(reference.get())->stringSizes(&stringCount, &stringSize);
    return stringSize + stringCount * 4 + size;
}
