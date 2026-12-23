/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15SotAcdListEntryC1Ev=0x08f3cfd8 */
#include "SotAcdList.h"

SotAcdListEntry::SotAcdListEntry() : m_x(0), m_y(0), m_distance(0), m_layer(0), m_direction(0), m_file(0xff), m_info(0), m_previous(0), m_next(0)
{
    m_name[0] = 0;
}
