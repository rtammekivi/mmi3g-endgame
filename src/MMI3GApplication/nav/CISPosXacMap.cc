/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosPathC1Ev=0x08ee9cfc */
#include "CISPosPath.h"

void *allocate(unsigned size) __asm__("FUN_0807e760");
int readLink(int vid, int isForward, SXacLink *link) __asm__("FUN_082731d4");
int findFirstLink(int *search, SXacLink *link, const CISPosGeo *minimum, const CISPosGeo *maximum) __asm__("FUN_08272044");
int findNextLink(int *search, SXacLink *link) __asm__("FUN_08271dbc");

IPath *CISPosXacMap::getFirst(CISPosXY minimum, CISPosXY maximum)
{
    CISPosGeo first = fromMap(minimum);
    CISPosGeo last = fromMap(maximum);
    int y = first.m_y;
    first.m_y = last.m_y;
    last.m_y = y;
    SXacLink link;
    if (!findFirstLink(m_search, &link, &first, &last)) {
        void *memory = allocate(sizeof(CISPosPath));
        if (!memory)
            return 0;
        CISPosPath *path = new (memory) CISPosPath;
        if (!readLink(link.m_road.m_vid, link.m_road.m_isForward, path->getLink())) {
            path->updateTwid();
            return path;
        }
        delete path;
    }
    return 0;
}

IPath *CISPosXacMap::getNext()
{
    SXacLink link;
    if (!findNextLink(m_search, &link)) {
        void *memory = allocate(sizeof(CISPosPath));
        if (!memory)
            return 0;
        CISPosPath *path = new (memory) CISPosPath;
        if (!readLink(link.m_road.m_vid, link.m_road.m_isForward, path->getLink())) {
            path->updateTwid();
            return path;
        }
        delete path;
    }
    return 0;
}

IPath *CISPosXacMap::getPath(int vid, int isReverse)
{
    void *memory = allocate(sizeof(CISPosPath));
    if (!memory)
        return 0;
    CISPosPath *path = new (memory) CISPosPath;
    if (!readLink(vid, isReverse == 0, path->getLink())) {
        path->updateTwid();
        return path;
    }
    delete path;
    return 0;
}
