/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"
#include "gdbCheck.h"

struct SGdbNamedElement {
    int m_0[12];
};

class CGdbNamedBag {
public:
    const SGdbNamedElement *elements() const { return reinterpret_cast<const SGdbNamedElement *>(reinterpret_cast<const char *>(this) + m_elementOffset); }
    unsigned getNumberOfElements() const { return m_numberOfElements; }
    int compareNames(const SGdbNamedElement *element, int name, const CGdbNamedBag *otherBag, const SGdbNamedElement *otherElement, int otherName) const __asm__("FUN_0924f878");

private:
    short m_0[3];
    unsigned short m_numberOfElements;
    int m_8[21];
    unsigned short m_elementOffset;
};

extern const CGdbNamedBag *qsortBag __asm__("d_09d0af80");
extern const CGTraceInfo firstInfo __asm__("d_0981d2d8");
extern const CGTraceInfo secondInfo __asm__("d_0981d2e4");
extern const char firstCondition[] __asm__("s_0981ccdc");
extern const char secondCondition[] __asm__("s_0981cd24");
extern const char indexText[] __asm__("s_0981cd0c");

int compareNameReferences(const unsigned short *first, const unsigned short *second) __asm__("FUN_08cabc1c");

int compareNameReferences(const unsigned short *first, const unsigned short *second)
{
    const SGdbNamedElement *elements = qsortBag->elements();
    unsigned short eleIndex1 = *first & 0x3fff;
    unsigned short name1 = *first >> 14;
    unsigned short eleIndex2 = *second & 0x3fff;
    unsigned short name2 = *second >> 14;
    GDB_CHECK(eleIndex1 < qsortBag->getNumberOfElements(), &firstInfo, 804, firstCondition, (indexText));
    GDB_CHECK(eleIndex2 < qsortBag->getNumberOfElements(), &secondInfo, 805, secondCondition, (indexText));
    return qsortBag->compareNames(&elements[eleIndex1], name1, qsortBag, &elements[eleIndex2], name2);
}
