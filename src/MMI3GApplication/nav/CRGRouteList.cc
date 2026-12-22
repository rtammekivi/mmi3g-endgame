/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN15CRGElementStoreC2Ev=0x08298f90 _ZN9CNavPointC1Ev=0x082c30d4 _ZN11CRGRouteIdsC1Ev=0x082972dc _ZN15CRGRouteHistoryC1Ev=0x08295e94 _ZN12CRGRouteListC1Eiii=0x08298fcc */
#include "CRGRouteList.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
int categoryOfId(unsigned int area) __asm__("FUN_08ea44f4");
int roadType(SRouteAttributes attributes) __asm__("FUN_08296f6c");
void appendId(void *target, const int *id) __asm__("FUN_082979dc");
int readStreet(int element, struct SStreetData *street) __asm__("FUN_08296278");

int CRGRouteList::find(int first, int last, unsigned int id)
{
    for (int i = first; i <= last; i++) {
        if (checkIndex(i) < 0)
            return -1;
        if (id == element(i)->m_id)
            return i;
    }
    return -1;
}

int CRGRouteList::isMotorwayLike(int index)
{
    if (!checkIndex(index)) {
        SRouteFlags *entry = flags(index);
        if (entry->m_ramp)
            return 1;
        if (entry->m_motorway)
            return 1;
    }
    return 0;
}

int CRGRouteList::isRoadFlag100(int index)
{
    if (checkIndex(index))
        return 0;
    return flags(index)->m_road100;
}

int CRGRouteList::isJoined(int first, int last)
{
    int joined = 0;
    if (first <= last) {
        do {
            if (!isJoined(first))
                return 0;
        } while (++first <= last);
        joined = 1;
    }
    return joined;
}

int CRGRouteList::isGuidanceFlag2(int index)
{
    if (checkIndex(index))
        return 0;
    return flags(index)->m_guidance2;
}

int CRGRouteList::hasRoadKind(int index)
{
    if (checkIndex(index))
        return 0;
    SRouteFlags *entry = flags(index);
    return entry->m_3 || entry->m_4 || entry->m_5;
}

int CRGRouteList::isGuidanceFlag4(int index)
{
    if (checkIndex(index))
        return 0;
    return flags(index)->m_guidance4;
}

int CRGRouteList::isRestricted(int index)
{
    if (checkIndex(index) < 0)
        return 0;
    if (element(index)->m_attributes & 0x300)
        return 1;
    SRouteFlags *entry = flags(index);
    return entry->m_guidance40 || entry->m_guidance100;
}

int CRGRouteList::isGuidanceFlag100(int index)
{
    if (checkIndex(index))
        return 0;
    return flags(index)->m_guidance100;
}

int CRGRouteList::category(int index)
{
    int category;
    if (checkIndex(index) < 0)
        category = -1;
    else
        category = categoryOfId(element(index)->m_id >> 16);
    return category;
}

SRouteAttributes CRGRouteList::attributes(int index)
{
    SRouteAttributes result;
    if (checkIndex(index) < 0) {
        SRouteAttributes none;
        memset(&none, 0, sizeof(none));
        memcpy(&result, &none, sizeof(none));
        return result;
    }
    memcpy(&result, &element(index)->m_attributes, sizeof(result));
    return result;
}

int CRGRouteList::direction(int index)
{
    if (checkIndex(index) < 0)
        return 0;
    return (element(index)->m_direction >> 6) & 0x1ff;
}

int CRGRouteList::next(int index, int limit)
{
    short steps = 0;
    while (!isSkipped(index)) {
        steps++;
        index++;
        if (steps > limit)
            break;
    }
    return index;
}

int CRGRouteList::all(ElementTest test, int first, int last)
{
    if (!test)
        return 0;
    for (; first <= last; first++) {
        if (checkIndex(first) < 0)
            return 0;
        if (!test(element(first)))
            return 0;
    }
    return 1;
}

struct SStreetData {
    int m_street;
    char m_4[240];
};

static inline int isMotorwayType(const SRouteAttributes &attributes)
{
    return attributes.m_type == 1 || attributes.m_type == 3;
}

int roadType(SRouteAttributes attributes)
{
    if (!attributes.m_type)
        return 3;
    if (isMotorwayType(attributes) || !attributes.m_type)
        return 2;
    return attributes.m_type == 5;
}

int CRGRouteList::readPosition(SNavPoint *position)
{
    if (!isValid() || !position)
        return -1;
    *position = m_position;
    return 0;
}

int CRGRouteList::readStart(SNavPoint *position)
{
    if (!isValid())
        return 0;
    *position = m_start;
    return 1;
}

int CRGRouteList::checkCount(int first, int last)
{
    if (!isValid())
        return -1;
    if (last - first <= 4087)
        return 0;
    return -1;
}

int CRGRouteList::checkFirst(int index)
{
    if (!isValid())
        return -1;
    return index - m_first + 4096 < 0 ? -1 : 0;
}

static inline int isBit4(const SRouteFlags *entry)
{
    return entry->m_4;
}

int CRGRouteList::isSpecial(int index)
{
    if (checkIndex(index))
        return 0;
    SRouteAttributes *attributes = &element(index)->m_attributeBits;
    if (attributes->m_restriction)
        return 1;
    SRouteFlags *entry = flags(index);
    int special = 0;
    if (entry->m_ramp || entry->m_motorway || entry->m_guidance2 || entry->m_guidance4 || entry->m_guidance8
        || entry->m_guidance80 || entry->m_guidance100 || isBit4(entry) || entry->m_20 || entry->m_guidance40
        || entry->m_5)
        special = 1;
    return special;
}

int CRGRouteList::isFast(int index)
{
    switch (roadType(attributes(index))) {
    case 2:
        return isInsideTown(index) != 0;
    case 1:
        return 1;
    case 3:
        return 1;
    default:
        if (!isOutsideTown(index))
            return 0;
        return 1;
    }
}

int CRGRouteList::length(int index)
{
    int start;
    if (index > 0) {
        if (checkIndex(index - 1) < 0)
            return 0;
        start = element(index - 1)->m_distance;
    } else {
        start = m_length;
    }
    if (checkIndex(index) < 0)
        return m_complete ? start : 0;
    return start - element(index)->m_distance;
}

void CRGRouteList::copyIds(int first, int last, void *target)
{
    if (first < 0)
        first = 0;
    if (last >= count())
        last = count() - 1;
    for (int i = first; i <= last; i++) {
        int id = elementId(i);
        appendId(target, &id);
    }
}

CRGRouteList::CRGRouteList(int first, int second, int third)
    : m_14004(0), m_first(0), m_complete(0), m_14010(0), m_14014(0), m_14024(0), m_14034(0), m_length(0),
      m_1403c(0), m_14040(0), m_14044(0),      m_14048(first), m_1404c(second), m_14050(third), m_1409c(0)
{
}
