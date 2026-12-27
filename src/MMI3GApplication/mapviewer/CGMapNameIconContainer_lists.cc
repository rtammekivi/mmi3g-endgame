/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI18SGMapNameIconEntryEC1Ei=0x0929c120 _ZN7CHBListI18SGMapNameIconEntryE6insertEiiPKS0_=0x0929d00c _ZN7CHBListI19SGMapNameFaceVertexEC1Ei=0x0929ffdc _ZN13CGMapNameIconC1Ev=0x0929d838 _Znwj=0x0807e738 */
#define MAPNAME_FILE "s_09a00a80"
#include "CGMapNameIconContainer.h"

struct SGMapNameFaceVertex {
    SGMapNameFaceVertex() : m_x(0), m_y(0), m_z(0) {}

    float m_x;
    float m_y;
    float m_z;
};

template <> void hbListCopy<SGMapNameIconEntry>(SGMapNameIconEntry *to, const SGMapNameIconEntry *from, int count) __asm__("FUN_0929cf84");
template CHBList<SGMapNameIconEntry>::CHBList(int capacity);
template void CHBList<SGMapNameIconEntry>::insert(int index, int count, const SGMapNameIconEntry *values);
template CHBList<SGMapNameFaceVertex>::CHBList(int capacity);

CGMapNameIcon *CGMapNameIconContainer::createIcon(const SGMapNameIconEntry &entry)
{
    CGMapNameIcon *icon = 0;
    if (m_view) {
        icon = new CGMapNameIcon;
        if (icon) {
            icon->m_type = TypeContained;
            icon->init(m_view, entry.m_position, entry.m_globalLow, entry.m_globalHigh, entry.m_element, entry.m_priority, entry.m_tile,
                       entry.m_style);
            icon->m_flag1 = 1;
        }
    } else {
        hbAssertFailed(238, mapNameFile);
    }
    return icon;
}

void CGMapNameIconContainer::addIcon(CGMapNameContext *const view, CGMapNameIcon *icon, int isPlaced)
{
    SGMapNamePoint position(&icon->m_geoPosition);
    view->toDisplay(position);
    int isFirst = 0;
    if (!m_entries.count()) {
        m_tile = icon->m_tile;
        m_element = icon->m_element;
        m_position = position;
        m_geoPosition = icon->m_geoPosition;
        if (isPlaced == 1)
            isFirst = 1;
    }
    SGMapNameIconEntry entry(icon->m_element, icon->m_tile, icon->m_geoPosition, icon->m_globalLow, icon->m_globalHigh, icon->shownPriority(),
                             icon->m_style, position - m_position, 0);
    m_entries.insert(m_entries.count(), 1, &entry);
    if (isFirst)
        projectScale(view, &m_faceScale, &m_faceAnchor.m_x, &m_faceAnchor.m_y, &m_position);
}
