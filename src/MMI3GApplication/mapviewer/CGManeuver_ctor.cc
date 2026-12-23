/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN10CGManeuverC1Ev=0x08d572c4 */
#include "CGIZManeuverArray.h"

CGManeuver::CGManeuver()
    : m_id(0), m_pointX(0), m_pointY(0), m_entryX(0), m_entryY(0), m_exitX(0), m_exitY(0), m_centreX(0), m_centreY(0), m_length(0),
      m_distanceToNext(0), m_radius(0), m_flags(0), m_34(0), m_state(Single)
{
    m_pointX = 0;
    m_pointY = 0;
    m_entryX = 0;
    m_entryY = 0;
    m_exitX = 0;
    m_exitY = 0;
    m_centreX = 0;
    m_centreY = 0;
    m_distanceToNext = 0;
    m_34 = 0;
    m_state = Single;
    m_flags = 0;
}
