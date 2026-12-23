/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 memset=0x0804b7cc */
#include "CGMapStyleStreetHandler.h"

extern "C" void *memset(void *target, int value, unsigned size);

void CGMapStyleStreetRules::setClassCount(int count)
{
    int i = 0;
    m_count = count;
    if (count && !m_rows) {
        m_rows = new Row[count];
        for (; i < m_count; i++) {
            Row &row = m_rows[i];
            memset(row.m_styles, 0, sizeof(row));
        }
    }
}

CGMapStyleStreet *CGMapStyleStreetRules::find(const SGMapStreet *const street, int isExact) const
{
    int subClass = 0;
    unsigned streetClass = street->m_class;
    int direction = 0;
    if (!m_rows)
        return 0;
    if (!isExact) {
        streetClass >>= 2;
        subClass = street->m_subClass;
    }
    if (street->m_direction == SGMapStreet::DirectionForward)
        direction = 1;
    if (street->m_direction == SGMapStreet::DirectionBackward)
        direction |= 2;
    return m_rows[streetClass].m_styles[street->m_form == SGMapStreet::FormTunnel
                   ? (street->m_isControlled ? indexOf(subClass, street, direction) + Tunnel + Controlled
                                             : indexOf(subClass, street, direction) + Tunnel)
                   : street->m_form == SGMapStreet::FormBridge
                       ? (street->m_isControlled ? indexOf(subClass, street, direction) + Bridge + Controlled
                                                 : indexOf(subClass, street, direction) + Bridge)
                       : street->m_isControlled
                           ? (street->m_form == SGMapStreet::FormRamp ? indexOf(subClass, street, direction) + Controlled + Ramp
                                                                      : indexOf(subClass, street, direction) + Controlled)
                           : (street->m_form == SGMapStreet::FormRamp ? indexOf(subClass, street, direction) + Ramp
                                                                      : indexOf(subClass, street, direction))];
}
