/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGIZManeuverArrayC1Ev=0x08d565ec */
#include "CGMapViewImpl.h"
#include "CGIZManeuverArray.h"

class CHBByteArray {
    int m_data[2];
};

struct CHBMessageEvent {
    int m_reserved[7];
    unsigned m_type;
};

struct SManeuverSource {
    char m_reserved[544];
    CHBByteArray m_data;
    char m_reservedInfo[4944 - 552];
    int m_state;
};

enum { ManeuversChanged = 0xC0000024, StateValid = 2, NameCapacity = 10 };

void getManeuverPosition(const CGIZManeuverArray *maneuvers, unsigned char index, int &x, int &y) __asm__("FUN_08d57194");

static inline unsigned short idAt(const CGIZManeuverArray &maneuvers, unsigned char index)
{
    return maneuvers[index].m_id;
}

static inline unsigned short radiusAt(const CGIZManeuverArray &maneuvers, unsigned char index)
{
    return maneuvers[index].m_radius;
}

static inline int isMarked(const CGIZManeuverArray &maneuvers, unsigned char index)
{
    return maneuvers[index].m_flags >> 6 & 1;
}

void CGMapViewImpl::navInfoChanged(const CHBMessageEvent &event)
{
    int address = reinterpret_cast<int>(m_navInfo);
    if (!address || event.m_type != ManeuversChanged)
        return;
    int state = reinterpret_cast<const SManeuverSource *>(address)->m_state;
    const CHBByteArray &data = reinterpret_cast<const SManeuverSource *>(address)->m_data;
    if (state == StateValid) {
        CGIZManeuverArray maneuvers;
        maneuvers.load(data);
        m_nameCount = maneuvers.count();
        if (m_nameCount > NameCapacity)
            m_nameCount = NameCapacity;
        for (unsigned i = 0; i < m_nameCount; i++) {
            m_names[i].m_id = idAt(maneuvers, i);
            m_names[i].m_iconId = m_nameMode >= 0 ? m_nameMode : radiusAt(maneuvers, i);
            m_names[i].m_isHighlighted = isMarked(maneuvers, i);
            getManeuverPosition(&maneuvers, i, m_names[i].m_x, m_names[i].m_y);
        }
        int visible = m_nameCount;
        if (visible > m_visibleNameCount)
            visible = m_visibleNameCount;
        m_view->showNames(m_names, visible);
    }
}
