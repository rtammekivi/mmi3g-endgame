/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGMapProjection.h"

void CGMapTransform::apply(CGProjectionPoint &point) const
{
    point = CGProjectionPoint(m_values[0][0] * point.x() + m_values[0][1] * point.y() + m_values[0][2],
                              m_values[1][0] * point.x() + m_values[1][1] * point.y() + m_values[1][2]);
}
