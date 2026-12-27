/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN13CGCarPositionC1Ev=0x08d203e4 __fpscr_values=0x09a61230 */
#include "CGCarPosition.h"

CGCarPosition::CGCarPosition()
    : m_car(0.0, 0.0), m_map(0.0, 0.0), m_direction(0), m_index(0), m_segment(0), m_offset(0), m_counter(0)
{
    m_road.clear();
}
