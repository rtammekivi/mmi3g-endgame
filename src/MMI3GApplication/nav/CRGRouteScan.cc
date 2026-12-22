/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/nav */
#include "CRGManeuver.h"

class CRGLinkClass {
public:
    CRGLinkClass(const CRGLinkClass &other);
    int m_class;
};

int roadClass(int linkClass) __asm__("FUN_08296f6c");

class CRGRouteMap {
public:
    int isLoaded() __asm__("FUN_08298308");
    int hasClass(int index) __asm__("FUN_08298924");
    CRGLinkClass linkClass(int index) __asm__("FUN_082988b8");
    int offsetOf(int index) __asm__("FUN_0829899c");
};

class CRGJunctionSearch {
public:
    CRGPair find(CRGRouteMap *map, int first, int last, int direction) __asm__("FUN_08296fc0");
};

class CRGRouteScan {
public:
    bool hasJunctionAhead(int first, int last) __asm__("FUN_0828e6f0");

private:
    CRGRouteMap *m_map;
    char m_pad4[3024 - 4];
    CRGJunctionSearch m_search;
};

bool CRGRouteScan::hasJunctionAhead(int first, int last)
{
    if (!m_map->isLoaded())
        return false;
    CRGPair junction = m_search.find(m_map, first, last, 1);
    if (junction.m_b < 0)
        return false;
    if (m_map->hasClass(junction.m_b)) {
        CRGLinkClass linkClass = m_map->linkClass(junction.m_b);
        int road = roadClass(linkClass.m_class);
        if (road != 2 && road != 3)
            return false;
    }
    if (m_map->offsetOf(junction.m_b) - m_map->offsetOf(first) > 600)
        return false;
    return true;
}
