/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "CRGRouteList.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
int categoryOfId(unsigned int area) __asm__("FUN_08ea44f4");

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
    return flags(index)->m_kind != 0;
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
