/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
#define MAPNAME_FILE "s_099ffe4c"
#include "CGMapNameStreetSign.h"

void CGMapNameLineBase::removeSections(CGMapNameSectionFilter *filter)
{
    SGMapNameSection *section = m_sections;
    SGMapNameSection *previous = 0;
    while (section) {
        if (!filter->contains(section->m_tile)) {
            if (previous) {
                previous->m_next = section->m_next;
                operator delete(section);
                section = previous->m_next;
            } else {
                if (m_sections)
                    m_sections = m_sections->m_next;
                operator delete(section);
                section = m_sections;
            }
        } else {
            previous = section;
            section = section->m_next;
        }
    }
}

int isNearRect(int left, int top, int right, int bottom, const SGMapNamePoint &point, int radius)
{
    int isNear = 0;
    if (point.m_x >= left && point.m_x <= right && point.m_y >= top && point.m_y <= bottom) {
        isNear = 1;
    } else if (point.m_x + radius > left && point.m_x - radius < right && point.m_y + radius > top && point.m_y - radius < bottom) {
        if (point.m_y >= top && point.m_y <= bottom)
            isNear = 1;
        if (point.m_x >= left && point.m_x <= right)
            isNear = 1;
        if (!isNear) {
            radius *= radius;
            int dx = 0;
            int dy = 0;
            if (point.m_x < left)
                dx = left - point.m_x;
            if (point.m_x > right)
                dx = point.m_x - right;
            if (point.m_y < top)
                dy = top - point.m_y;
            if (point.m_y > bottom)
                dy = point.m_y - bottom;
            isNear = (unsigned)radius > (unsigned)(dx * dx + dy * dy);
        }
    }
    return isNear;
}
