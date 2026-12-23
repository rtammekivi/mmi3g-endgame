/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: strchr=0x0804ce00 */
#include "CGdbTileElements.h"

char *findCharacter(const char *text, int character) __asm__("strchr");

extern const int elementTypeOrder[] __asm__("d_09a5d9f4");
extern const CGnTraceContext traceFirstName __asm__("d_099f45cc");
extern const CGnTraceContext traceFirstIndex __asm__("d_099f45d8");
extern const CGnTraceContext traceSecondName __asm__("d_099f45e4");
extern const CGnTraceContext traceSecondIndex __asm__("d_099f45f0");
extern const char s_first[] __asm__("s_099f4564");
extern const char s_second[] __asm__("s_099f45a0");
extern const char s_noSeparator[] __asm__("s_099f4568");
extern const char s_firstIndex[] __asm__("s_099f4580");
extern const char s_secondIndex[] __asm__("s_099f45a4");
extern const char s_invalidIndex[] __asm__("s_099f4590");

enum { LastMainRoad = 7, FirstTown = 67, LastTown = 84, UntypedName = 0x10000, TypeMark = '\xa7' };

inline int isMinorRoad(int roadClass)
{
    return roadClass > LastMainRoad;
}

inline int isAtLeast(int value, int minimum)
{
    return value >= minimum;
}

int CGdbTileElements::compareNames(const SGdbTileElement *element, unsigned short name,
                                   const CGdbTileElements *otherElements, const SGdbTileElement *otherElement,
                                   unsigned short otherName) const
{
    int difference = elementTypeOrder[element->m_type] - elementTypeOrder[otherElement->m_type];
    if (difference)
        return difference;
    switch (element->m_type) {
    case GdbArea: {
        int classes = element->getClass() - otherElement->getClass();
        if (classes)
            return classes;
        const char *first = element->getText(this);
        return compareNameParts(first, otherElement->getText(otherElements));
    }
    case GdbWay: {
        int firstClass = element->getClass();
        int secondClass = otherElement->getClass();
        int classes = firstClass - secondClass;
        if (isMinorRoad(firstClass) || isMinorRoad(secondClass)) {
            if (classes)
                return classes;
            const char *first = element->getText(this);
            return compareNameParts(first, otherElement->getText(otherElements));
        }
        const char *first = element->getText(this);
        const char *second = otherElement->getText(otherElements);
        int firstType = UntypedName;
        int secondType = UntypedName;
        while ((name && first) + 0) {
            first = findCharacter(first, '~');
            GN_LIGHT_ASSERT(first, &traceFirstName, GnError, 327, s_first, (s_noSeparator));
            if (first) {
                first++;
                name--;
            }
        }
        GN_LIGHT_ASSERT(name == 0, &traceFirstIndex, GnError, 334, s_firstIndex, (s_invalidIndex));
        if (first && *first && first[1] == TypeMark)
            firstType = static_cast<unsigned char>(*first);
        while ((otherName && second) + 0) {
            second = findCharacter(second, '~');
            GN_LIGHT_ASSERT(second, &traceSecondName, GnError, 342, s_second, (s_noSeparator));
            if (second) {
                second++;
                otherName--;
            }
        }
        GN_LIGHT_ASSERT(otherName == 0, &traceSecondIndex, GnError, 349, s_secondIndex, (s_invalidIndex));
        if (second && *second && second[1] == TypeMark)
            secondType = static_cast<unsigned char>(*second);
        int types = firstType - secondType;
        if (types)
            return types;
        int names = compareNameParts(first, second);
        if (names)
            return names;
        return classes;
    }
    case GdbPoint: {
        int firstClass = element->getClass();
        int secondClass = otherElement->getClass();
        int classes = firstClass - secondClass;
        if (isAtLeast(firstClass, FirstTown) && firstClass <= LastTown) {
            if (isAtLeast(secondClass, FirstTown) && secondClass <= LastTown) {
                unsigned isFirstCapital = element->getPointAttributes().m_value >> 10 & 1;
                unsigned isSecondCapital = otherElement->getPointAttributes().m_value >> 10 & 1;
                if (isFirstCapital != isSecondCapital)
                    return isSecondCapital - isFirstCapital;
            } else {
                return -1;
            }
        } else if (isAtLeast(secondClass, FirstTown) && secondClass <= LastTown) {
            return 1;
        }
        if (classes)
            return classes;
        const char *first = element->getText(this);
        return compareNameParts(first, otherElement->getText(otherElements));
    }
    }
    return 0;
}
